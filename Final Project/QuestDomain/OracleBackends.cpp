#include "OracleBackend.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>

#include "Container.hpp"
#include "Direction.hpp"
#include "Enemy.hpp"
#include "Level.hpp"
#include "LightSource.hpp"
#include "Player.hpp"
#include "Scene.hpp"
#include "Weapon.hpp"

#ifdef ORACLE_WITH_LLAMA
#include "LlamaBackend.hpp"
#endif

// =============================================================== Ollama backend

ChatResult OllamaBackend::respond(const OracleRequest& request)
{
    ChatResult result;

    const auto now = std::chrono::steady_clock::now();
    if (now < retryAt_)
    {
        result.error = "skipped, Ollama was unreachable a moment ago";
        return result;
    }

    result = client_.chat(request.messages);

    if (!result.ok && result.error.rfind("could not connect", 0) == 0)
    {
        retryAt_ = now + std::chrono::seconds(20);
    }

    return result;
}

// ============================================================ Scripted backend

namespace
{
    // ----------------------------------------------------------- text helpers
    std::string norm(const std::string& s)
    {
        std::string out;
        bool lastSpace = true;
        for (unsigned char c : s)
        {
            if (c == '\'') { continue; }                       // what's -> whats
            if (std::isalnum(c)) { out += static_cast<char>(std::tolower(c)); lastSpace = false; }
            else if (!lastSpace) { out += ' '; lastSpace = true; }
        }
        if (!out.empty() && out.back() == ' ') { out.pop_back(); }
        return out;
    }

    struct Question
    {
        explicit Question(const std::string& raw) : padded(" " + norm(raw) + " ") {}

        bool has(const std::string& phrase) const
        {
            return padded.find(" " + norm(phrase) + " ") != std::string::npos;
        }

        bool any(std::initializer_list<const char*> phrases) const
        {
            for (const char* p : phrases) { if (has(p)) { return true; } }
            return false;
        }

        std::string padded;
    };

    std::string joinList(const std::vector<std::string>& v, const std::string& sep, const std::string& last)
    {
        std::string out;
        for (std::size_t i = 0; i < v.size(); ++i)
        {
            if (i > 0) { out += (i + 1 == v.size()) ? last : sep; }
            out += v[i];
        }
        return out;
    }

    // ------------------------------------------------------------ world model
    struct Entity
    {
        enum Kind { ItemKind, CharacterKind, SceneKind } kind = ItemKind;
        std::string       name, id;
        const Scene*      where = nullptr;
        const Item*       item = nullptr;
        const Character*  character = nullptr;
        std::string       via;               // "inside the chest", "carried by the troll"
        bool              carriedByPlayer = false;
        bool              heldByOther = false;
    };

    struct World
    {
        const Scene* here = nullptr;
        std::vector<Entity> entities;
        std::map<const Scene*, std::vector<Direction>> paths;   // shortest route from 'here'
    };

    void addItem(World& w, const Item& item, const Scene* scene, const std::string& via,
        bool byPlayer, bool byOther)
    {
        Entity e;
        e.kind = Entity::ItemKind;
        e.name = item.name();
        e.id = item.id();
        e.where = scene;
        e.item = &item;
        e.via = via;
        e.carriedByPlayer = byPlayer;
        e.heldByOther = byOther;
        w.entities.push_back(e);

        if (const auto* box = dynamic_cast<const Container*>(&item))
        {
            for (const auto& inner : box->contents())
            {
                addItem(w, *inner, scene, "inside the " + item.name(), byPlayer, byOther);
            }
        }
    }

