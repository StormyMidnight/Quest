#include "Game.hpp"

namespace
{
    std::string paddedWords(const std::string& typed)
    {
        std::string cleaned;
        for (unsigned char ch : typed)
        {
            cleaned += std::isalnum(ch)
                ? static_cast<char>(std::tolower(ch)) : ' ';
        }
        return " " + cleaned + " ";
    }

    bool isOracleTarget(const std::string& typed)
    {
        return paddedWords(typed).find(" oracle ") != std::string::npos;
    }

    Character* findTalkTarget(const Scene& scene, const std::string& typed)
    {
        if (Character* exact = scene.findCharacter(typed))
        {
            return exact;
        }

        const std::string padded = paddedWords(typed);

        for (Character* character : scene.characters())
        {
            if (!character || character->id() == PLAYER_ID)
            {
                continue;
            }

            for (const auto& key :
                { toLowerCase(character->id()), toLowerCase(character->name()) })
            {
                if (!key.empty() &&
                    padded.find(" " + key + " ") != std::string::npos)
                {
                    return character;
                }
            }
        }
        return nullptr;
    }
}

void Game::run()
{
    vocabulary_.fillVocabDictionary();

    initialize();
    running_ = true;
    clearResponse();

    while (running_)
    {
        const std::string scene = player_->location()
            ? player_->location()->describe()
            : "You are nowhere.";

        screen_.render(
            scene,
            response_.str(),
            player_->location()->characters(),
            oracleMode_ ? "Ask the Oracle> " : "> ");

        const std::string rawInput = screen_.readCommand();
        if (!std::cin)
        {
            break;
        }

        clearResponse();

        if (oracleMode_)
        {
            processOracleInput(rawInput);
        }
        else
        {
            processInput(rawInput);
        }
    }

    running_ = false;
    screen_.clear();
    std::cout << FAREWELL_MESSAGE << '\n';
}

void Game::initialize()
{
    combat_.reset();
    oracleMode_ = false;
    player_.reset();
    level_.reset();

    level_ = GameObjectsLib::createGlassTeethLevel();

    Scene* startingScene = level_->start();
    if (!startingScene)
    {
        throw std::runtime_error("The level has no valid starting scene.");
    }

    player_ = std::make_unique<Player>();
    startingScene->addCharacter(player_.get());
    player_->setLocation(startingScene);

    // Preserve the loaded backend across restarts; reset the conversation.
    if (!oracle_)
    {
        oracle_ = std::make_unique<Oracle>();
    }

    oracle_->forget();
    screen_.render(
        screen_.getTitle(),
        "Ready to start?\n\nEnter 'yes'",
        {},
        "> ",
        false);

    std::string line;
    int attempts = 0;
    std::string message;

    while (std::getline(std::cin, line))
    {
        bool found = false;

        for (const auto& word : getWords(line))
        {
            if (toLowerCase(word) == "yes") { found = true; }
        }

        if (found) { break; }

        attempts++;

        if (attempts < 3)
        {
            message = "Ready to start?\n\nEnter 'yes'";
        }
        else if (attempts < 6)
        {
            message = "You can do it.\n\nEnter 'yes'";
        }
        else if (attempts < 9)
        {
            message = "Having fun?\n\nEnter 'yes'";
        }
        else if (attempts < 12)
        {
            message = "C'mon buddy...\n\nEnter 'yes'";
        }
        else
        {
            message = "...\n\nEnter 'yes'";
        }

        screen_.clear();
        screen_.render(
            screen_.getTitle(),
            message,
            {},
            "> ",
            false);
    }
}

void Game::processInput(const std::string& rawInput)
{
    // Parse input and get result
    const auto result = parsedInput(rawInput, vocabulary_);

    // Verify result is not an input error
    if (!result.ok())
    {
        response_ << result.error().errMessage << '\n';
        return;
    }

    // Extract input from result
    const ParsedInput& input = result.value();

    // Command Input
    if (const auto* command = std::get_if<CommandInput>(&input))
    {
        if (!player_->isAlive() && command->command != Command::Restart &&
            command->command != Command::Quit)
        {
            response_ << "You are dead. Type 'restart' or 'quit'.\n";
            return;
        }

        executeCommand(*command);
        return;
    }

    // Action Input
    if (const auto* action = std::get_if<ActionInput>(&input))
    {
        if (!player_->isAlive())
        {
            response_ << "You are dead. Type 'restart' or 'quit'.\n";
            return;
        }

        if (combat_ && action->actVerb != ActionVerb::Attack &&
            action->actVerb != ActionVerb::Flee &&
            action->actVerb != ActionVerb::Use)
        {
            response_ << "You cannot do that during combat. "
                "Attack, use an item, or flee.\n";
            return;
        }

        executeAction(*action);
    }
}

