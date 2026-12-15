
add_executable(Quest
    main.cpp
)

target_link_libraries(Quest
    PRIVATE QuestDomain
)

add_custom_command(TARGET Quest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${PROJECT_SOURCE_DIR}/vocabulary.txt"
        "$<TARGET_FILE_DIR:Quest>/vocabulary.txt"

    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/menus"
        "$<TARGET_FILE_DIR:Quest>/menus"

    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/scenes"
        "$<TARGET_FILE_DIR:Quest>/scenes"

    VERBATIM
)

set_target_properties(Quest PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY
        "$<TARGET_FILE_DIR:Quest>"
)

if(MSVC)
    target_compile_options(QuestDomain PRIVATE /utf-8)
    target_compile_options(Quest PRIVATE /utf-8)
endif()