    World gather(const OracleRequest& req)
    {
        World w;
        w.here = req.asker->location();

        for (const auto& [sceneId, scenePtr] : req.level->scenes())
        {
            const Scene* scene = scenePtr.get();

            Entity se;
            se.kind = Entity::SceneKind;
            se.name = scene->name();
            se.id = scene->id();
            se.where = scene;
            w.entities.push_back(se);

            for (const auto& item : scene->items())
            {
                addItem(w, *item, scene, "", false, false);
            }

            for (const Character* c : scene->characters())
            {
                if (c->id() == PLAYER_ID) { continue; }

                Entity ce;
                ce.kind = Entity::CharacterKind;
                ce.name = c->name();
                ce.id = c->id();
                ce.where = scene;
                ce.character = c;
                w.entities.push_back(ce);

                for (const auto& item : c->inventory())
                {
                    addItem(w, *item, scene, "carried by the " + c->name(), false, true);
                }
            }
        }

        for (const auto& item : req.asker->inventory())
        {
            addItem(w, *item, w.here, "in your pack", true, false);
        }

        // Breadth-first shortest routes (exits are one-way, as in the game)
        if (w.here)
        {
            std::queue<const Scene*> pending;
            w.paths[w.here] = {};
            pending.push(w.here);

            while (!pending.empty())
            {
                const Scene* s = pending.front();
                pending.pop();

                for (const auto& [dir, next] : s->exits())
                {
                    if (!next || w.paths.count(next)) { continue; }

                    std::vector<Direction> p = w.paths[s];
                    p.push_back(dir);
                    w.paths[next] = std::move(p);
                    pending.push(next);
                }
            }
        }

        return w;
    }

    std::string pathText(const std::vector<Direction>& p)
    {
        std::vector<std::string> steps;
        for (Direction d : p) { steps.push_back(toString(d)); }
        return "go " + joinList(steps, ", then ", ", then ");
    }

    std::string routeSentence(const World& w, const Scene* target, bool isThing = true)
    {
        if (!target) { return ""; }
        if (target == w.here) { return isThing ? "It is right here, within your reach." : "You already stand there."; }

        auto it = w.paths.find(target);
        if (it == w.paths.end()) { return "No path leads there from where you stand."; }

        return "From here, " + pathText(it->second) + ".";
    }

    std::string placeSentence(const Entity& e)
    {
        std::string s = "lies ";
        if (!e.via.empty()) { s += e.via + ", "; }
        return s + "in the " + (e.where ? e.where->name() : std::string("unknown reaches"));
    }

    bool isWeapon(const Entity& e) { return e.item && dynamic_cast<const Weapon*>(e.item); }
    bool isLight(const Entity& e)  { return e.item && dynamic_cast<const LightSource*>(e.item); }
    bool isEnemy(const Entity& e)  { return e.character && dynamic_cast<const Enemy*>(e.character); }

    int weaponDamage(const Entity& e)
    {
        const auto* weapon = e.item ? dynamic_cast<const Weapon*>(e.item) : nullptr;
        return weapon ? weapon->damage() : 0;
    }

    // Reachable (or same-scene) candidate nearest to the player.
    const Entity* nearest(const World& w, const std::vector<const Entity*>& candidates)
    {
        const Entity* best = nullptr;
        std::size_t bestLen = 0;

        for (const Entity* e : candidates)
        {
            auto it = w.paths.find(e->where);
            if (it == w.paths.end()) { continue; }

            if (!best || it->second.size() < bestLen)
            {
                best = e;
                bestLen = it->second.size();
            }
        }
        return best;
    }

    // Strongest weapon among the candidates (nearest wins a tie); only reachable ones count.
    const Entity* bestWeapon(const World& w, const std::vector<const Entity*>& candidates)
    {
        const Entity* best = nullptr;
        for (const Entity* e : candidates)
        {
            auto it = w.paths.find(e->where);
            if (it == w.paths.end()) { continue; }

            if (!best || weaponDamage(*e) > weaponDamage(*best) ||
                (weaponDamage(*e) == weaponDamage(*best) && it->second.size() < w.paths.at(best->where).size()))
            {
                best = e;
            }
        }
        return best;
    }

    // ------------------------------------------------------------- matching
    bool nameMatches(const Question& q, const Entity& e)
    {
        const std::string n = norm(e.name), i = norm(e.id);
        return (!n.empty() && q.has(n)) || (!i.empty() && q.has(i));
    }

    bool wordMatches(const Question& q, const Entity& e)
    {
        static const std::set<std::string> stop = { "the", "of", "and", "old", "great", "dark" };

        std::istringstream words(norm(e.name));
        std::string word;
        while (words >> word)
        {
            if (word.size() >= 4 && !stop.count(word) && q.has(word)) { return true; }
        }
        return false;
    }