void Game::executeCommand(const CommandInput& input)
{
    switch (input.command)
    {
    case Command::Quit:
        running_ = false;
        break;

    case Command::Restart:
        initialize();
        response_ << "A new adventure begins.\n";
        break;

    case Command::Inventory:
        response_ << player_->inventoryList() << '\n';
        break;

    case Command::Help:
        screen_.printHelpMenu(vocabulary_, response_);
        break;

    case Command::Location:
        response_ << "Current location: "
            << player_->location()->name() << '\n';
        break;

    // TODO: Add map command
    case Command::Map:
        //response_ <<;
        break;

    default:
        response_ << "That command isn't implemented yet.\n";
        break;
    }
}

void Game::executeAction(const ActionInput& input)
{
    const std::string& target = input.actionable.actionable;

    switch (input.actVerb)
    {
    case ActionVerb::Go:
    {
        const auto direction = EnumParser<Direction>::parse(target);
        if (!direction || *direction == Direction::None)
        {
            response_ << "That's not a recognized direction.\n";
            break;
        }

        if (combat_)
        {
            response_ << "You cannot move while fighting. Use 'flee'.\n";
            return;
        }

        Direction d = *direction;
        Scene* origin = player_->location();
        const std::string result = player_->move(d);

        if (player_->location() == origin)
        {
            response_ << result << '\n';
            return;
        }

        // The destination's description is already in the scene panel.
        response_ << "You travel " << toString(d) << ".\n";

        if (Scene* destination = player_->location())
        {
            if (Enemy* enemy = firstLivingEnemy(*destination))
            {
                beginCombat(origin, enemy);
            }
        }

        break;
    }

    case ActionVerb::Take:
        response_ << player_->take(target) << '\n';
        break;

    case ActionVerb::Drop:
        response_ << player_->drop(target) << '\n';
        break;

    case ActionVerb::Inspect:
        response_ << player_->inspect(target) << '\n';
        break;

    case ActionVerb::Talk:
    {
        if (isOracleTarget(target))
        {
            oracleMode_ = true;
            response_ << oracle_->greeting() << '\n'
                << "Ask your question, or type 'leave' to return.\n";
            break;
        }

        Character* character = findTalkTarget(*player_->location(), target);
        response_ << (character 
            ? character->interact(*player_)
            : "Who are you trying to talk to?") << '\n';
        break;
    }

    case ActionVerb::Use:
    {
        if (combat_ && !player_->findItem(target)) 
        {
            response_ << "You don't have that.\n";
            break;
        }

        response_ << player_->use(target) << '\n';

        if (combat_) { enemyTurn(); }
        break;
    }

    case ActionVerb::Attack:
    {
        if (!combat_)
        {
            response_ << "You are not in combat.\n";
            return;
        }

        Enemy* enemy = combat_->opponent;
        if (!enemy || !enemy->isAlive())
        {
            advanceCombat();
            return;
        }

        response_ << player_->attack(enemy->id()) << '\n';

        if (!player_->location() || player_->location()->isDark())
        {
            return;
        }

        if (!enemy->isAlive())
        {
            advanceCombat();
        }
        else
        {
            enemyTurn();
        }
        break;
    }

    case ActionVerb::Flee:
    {
        if (!combat_)
        {
            response_ << "You aren't in combat.\n";
            return;
        }

        std::string rsp;
        if (player_->flee(combat_->opponent->id(), rsp))
        {
            combat_.reset();
            response_ << rsp << '\n';
            return;
        }

        response_ << rsp << '\n';
        enemyTurn(); // A failed escape attempt costs a turn.
        break;
    }

    case ActionVerb::Search:
    {
        // Searching containers
        if (Item* item = player_->location()->findItem(target))
        {
            if (const auto* container = dynamic_cast<const Container*>(item))
            {
                response_ << container->describe() << '\n';
                break;
            }
        }

        // Searching dead enemies
        if (Character* c = player_->location()->findCharacter(target))
        {
            if (const auto* e = dynamic_cast<const Enemy*>(c))
            {
                std::string msg = e->isAlive() ?
                    "You can't loot a living enemy." :
                    e->inventoryList();

                response_ << msg << '\n';
                break;
            }
        }
        
        response_ << "You can't search that.\n";
        break;
    }

    case ActionVerb::Open:
    {
        if (Item* item = player_->location()->findItem(target))
        {
            if (auto* container = dynamic_cast<Container*>(item))
            {
                if (container->isOpen())
                {
                    response_ << "It's already open." << '\n';
                    break;
                }

                response_ << container->use(*player_) << '\n';
                break;
            }

            response_ << "You can't open that." << '\n';
            break;
        }

        response_ << "The thing you're opening must be a container." << '\n';
        break;
    }

    case ActionVerb::Close:
    {
        if (Item* item = player_->location()->findItem(target))
        {
            if (auto* container = dynamic_cast<Container*>(item))
            {
                if (!container->isOpen())
                {
                    response_ << "It's already closed." << '\n';
                    break;
                }

                response_ << container->use(*player_) << '\n';
                break;
            }

            response_ << "You can't close that." << '\n';
            break;
        }

        response_ << "The thing you're closing must be a container." << '\n';
        break;
    }

    default:
        response_ << "That action isn't implemented yet.\n";
        break;
    }
}

