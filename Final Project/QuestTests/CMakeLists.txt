
# GoogleTest is configured in the root CMakeLists.txt.

add_executable(QuestTests
    InputHandlerTests.cpp
    ContainerTests.cpp
    ConsumablesTests.cpp
    PlayerTests.cpp
    SceneTests.cpp
    OracleTests.cpp
)

target_link_libraries(QuestTests
    PRIVATE
        QuestDomain
        GTest::gtest_main
)

# Copy runtime vocabulary.
add_custom_command(TARGET QuestTests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${PROJECT_SOURCE_DIR}/vocabulary.txt"
        "$<TARGET_FILE_DIR:QuestTests>/vocabulary.txt"
    VERBATIM
)

include(GoogleTest)

gtest_discover_tests(QuestTests
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)
