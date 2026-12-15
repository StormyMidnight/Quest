# Quest

A Zork-style text adventure written in C++20. The player moves between scenes, takes and uses
items, talks to townsfolk, fights enemies, and can consult an Oracle that answers questions about
the world. The game is split into a dependency-free domain library (`QuestDomain`), a thin console
frontend (`Quest`), and a GoogleTest suite (`QuestTests`).

- No third-party libraries are required to build or play the game.
- GoogleTest is downloaded automatically the first time the tests are configured.
- The Oracle works offline out of the box (a scripted backend answers from the world data) and
  can optionally use a local Ollama server or an embedded llama.cpp model.

---

## Quick start

```bash
# Configure and build everything (game + tests)
cmake -S FinalProject -B build -DBUILD_TESTING=ON
cmake --build build --config Release

# Play (run from the build directory so the data files are found)
./build/Quest/Quest          # Linux/macOS
# .\build\Quest\Release\Quest.exe   # Windows, multi-config generators

# Run the tests
ctest --test-dir build --output-on-failure
```

CMake copies `vocabulary.txt`, `menus/` and `scenes/` next to the executable after every build,
so the game can always be launched from its own output directory.

---

## Building

### Requirements

- A C++20 compiler (MSVC 2022, GCC 11+, or Clang 14+)
- CMake 3.20 or newer

### CMake

`FinalProject/CMakeLists.txt` is the top-level build. It adds three subdirectories:

| Directory | Target | Purpose |
| --- | --- | --- |
| `QuestDomain/` | `QuestDomain` (static library) | All game logic and data types |
| `Quest/` | `Quest` (executable) | Console entry point |
| `QuestTests/` | `QuestTests` (executable) | GoogleTest suite, only when `BUILD_TESTING` is on |

Build options:

| Option | Default | Meaning |
| --- | --- | --- |
| `BUILD_TESTING` | `ON` | Build the test harness and register tests with CTest |
| `ORACLE_EMBEDDED_LLM` | `OFF` | Fetch llama.cpp, download a small GGUF model, and compile in the embedded Oracle backend |
| `LLAMA_CPP_TAG` | `b6000` | llama.cpp release tag used when the embedded backend is enabled |
| `ORACLE_MODEL_URL` | Qwen2.5-1.5B-Instruct Q4_K_M | Model downloaded by CMake when the embedded backend is enabled |
| `ORACLE_MODEL_SHA256` | *(empty)* | Optional checksum for the downloaded model |

Enabling the embedded model adds a large one-time download (about 1 GB). If the download fails the
configure step only warns; the game still builds and falls back to Ollama or scripted answers.

### Visual Studio

Open `FinalProject.slnx` at the repository root (or `FinalProject/FinalProject.vcxproj` directly).
The hand-maintained project file builds the game with the Ollama and scripted Oracle backends only.
Use the CMake build if you want the embedded model, the tests, or a build that is generated from the
current file list.

---

## Playing

The game starts a new game immediately and reads commands from standard input, one line at a time.
Words are case-insensitive, filler words (`the`, `a`, `with`, `to`, ...) are ignored, and each
vocabulary entry has aliases.

### Commands

These work at any time and never consume a turn.

| Command | Aliases | Effect |
| --- | --- | --- |
| `help` | `h`, `?`, `about` | Show the help menu |
| `inventory` | `i`, `inv` | List what you are carrying |
| `status` | `sts`, `stats`, `health` | Show health, attack power and score |
| `location` | `area`, `room`, `scene` | Describe the current scene |
| `map` | | Show the map of the current level |
| `back` | `return` | Return to the previous scene |
| `restart` | | Start a new game |
| `clear` | `clr` | Clear the screen |
| `quit` | `exit`, `leave`, `end` | Leave the game |

### Actions

Actions usually take a target: `take sword`, `go north`, `talk merchant`, `attack troll`.

| Action | Aliases | Target |
| --- | --- | --- |
| `go` | `walk`, `move`, `travel`, `venture`, `continue`, `run` | A direction or scene |
| `take` | `get`, `grab`, `pickup` | An item in the scene |
| `drop` | `discard`, `toss`, `remove` | An item in your inventory |
| `inspect` | `examine`, `look`, `view`, `read`, `study` | An item or feature |
| `search` | `rummage`, `scan` | A container or scene |
| `use` | `apply`, `consume` | An item you carry |
| `open` | `unseal` | A container |
| `close` | `shut` | A container |
| `talk` | `speak`, `chat`, `ask`, `consult` | A character (or `oracle`) |
| `attack` | `hit`, `strike`, `fight` | An enemy in the scene |