    std::vector<const Entity*> findMatches(const World& w, const Question& q)
    {
        std::vector<const Entity*> out;

        for (const Entity& e : w.entities) { if (nameMatches(q, e)) { out.push_back(&e); } }

        if (!out.empty())
        {
            // "cave belly" also contains "cave": keep only the most specific names.
            std::vector<const Entity*> specific;
            for (const Entity* e : out)
            {
                const std::string shortName = " " + norm(e->name) + " ";
                bool swallowed = false;
                for (const Entity* f : out)
                {
                    const std::string longName = " " + norm(f->name) + " ";
                    if (longName.size() > shortName.size() && longName.find(shortName) != std::string::npos)
                    {
                        swallowed = true;
                        break;
                    }
                }
                if (!swallowed) { specific.push_back(e); }
            }
            return specific;
        }

        for (const Entity& e : w.entities) { if (wordMatches(q, e)) { out.push_back(&e); } }
        if (!out.empty()) { return out; }

        if (q.any({ "weapon", "weapons", "sword", "blade" }))
        {
            for (const Entity& e : w.entities) { if (isWeapon(e)) { out.push_back(&e); } }
        }
        else if (q.any({ "light", "lamp", "lantern", "illuminate", "darkness", "dark" }))
        {
            for (const Entity& e : w.entities) { if (isLight(e)) { out.push_back(&e); } }
        }

        return out;
    }

    // -------------------------------------------------------------- answers
    std::string describeHere(const World& w)
    {
        if (!w.here) { return "You wander beyond all places I can see."; }

        std::string s = "You stand in the " + w.here->name() + ". " + w.here->examine();

        std::vector<std::string> things, folk, exits;
        for (const Entity& e : w.entities)
        {
            if (e.where != w.here || e.carriedByPlayer || !e.via.empty()) { continue; }
            if (e.kind == Entity::ItemKind) { things.push_back(e.name); }
            if (e.kind == Entity::CharacterKind) { folk.push_back(e.name); }
        }
        for (const auto& [dir, next] : w.here->exits()) { exits.push_back(toString(dir)); }

        if (!things.empty()) { s += " Here lie: " + joinList(things, ", ", " and ") + "."; }
        if (!folk.empty())   { s += " Here dwell: " + joinList(folk, ", ", " and ") + "."; }
        if (!exits.empty())  { s += " You may go: " + joinList(exits, ", ", " or ") + "."; }
        return s;
    }

    std::string describeInventory(const World& w)
    {
        std::vector<std::string> names;
        for (const Entity& e : w.entities) { if (e.carriedByPlayer) { names.push_back(e.name); } }

        if (names.empty()) { return "Your pack is empty, traveler."; }
        return "You carry: " + joinList(names, ", ", " and ") + ".";
    }

    std::string describeEntity(const Entity& e)
    {
        std::string s;
        switch (e.kind)
        {
        case Entity::SceneKind:
            return "Of the " + e.name + ", I know this: " + e.where->examine();

        case Entity::CharacterKind:
            s = "Of the " + e.name + ", I know this: " + e.character->examine();
            s += e.character->isAlive()
                ? " It lives, with " + std::to_string(e.character->health()) + " health."
                : " It is dead.";
            if (isEnemy(e))
            {
                s += " It is hostile and strikes for " + std::to_string(e.character->attackPower()) + " damage.";
            }
            return s;

        case Entity::ItemKind:
            s = "Of the " + e.name + ", I know this: " + e.item->examine();
            if (isWeapon(e)) { s += " It is a weapon, dealing " + std::to_string(weaponDamage(e)) + " damage."; }
            if (isLight(e))  { s += " It gives light."; }
            return s;
        }
        return s;
    }

    std::string locate(const World& w, const std::vector<const Entity*>& matches)
    {
        std::vector<std::string> parts;
        const std::size_t count = std::min<std::size_t>(matches.size(), 3);

        for (std::size_t i = 0; i < count; ++i)
        {
            const Entity& e = *matches[i];
            std::string s;

            if (e.kind == Entity::SceneKind)
            {
                s = "The " + e.name + ". " + routeSentence(w, e.where, false);
            }
            else if (e.carriedByPlayer)
            {
                s = "The " + e.name + " is already in your pack.";
            }
            else if (e.kind == Entity::CharacterKind)
            {
                s = "The " + e.name + " dwells in the " + e.where->name() + ". " + routeSentence(w, e.where);
            }
            else
            {
                s = "The " + e.name + " " + placeSentence(e) + ". " + routeSentence(w, e.where);
            }

            parts.push_back(s);
        }

        return joinList(parts, " ", " ");
    }

