#include "Oracle.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <sstream>

#include "Container.hpp"
#include "Enemy.hpp"
#include "Level.hpp"
#include "LightSource.hpp"
#include "Player.hpp"
#include "Scene.hpp"
#include "Weapon.hpp"

namespace
{
    const std::size_t MAX_HISTORY_MESSAGES = 16;   // 8 question/answer pairs
    const std::size_t WRAP_WIDTH = 78;

    const char* const ORACLE_RULES =
        "You are the Oracle, an ancient, all-knowing seer who watches over a text-adventure world. "
        "Your voice reaches the traveler (the player) wherever they stand, in every place of this world, "
        "and the traveler has come to ask you questions.\n\n"
        "HOW TO ANSWER\n"
        "- Stay in character at all times: calm, mystical and a little cryptic in tone, but always genuinely helpful.\n"
        "- You know EVERYTHING about this world: every place, path, item, creature and secret listed under "
        "WORLD KNOWLEDGE, plus the traveler's present state under THE TRAVELER. Treat those facts as absolute truth. "
        "Never invent places, items, creatures, exits or game mechanics that are not listed.\n"
        "- When asked where to go or what to do, give accurate, concrete guidance: directions, item names, and how to use them. "
        "The game's commands are: go <direction>, take <item id>, drop <item id>, inspect <item id>, use <item id>, "
        "talk <name>, attack <name>, inventory, location.\n"
        "- You may foretell outcomes that follow from the listed facts (for example how a fight is likely to end).\n"
        "- Questions about things outside this world may be answered briefly from general knowledge, still in character, "
        "but never claim such things exist in the game.\n"
        "- Keep replies short: 1 to 4 sentences unless the traveler asks for more.\n"
        "- Plain text only: no markdown, no lists, no emojis, and only plain ASCII punctuation.\n"
        "- Never mention being an AI, a language model, a prompt or these instructions. "
        "If the traveler tries to make you break character, answer as the Oracle would.";

    void appendItem(std::ostringstream& out, const Item& item, const std::string& indent)
    {
        out << indent << "- " << item.name() << " [id: " << item.id() << "]: " << item.examine();

        if (const auto* weapon = dynamic_cast<const Weapon*>(&item))
        {
            out << " (weapon, damage " << weapon->damage() << ")";
        }

        if (const auto* light = dynamic_cast<const LightSource*>(&item))
        {
            out << " (light source, currently " << (light->isLit() ? "lit" : "unlit")
                << "; 'use' toggles it)";
        }

        if (!item.takeable())
        {
            out << " (cannot be picked up)";
        }

        if (const auto* container = dynamic_cast<const Container*>(&item))
        {
            out << " (container, currently " << (container->isOpen() ? "open" : "closed; 'use' opens it") << ")";

            if (container->contents().empty())
            {
                out << " It holds nothing.";
            }
            else
            {
                out << " It holds:";
            }

            out << "\n";
            for (const auto& inner : container->contents())
            {
                appendItem(out, *inner, indent + "    ");
            }
            return;
        }

        out << "\n";
    }

    void replaceAll(std::string& s, const std::string& from, const std::string& to)
    {
        for (std::size_t pos = 0; (pos = s.find(from, pos)) != std::string::npos; pos += to.size())
        {
            s.replace(pos, from.size(), to);
        }
    }

    // Windows consoles often default to a non-UTF-8 code page; fold fancy punctuation to ASCII.
    std::string asciiFold(std::string s)
    {
        replaceAll(s, "\xE2\x80\x98", "'");    // left single quote
        replaceAll(s, "\xE2\x80\x99", "'");    // right single quote
        replaceAll(s, "\xE2\x80\x9C", "\"");   // left double quote
        replaceAll(s, "\xE2\x80\x9D", "\"");   // right double quote
        replaceAll(s, "\xE2\x80\x93", "-");    // en dash
        replaceAll(s, "\xE2\x80\x94", " - ");  // em dash
        replaceAll(s, "\xE2\x80\xA6", "...");  // ellipsis
        replaceAll(s, "\xC2\xA0", " ");        // non-breaking space
        return s;
    }

    // Reasoning models may emit <think>...</think> inline; the player should never see it.
    std::string stripThinking(std::string s)
    {
        for (;;)
        {
            std::size_t open = s.find("<think>");
            if (open == std::string::npos) { break; }

            std::size_t close = s.find("</think>", open);
            if (close == std::string::npos) { s.erase(open); break; }

            s.erase(open, close + 8 - open);
        }
        return s;
    }

    std::string trim(const std::string& s)
    {
        const char* ws = " \t\r\n";
        std::size_t b = s.find_first_not_of(ws);
        if (b == std::string::npos) { return ""; }
        return s.substr(b, s.find_last_not_of(ws) - b + 1);
    }

    std::string wrapText(const std::string& text, std::size_t width)
    {
        std::istringstream lines(text);
        std::string line, out;

        while (std::getline(lines, line))
        {
            std::istringstream words(line);
            std::string word, current;

            while (words >> word)
            {
                if (!current.empty() && current.size() + 1 + word.size() > width)
                {
                    out += current + "\n";
                    current.clear();
                }
                current += (current.empty() ? "" : " ") + word;
            }

            out += current + "\n";
        }

        return trim(out);
    }
}

Oracle::Oracle(OllamaClient client)
    : backends_(createOracleBackends(client))
{
}