Directions are `north`, `south`, `east`, `west`, `up` and `down`. Yes/no prompts accept
`yes`/`ye`/`yeah`/`yep` and `no`/`nah`/`nope`.

---

## Project layout

Every source, data and project file in the repository:

```text
ZorkProject/
├── .gitattributes
├── .gitignore
├── FinalProject.slnx                       # Visual Studio solution (x64/x86)
└── FinalProject/
    ├── README.md                           # this document
    ├── CMakeLists.txt                      # top-level build: domain, game, tests, Oracle options
    ├── FinalProject.vcxproj                # hand-maintained Visual Studio project
    ├── FinalProject.vcxproj.filters        # Visual Studio file grouping
    ├── XMLGoogleTestResults.xml            # sample JUnit output from a test run
    ├── cmake_test_discovery_ee2951b510.json  # generated by gtest_discover_tests
    ├── vocabulary.txt                      # command/action/direction/decision/filler keywords
    ├── menus/
    │   └── newgame_menu.txt                # ASCII title art shown at start
    ├── scenes/
    │   ├── game_scenes.txt                 # placeholder, currently empty
    │   └── unique_scenes.txt               # placeholder, currently empty
    │
    ├── Quest/                              # console frontend
    │   ├── CMakeLists.txt                  # builds the executable and copies the data files
    │   └── main.cpp                        # entry point; runs Game and reports startup failures
    │
    ├── QuestDomain/                        # game library
    │   ├── CMakeLists.txt                  # static library source list
    │   │
    │   ├── GameObject.hpp                  # root of the hierarchy: id, name, description
    │   ├── Character.hpp                   # abstract character: health, inventory, location
    │   ├── Character.cpp                   # health, damage, healing, item lookup
    │   ├── Player.hpp                      # the player: move/take/drop/use/attack/score
    │   ├── Player.cpp                      # implements those player actions
    │   ├── Enemy.hpp                       # enemy character with dialogue and damage
    │   ├── Enemy.cpp                       # attack resolution and taunts
    │   ├── TownsFolk.hpp                   # townsfolk character with cycling dialogue
    │   ├── Townsfolk.cpp                   # advances through the dialogue lines
    │   ├── Item.hpp                        # item base: weight, takeable, droppable, use()
    │   ├── Item.cpp                        # default use/describe behaviour
    │   ├── Weapon.hpp                      # item that adds damage
    │   ├── Weapon.cpp                      # weapon use/describe
    │   ├── Consumable.hpp                  # one-shot healing item
    │   ├── Consumable.cpp                  # applies healing once
    │   ├── LightSource.hpp                 # item that can be lit to illuminate dark scenes
    │   ├── LightSource.cpp                 # toggles lit state
    │   ├── Container.hpp                   # openable item that holds other items
    │   ├── Container.cpp                   # open/close, put/take, contents description
    │   ├── Note.hpp                        # readable item whose description is its text
    │   ├── Note.cpp                        # returns the note text
    │   ├── Key.hpp                         # header-only key item (no extra behaviour)
    │   │
    │   ├── Scene.hpp                       # a location: exits, items, characters, darkness
    │   ├── Scene.cpp                       # describe(), exits, item/character lookup
    │   ├── Level.hpp                       # owns every Scene and non-player Character
    │   ├── Level.cpp                       # scene/character ownership, connections, start scene
    │   ├── World.hpp                       # draft container for multiple Levels and the player
    │   ├── World.cpp                       # level add/remove/travel (not built by CMake)
    │   ├── ExitSetting.hpp                 # visibility/passability flags for an exit
    │   │
    │   ├── Game.hpp                        # game loop, command dispatch, Oracle ownership
    │   ├── Game.cpp                        # initialization, execution, help/title output
    │   │
    │   ├── InputType.hpp                   # Command/Action/Decision/Filler enum + parsing
    │   ├── Command.hpp                     # single-word commands enum + parsing
    │   ├── Command.cpp                     # command names for display
    │   ├── Action.hpp                      # actions, actionable types, action context
    │   ├── Action.cpp                      # action names for display
    │   ├── Decision.hpp                    # yes/no enum + parsing
    │   ├── Decision.cpp                    # decision names for display
    │   ├── Direction.hpp                   # compass directions, opposite(), parsing
    │   ├── Direction.cpp                   # direction names and opposites
    │   ├── EnumParser.hpp                  # generic enum-from-string helper
    │   ├── InputError.hpp                  # parse failures (empty, unknown verb, missing context)
    │   ├── InputHandler.hpp                # normalize, tokenize and parse a raw line
    │   ├── InputHandler.cpp                # implements the input pipeline
    │   ├── VocabDictionary.hpp             # keyword table backed by vocabulary.txt
    │   ├── VocabDictionary.cpp             # loads and validates vocabulary.txt
    │   ├── Result.hpp                      # small Ok/Err return type
    │   ├── StringTools.hpp                 # split, getWords, toLowerCase
    │   ├── StringTools.cpp                 # implements those helpers
    │   ├── FileTools.hpp                   # read a whole file into a string
    │   ├── FileTools.cpp                   # implements the file reader
    │   │
    │   ├── ScenesLib.hpp                   # scene ids/names and scene factories
    │   ├── ScenesLib.cpp                   # builds the valley, arch, brook and cave scenes
    │   ├── LevelsLib.hpp                   # level ids/names and level factories
    │   ├── LevelsLib.cpp                   # builds the Plains and Town levels
    │   ├── WeaponsLib.hpp                  # weapon ids, damage tiers and factories
    │   ├── WeaponsLib.cpp                  # creates sword, rusty sword, rock
    │   ├── LightSourcesLib.hpp             # torch/flashlight ids and factories
    │   ├── LightSourcesLib.cpp             # creates torch and flashlight
    │   ├── ContainersLib.hpp               # corpse container id and factory
    │   ├── ContainersLib.cpp               # creates the corpse container
    │   ├── EnemiesLib.hpp                  # troll ids, dialogue and factories
    │   ├── EnemiesLib.cpp                  # creates young and adult trolls
    │   ├── TownsfolkLib.hpp                # merchant id and factory
    │   ├── TownsfolkLib.cpp                # creates the merchant
    │   ├── NotesLib.hpp                    # note factory
    │   ├── NotesLib.cpp                    # creates the leaflet
    │   ├── CluesLib.hpp                    # header-only footprints clue factory
    │   ├── OraclesLib.hpp                  # Oracle id/name and factory
    │   ├── OraclesLib.cpp                  # creates the Oracle
    │   │
    │   ├── Oracle.hpp                      # the Oracle: greeting, farewell, consult, forget
    │   ├── Oracle.cpp                      # prompt building, world snapshot, backend fallback
    │   ├── OracleBackend.hpp               # backend interface and request struct
    │   ├── OracleBackends.cpp              # Ollama backend, scripted backend, backend selection
    │   ├── OllamaClient.hpp                # minimal HTTP client for a local Ollama server
    │   ├── OllamaClient.cpp                # POSIX/Winsock implementation of POST /api/chat
    │   ├── LlamaBackend.hpp                # embedded llama.cpp backend (optional)
    │   └── LlamaBackend.cpp                # compiled only with ORACLE_EMBEDDED_LLM
    │
    └── QuestTests/                         # GoogleTest suite
        ├── CMakeLists.txt                  # downloads GoogleTest, builds and registers the tests
        ├── InputHandlerTests.cpp           # input normalization, tokenizing, parsing errors
        ├── ContainerTests.cpp              # open/close, put/take, contents
        ├── ConsumablesTests.cpp            # healing, single use, limits
        ├── PlayerTests.cpp                 # move, take, drop, use, attack, inventory, score
        ├── SceneTests.cpp                  # describe, exits, items, characters, darkness
        └── OracleTests.cpp                 # greeting, farewell, consult, forget
```