    std::string howToDefeat(const World& w, const Entity* target)
    {
        if (!target)
        {
            std::vector<const Entity*> foes;
            for (const Entity& e : w.entities)
            {
                if (isEnemy(e) && e.character->isAlive()) { foes.push_back(&e); }
            }
            target = nearest(w, foes);
            if (!target && !foes.empty()) { target = foes.front(); }
        }

        if (!target) { return "No foe lives in this world. You have nothing left to fight."; }
        if (!target->character->isAlive()) { return "The " + target->name + " is already dead."; }

        std::string s = "The " + target->name + " has " + std::to_string(target->character->health())
            + " health and strikes for " + std::to_string(target->character->attackPower())
            + " damage. It dwells in the " + target->where->name() + ". " + routeSentence(w, target->where);

        // Best weapon already carried
        const Entity* carried = nullptr;
        std::vector<const Entity*> loose;
        for (const Entity& e : w.entities)
        {
            if (!isWeapon(e)) { continue; }
            if (e.carriedByPlayer) { if (!carried || weaponDamage(e) > weaponDamage(*carried)) { carried = &e; } }
            else if (!e.heldByOther) { loose.push_back(&e); }
        }

        if (carried)
        {
            s += " You carry the " + carried->name + " (damage " + std::to_string(weaponDamage(*carried))
                + "); keep it with you when you strike.";
        }
        else if (const Entity* weapon = bestWeapon(w, loose))
        {
            s += " You carry no weapon. The " + weapon->name + " (damage " + std::to_string(weaponDamage(*weapon))
                + ") " + placeSentence(*weapon) + ". " + routeSentence(w, weapon->where)
                + " Take it first.";
        }
        else
        {
            s += " You carry no weapon, and I see none you can take.";
        }

        // Darkness
        if (target->where->darkByDefault())
        {
            bool litLight = false;
            std::vector<const Entity*> lights;
            for (const Entity& e : w.entities)
            {
                if (!isLight(e)) { continue; }
                if (e.carriedByPlayer) { litLight = litLight || dynamic_cast<const LightSource*>(e.item)->isLit(); }
                else if (!e.heldByOther) { lights.push_back(&e); }
            }

            if (!litLight)
            {
                s += " That place is pitch dark, so bring a lit light.";
                if (const Entity* light = nearest(w, lights))
                {
                    s += " The " + light->name + " " + placeSentence(*light) + ".";
                }
            }
        }

        return s;
    }

    std::string hint(const World& w)
    {
        std::vector<const Entity*> weapons, lights, foes, others;
        bool hasWeapon = false, hasLight = false, darkExists = false;

        for (const Entity& e : w.entities)
        {
            if (e.kind == Entity::SceneKind && e.where->darkByDefault()) { darkExists = true; }
            if (isWeapon(e) && e.carriedByPlayer) { hasWeapon = true; }
            if (isLight(e) && e.carriedByPlayer) { hasLight = true; }

            if (e.kind == Entity::CharacterKind && isEnemy(e) && e.character->isAlive()) { foes.push_back(&e); }

            const bool takeable = e.kind == Entity::ItemKind && !e.carriedByPlayer && !e.heldByOther && e.item->takeable();
            if (!takeable) { continue; }

            if (isWeapon(e)) { weapons.push_back(&e); }
            else if (isLight(e)) { lights.push_back(&e); }
            else { others.push_back(&e); }
        }

        auto advise = [&](const Entity* e, const std::string& why)
        {
            return why + " The " + e->name + " " + placeSentence(*e) + ". " + routeSentence(w, e->where)
                + " (take " + e->id + ")";
        };

        if (!hasWeapon)
        {
            if (const Entity* e = bestWeapon(w, weapons)) { return advise(e, "You go unarmed, and a foe awaits."); }
        }
        if (!hasLight && darkExists)
        {
            if (const Entity* e = nearest(w, lights)) { return advise(e, "Dark places lie ahead."); }
        }
        if (const Entity* foe = nearest(w, foes))
        {
            return "Your foe, the " + foe->name + ", waits in the " + foe->where->name() + ". "
                + routeSentence(w, foe->where) + " (attack " + foe->id + ")";
        }
        if (const Entity* e = nearest(w, others))
        {
            return advise(e, "Little remains undone.");
        }

        return "I see nothing left undone. Wander as you please, traveler.";
    }

