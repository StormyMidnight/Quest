
add_library(QuestDomain STATIC
    Action.cpp
    Character.cpp
    Command.cpp
    Consumable.cpp
    Container.cpp
    ContainersLib.cpp
    Decision.cpp
    Direction.cpp
    EnemiesLib.cpp
    Enemy.cpp
    FileTools.cpp
    Game.cpp
    InputHandler.cpp
    Item.cpp
    Level.cpp
    LevelsLib.cpp
    LightSource.cpp
    LightSourcesLib.cpp
    Note.cpp
    NotesLib.cpp
    OllamaClient.cpp
    Oracle.cpp
    OracleBackends.cpp
    Player.cpp
    Scene.cpp
    ScenesLib.cpp
    StringTools.cpp
    Townsfolk.cpp
    TownsfolkLib.cpp
    VocabDictionary.cpp
    Weapon.cpp
    WeaponsLib.cpp
    ConsumablesLib.cpp 
    GameScreen.cpp 
    ConsoleTools.cpp)

target_include_directories(QuestDomain
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

if(WIN32)
    target_link_libraries(QuestDomain PUBLIC ws2_32)
endif()