---

## Architecture

### Object model

```text
GameObject (id, name, description, virtual describe/examine)
│
├── Character (abstract: health, inventory, location, interact())
│    ├── Player (move, take, drop, use, attack, score)
│    ├── Townsfolk (cycling dialogue)
│    └── Enemy (damage, takeTurn, taunts)
│
├── Item (weight, takeable, droppable, virtual use())
│    ├── Weapon (damage)
│    ├── Consumable (heals once)
│    ├── LightSource (lit toggle)
│    ├── Container (open/close, holds items)
│    ├── Note (readable text)
│    └── Key (plain item)
│
├── Scene (exits, items, characters, darkness)
│
├── Level (owns all Scenes and non-player Characters)
│
└── World (draft: would own several Levels and the player)
```

### Ownership

- A `Level` owns its `Scene`s and every non-player `Character` through `std::unique_ptr`.
- A `Scene` owns the `Item`s lying in it, but holds characters as non-owning `Character*`,
  because the `Level` owns them. Moving a character only relocates the pointer.
- A `Character` (including the `Player`) owns its own inventory of `Item`s. `take`, `drop`,
  `put` and `Container::take` transfer ownership rather than copying.
- `Game` owns the current `Level`, the `Player` and the `Oracle`, so the Oracle survives restarts.

### Input pipeline