    std::string answer(const World& w, const OracleRequest& req)
    {
        const Question q(req.question);

        if (q.any({ "who are you", "what are you" }))
        {
            return "I am the Oracle, keeper of all that is known in this land. Ask where something lies, "
                   "how to reach a place, what a thing is, or how to defeat a foe.";
        }
        if (q.any({ "where am i", "where are we", "my location", "current location", "around me",
                    "what is here", "whats here", "what can i see", "look around" }))
        {
            return describeHere(w);
        }
        if (q.any({ "inventory", "carrying", "what do i have", "what have i got", "my pack", "do i have" }))
        {
            return describeInventory(w);
        }
        if (q.any({ "health", "hit points", "hp", "wounded", "how hurt", "how strong" }))
        {
            return "Your health is " + std::to_string(req.asker->health()) + " of "
                + std::to_string(req.asker->maxHealth()) + ".";
        }

        const auto matches = findMatches(w, q);

        const Entity* enemy = nullptr;
        for (const Entity* m : matches) { if (isEnemy(*m)) { enemy = m; break; } }

        const bool defeatWords = q.any({ "kill", "defeat", "slay", "beat", "fight", "destroy", "vanquish",
                                         "overcome", "conquer" });
        if (defeatWords || (enemy && q.has("how")))
        {
            return howToDefeat(w, enemy);
        }

        const bool whereWords = q.any({ "where", "find", "locate", "reach", "get to", "go to", "way to",
                                        "path to", "route to", "directions to", "lead me", "take me to" });

        if (!matches.empty())
        {
            if (!whereWords && q.any({ "what is", "whats", "what are", "who is", "who are", "tell me about",
                                       "describe", "explain", "what does" }))
            {
                std::vector<std::string> parts;
                for (std::size_t i = 0; i < std::min<std::size_t>(matches.size(), 2); ++i)
                {
                    parts.push_back(describeEntity(*matches[i]));
                }
                return joinList(parts, " ", " ");
            }
            return locate(w, matches);
        }

        if (q.any({ "which way", "which direction", "what direction", "where should i go", "where do i go",
                    "what should i do", "what do i do", "what now", "hint", "help", "stuck", "next",
                    "advice", "guide", "lost", "what next", "quest", "goal", "objective", "purpose",
                    "how do i win" }))
        {
            return hint(w);
        }

        if (whereWords)
        {
            return "Name what you seek, traveler: an item, a creature or a place, and I shall tell you where it lies.";
        }

        return "Your question clouds the mist. Ask me where something lies, how to reach a place, "
               "what a thing is, or how to defeat a foe.";
    }
}

ChatResult ScriptedBackend::respond(const OracleRequest& request)
{
    ChatResult result;

    if (!request.level || !request.asker)
    {
        result.error = "no world to consult";
        return result;
    }

    World world = gather(request);
    result.content = answer(world, request);
    result.ok = true;
    return result;
}

// ====================================================================== factory

std::vector<std::unique_ptr<OracleBackend>> createOracleBackends(const OllamaClient& ollama)
{
    std::string mode = "auto";
    if (const char* env = std::getenv("ORACLE_BACKEND"); env && *env)
    {
        mode = norm(env);
    }

    const bool wantOllama   = (mode == "auto" || mode == "ollama");
    const bool wantEmbedded = (mode == "auto" || mode == "embedded");
    const bool debug = std::getenv("ORACLE_DEBUG") != nullptr;

    std::vector<std::unique_ptr<OracleBackend>> backends;

    if (wantOllama)
    {
        backends.push_back(std::make_unique<OllamaBackend>(ollama));
    }

#ifdef ORACLE_WITH_LLAMA
    if (wantEmbedded)
    {
        std::string whyNot;
        if (auto embedded = LlamaBackend::tryCreate(whyNot))
        {
            backends.push_back(std::move(embedded));
        }
        else if (debug)
        {
            std::cerr << "[oracle] embedded model unavailable: " << whyNot << "\n";
        }
    }
#else
    if (wantEmbedded && debug)
    {
        std::cerr << "[oracle] embedded model not compiled in (build with -DORACLE_EMBEDDED_LLM=ON)\n";
    }
#endif

    backends.push_back(std::make_unique<ScriptedBackend>());   // always works
    return backends;
}