void Game::clearResponse()
{
    response_.str("");
    response_.clear();
}

#pragma region Combat
Enemy* Game::firstLivingEnemy(const Scene& scene)
{
    for (Character* character : scene.characters())
    {
        if (auto* enemy = dynamic_cast<Enemy*>(character);
            enemy && enemy->isAlive())
        {
            return enemy;
        }
    }
    return nullptr;
}

void Game::beginCombat(Scene* origin, Enemy* enemy)
{
    if (!enemy || !enemy->isAlive())
    {
        return;
    }

    combat_ = CombatEncounter{ origin, enemy };

    response_ << "\nCOMBAT BEGINS! " << enemy->name()
        << " blocks your way (" << enemy->health() << " HP).\n"
        << "Attack it or type 'flee' to try to retreat.\n";
}

void Game::enemyTurn()
{
    if (!combat_ || !player_->isAlive())
    {
        return;
    }

    Enemy* enemy = combat_->opponent;
    if (!enemy || !enemy->isAlive())
    {
        advanceCombat();
        return;
    }

    response_ 
        << '\n' 
        << enemy->interact(*player_) << '\n'
        << enemy->takeTurn(*player_) << '\n';

    if (!player_->isAlive())
    {
        combat_.reset();
        response_ << "You have fallen in battle. Restart or quit.\n";
    }
}

void Game::advanceCombat()
{
    if (!combat_) { return; }

    // If there is another living enemy, set up new combat encounter.
    Scene* scene = player_->location();
    if (scene)
    {
        if (Enemy* next = firstLivingEnemy(*scene))
        {
            beginCombat(combat_->origin, next);
            return;
        }
    }

    resolveCombat();
}

void Game::resolveCombat()
{
    combat_.reset();
    response_ << "\nCOMBAT ENDED.\n";
}
#pragma endregion

#pragma region Oracle
void Game::processOracleInput(const std::string& question)
{
    const std::string normalized = toLowerCase(question);
    const auto words = getWords(normalized);

    if (words.empty())
    {
        response_ << "Ask a question, or type 'leave'.\n";
        return;
    }

    if (words.size() == 1 &&
       (words[0] == "leave"   || words[0] == "bye" ||
        words[0] == "goodbye" || words[0] == "farewell" ||
        words[0] == "quit"    || words[0] == "exit"))
    {
        oracleMode_ = false;
        response_ << oracle_->farewell() << '\n';
        return;
    }

    response_ << "The Oracle gazes into the mist...\n\n"
        << oracle_->consult(question, *level_, *player_) << '\n';
}
#pragma endregion