1. `normalizeInput()` lowercases the raw line and splits it into words.
2. `tokenizeWords()` looks each word up in the `VocabDictionary` and keeps the recognized ones.
3. `parsedInput()` returns `Result<ParsedInput, InputError>`, where `ParsedInput` is a
   `std::variant<ActionInput, CommandInput>`. Errors describe empty input, an unknown verb, or a
   missing target.
4. `Game` executes commands directly and routes actions to the player, scene or NPC involved.

### Content libraries

All `*Lib` files live in the `GameObjectsLib` namespace. They keep the ids, names and prose for a
kind of object in one place and expose factory functions (`createSword()`, `createPlainsLevel()`,
`createYoungTroll()`, ...), so the world can be assembled without hard-coding strings in `Game.cpp`.

---

## The Oracle

The Oracle is not a character in any scene: the `Game` owns it, so `talk oracle` (or `ask oracle`,
`consult the oracle`) works from every scene of every level. Consulting it opens an audience — ask
questions and type `leave` to end it. Before every answer it receives a fresh snapshot of the level
and the asker's state, so it always knows what is currently true.

Answers come from the first backend that works:

1. **Ollama** — used when a local server answers. Configured with `OLLAMA_HOST`
   (default `127.0.0.1:11434`) and `ORACLE_MODEL` (default `llama3.2`).
2. **Embedded model** — llama.cpp compiled into the game plus a small GGUF model downloaded by
   CMake on first configure. Needs nothing installed. Enable with `-DORACLE_EMBEDDED_LLM=ON`;
   skip the download with your own model via `ORACLE_MODEL_PATH=/path/model.gguf`.
3. **Scripted** — no model and no network. Answers where / how-to-reach / what-is /
   how-to-defeat / hint questions directly from the world data. This backend always works, so the
   Oracle never fails to reply.

| Variable | Values | Purpose |
| --- | --- | --- |
| `ORACLE_BACKEND` | `auto` (default), `ollama`, `embedded`, `scripted` | Force one backend |
| `ORACLE_DEBUG` | `1` | Print which backend answered |
| `OLLAMA_HOST` | `host:port` | Ollama server address |
| `ORACLE_MODEL` | model name | Ollama model to use |
| `ORACLE_MODEL_PATH` | path to a `.gguf` | Override the embedded model file |

`forget()` clears the remembered conversation, which `Game::initialize()` calls whenever a new game
starts.

---

## Tests

The test suite uses [GoogleTest](https://github.com/google/googletest) v1.16.0, fetched with
`FetchContent` by `QuestTests/CMakeLists.txt` on the first configure and cached afterwards. That
file owns the dependency, so the harness can also be configured on its own:

```bash
# As part of the whole project
cmake -S FinalProject -B build -DBUILD_TESTING=ON
cmake --build build --target QuestTests
ctest --test-dir build --output-on-failure

# Or standalone, from a fresh build directory
cd FinalProject/QuestTests
cmake -S . -B build
cmake --build build
./build/QuestTests
```

`QuestTests` links against `QuestDomain` and `gtest_main`, so tests call the real game classes. It
copies `vocabulary.txt` next to the test binary, and `gtest_discover_tests` runs each test with
`FinalProject/` as its working directory. The suite currently reports 101 tests across the six test
files, covering the input pipeline, containers, consumables, the player, scenes and the Oracle.
The Oracle tests force `ORACLE_BACKEND=scripted`, so they never need a network connection or a model.

---

## Data files

| File | Used by | Notes |
| --- | --- | --- |
| `vocabulary.txt` | `VocabDictionary` | Pipe-separated `TYPE|word|aliases` lines. Copy it next to the executable. |
| `menus/newgame_menu.txt` | `Game` | ASCII art printed when a new game starts. |
| `scenes/game_scenes.txt` | — | Reserved for data-driven scenes; currently empty. |
| `scenes/unique_scenes.txt` | — | Reserved for unique scene data; currently empty. |

The two `scenes/` files and `menus/` are copied to the build output by the post-build step, so the
game reads them relative to its own directory.

---

## Notes and known gaps

- `World` is a draft: `World.cpp` is not part of the `QuestDomain` target and `Game` drives a
  single `Level` directly, creating the player itself.
- `FinalProject.vcxproj` is maintained by hand and does not list `QuestTests` or the new test files;
  use the CMake build for the complete, current file list.
- `ExitSetting` and `Key` are defined but not yet used by `Scene`/`Level` or any factory.
- The `scenes/*.txt` files are empty placeholders, so all world content currently comes from the
  `*Lib` factories.

## Future Work

- Adding more levels and scenes to extend the game.
- Implementing a way to save the player's progress in the game.
- Implementing a trading system with townsfolk to purchase more gear and additional consumables.
- And much more.