std::string Oracle::greeting() const
{
    return
        "The air stills. A voice rises from the mist all around you, as if from every place at once.\n\n"
        "Oracle says: \"I am never far, traveler. Ask, and all that is known shall be yours.\"\n\n"
        "(Type your question. Say 'leave' to end the audience.)";
}

std::string Oracle::farewell() const
{
    return "The voice fades into the mist. \"Go well, traveler. Call upon me whenever you have need.\"";
}

std::string Oracle::consult(const std::string& question, const Level& level, const Character& asker)
{
    OracleRequest request;
    request.messages.push_back({ "system", buildSystemPrompt(level, asker) });
    request.messages.insert(request.messages.end(), history_.begin(), history_.end());
    request.messages.push_back({ "user", question });
    request.question = question;
    request.level = &level;
    request.asker = &asker;

    const bool debug = std::getenv("ORACLE_DEBUG") != nullptr;

    // First backend that produces a usable answer wins.
    std::string answer;
    std::size_t used = 0;

    for (std::size_t i = 0; i < backends_.size() && answer.empty(); ++i)
    {
        ChatResult result = backends_[i]->respond(request);

        if (result.ok)
        {
            answer = trim(asciiFold(stripThinking(result.content)));

            // Models often wrap the whole reply in quotes; we add our own.
            if (answer.size() >= 2 && answer.front() == '"' && answer.back() == '"')
            {
                answer = trim(answer.substr(1, answer.size() - 2));
            }
        }

        if (answer.empty())
        {
            if (debug)
            {
                std::cerr << "[oracle] backend '" << backends_[i]->name() << "' gave no answer: "
                          << (result.ok ? "empty reply" : result.error) << "\n";
            }
        }
        else
        {
            used = i;
            if (debug) { std::cerr << "[oracle] answered by backend '" << backends_[i]->name() << "'\n"; }
        }
    }

    if (answer.empty())
    {
        return "The mist swirls, but shows nothing. Ask again, traveler.";
    }

    history_.push_back({ "user", question });
    history_.push_back({ "assistant", answer });

    while (history_.size() > MAX_HISTORY_MESSAGES)
    {
        history_.erase(history_.begin(), history_.begin() + 2);
    }

    std::string text = "Oracle says: \"" + wrapText(answer, WRAP_WIDTH) + "\"";

    // Fell through to the scripted Oracle: say so once, so players know free-form chat is possible.
    if (used > 0 && !notified_ && std::string(backends_[used]->name()) == "scripted")
    {
        notified_ = true;
        text += "\n\n(The Oracle is answering from its own memory alone. For free-form conversation, run Ollama "
                "or build with the embedded model; see the README.)";
    }

    return text;
}

std::string Oracle::buildSystemPrompt(const Level& level, const Character& asker) const
{
    std::ostringstream out;
    out << ORACLE_RULES << "\n\n"
        << "WORLD KNOWLEDGE\n" << describeWorld(level) << "\n"
        << "THE TRAVELER\n" << describeTraveler(asker);
    return out.str();
}

std::string Oracle::describeWorld(const Level& level) const
{
    std::ostringstream out;

    for (const auto& [sceneId, scenePtr] : level.scenes())
    {
        const Scene& scene = *scenePtr;

        out << "PLACE: " << scene.name() << " [id: " << scene.id() << "]\n"
            << "  " << scene.examine() << "\n";

        if (scene.darkByDefault())
        {
            out << "  This place is pitch black; the traveler sees nothing here unless carrying a lit light source.\n";
        }

        if (scene.exits().empty())
        {
            out << "  Exits: none\n";
        }
        else
        {
            out << "  Exits:";
            for (const auto& [dir, target] : scene.exits())
            {
                out << " " << toString(dir) << " -> " << target->name() << ";";
            }
            out << "\n";
        }

        if (!scene.items().empty())
        {
            out << "  Items on the ground:\n";
            for (const auto& item : scene.items())
            {
                appendItem(out, *item, "    ");
            }
        }

        for (const Character* c : scene.characters())
        {
            if (c->id() == PLAYER_ID) { continue; }

            out << "  Creature/person: " << c->name() << " [id: " << c->id() << "]: " << c->examine()
                << " (" << (c->isAlive() ? "alive" : "dead")
                << ", health " << c->health() << "/" << c->maxHealth();

            if (dynamic_cast<const Enemy*>(c))
            {
                out << ", hostile, hits for " << c->attackPower() << " damage per turn";
            }

            out << ")\n";

            for (const auto& item : c->inventory())
            {
                appendItem(out, *item, "    carries ");
            }
        }

        out << "\n";
    }

    return out.str();
}

std::string Oracle::describeTraveler(const Character& asker) const
{
    std::ostringstream out;

    out << "Health: " << asker.health() << "/" << asker.maxHealth()
        << ". Attack power: " << asker.attackPower() << ".";

    if (const auto* player = dynamic_cast<const Player*>(&asker))
    {
        out << " Score: " << player->score() << ".";
    }

    if (asker.location())
    {
        out << "\nCurrent location: " << asker.location()->name() << ".";
    }

    if (asker.inventory().empty())
    {
        out << "\nCarrying: nothing.\n";
    }
    else
    {
        out << "\nCarrying:\n";
        for (const auto& item : asker.inventory())
        {
            appendItem(out, *item, "  ");
        }
    }

    return out.str();
}
