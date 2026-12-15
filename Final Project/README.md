# Overview of Classes

## Class Hierarchy:
```
GameObject (id, name, description, virtual describe/examine)
|
+--- Character (abstract: health, inventory, location, interact())
|    |
|    +--- Player (move, take, drop, score)
|    |
|    +--- Townsfolk (cycling dialogue)
|    |
|    +--- Enemy (damage, takeTurn)
|
+--- Item (weight, takeable, virtual use())
|    |
|    +--- Weapon (damage)
|    |
|    +--- Consumable (heals)
|    |
|    +--- LightSource (lamp toggle)
|    |
|    +--- Container (mailbox, sack; open/close)
|
+--- Scene (exits, items, characters)
|
+--- Level (owns all Scenes and NPCs)
```

## Main.cpp
main provides a sample walkthrough of a few scenes. Expected output:
```text
West of House
You are standing in an open field west of a white house.
There is a mailbox here.
Old Man is here.
Exits: north

North of House
You are facing the north side of a white house.
There is a sword here.
There is a lamp here.
Exits: south down

Taken. / Taken.
You are carrying:
 - sword
 - lamp

Attack power: 5
Cellar
You are in a dark and damp cellar.
troll is here.
Exits: up
The troll snarls at you!
The troll hits you for 4 damage.
The troll hits you for 4 damage.
The troll is dead!

Process finished with exit code 0
```

## The Oracle
The Oracle is not a character in any scene: the `Game` owns it, so `talk oracle` (or `ask oracle`) works from every scene
of every level. It opens an audience; type questions, `leave` to end it. It is handed the current `Level` on each question.
Answers come from the first working backend (see `OracleBackend.hpp`):

1. **Ollama** - if a server is running (`OLLAMA_HOST`, default `127.0.0.1:11434`; model from `ORACLE_MODEL`, default `llama3.2`).
2. **Embedded model** - llama.cpp compiled into the game plus a small GGUF model downloaded by CMake on first configure
   (about 1 GB, Qwen2.5-1.5B-Instruct Q4_K_M). Needs nothing installed. Skip with `-DORACLE_EMBEDDED_LLM=OFF`;
   use your own model with `ORACLE_MODEL_PATH=/path/model.gguf`.
3. **Scripted** - no model at all. Answers where/how-to-reach/what-is/how-to-defeat/hint questions exactly from the world data.

`ORACLE_BACKEND=auto|ollama|embedded|scripted` forces one (scripted is always the safety net). `ORACLE_DEBUG=1` shows which backend answered.
Visual Studio `.vcxproj` builds have Ollama + scripted only; open the folder with CMake to get the embedded model.
