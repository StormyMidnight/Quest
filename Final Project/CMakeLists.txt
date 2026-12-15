
cmake_minimum_required(VERSION 3.20)

project(Quest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTING "Build and register Quest GoogleTest suites" OFF)
include(CTest)

# -------------------------------------------------------
# Core Game Library
# -------------------------------------------------------

add_subdirectory(QuestDomain)

option(
    ORACLE_EMBEDDED_LLM
    "Bundle llama.cpp and a small model"
    OFF
)

set(
    LLAMA_CPP_TAG "b6000"
    CACHE STRING "llama.cpp release tag"
)

set(
    ORACLE_MODEL_URL
    "https://huggingface.co/Qwen/Qwen2.5-1.5B-Instruct-GGUF/resolve/main/qwen2.5-1.5b-instruct-q4_k_m.gguf"
    CACHE STRING "Oracle GGUF model URL"
)

set(
    ORACLE_MODEL_SHA256 ""
    CACHE STRING "Optional SHA256 for model verification"
)

if(ORACLE_EMBEDDED_LLM)

    include(FetchContent)

    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    set(LLAMA_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(LLAMA_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(LLAMA_BUILD_SERVER OFF CACHE BOOL "" FORCE)
    set(LLAMA_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
    set(LLAMA_BUILD_COMMON OFF CACHE BOOL "" FORCE)
    set(LLAMA_CURL OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        llama
        GIT_REPOSITORY https://github.com/ggml-org/llama.cpp.git
        GIT_TAG ${LLAMA_CPP_TAG}
        GIT_SHALLOW TRUE
    )

    FetchContent_MakeAvailable(llama)

    # Add embedded backend to the domain library

    target_sources(QuestDomain PRIVATE
        "${PROJECT_SOURCE_DIR}/QuestDomain/LlamaBackend.cpp"
    )

    target_link_libraries(QuestDomain PUBLIC llama)

    target_compile_definitions(QuestDomain PRIVATE
        ORACLE_WITH_LLAMA
    )

    # Model location

    set(
        ORACLE_MODEL_FILE
        "${CMAKE_BINARY_DIR}/models/oracle.gguf"
    )

    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/models")

    if(NOT EXISTS "${ORACLE_MODEL_FILE}")

        message(STATUS "Downloading Oracle model...")

        set(_oracle_hash_args "")

        if(ORACLE_MODEL_SHA256)
            set(
                _oracle_hash_args
                EXPECTED_HASH SHA256=${ORACLE_MODEL_SHA256}
            )
        endif()

        file(
            DOWNLOAD
            "${ORACLE_MODEL_URL}"
            "${ORACLE_MODEL_FILE}.part"
            SHOW_PROGRESS
            STATUS _oracle_status
            ${_oracle_hash_args}
        )

        list(GET _oracle_status 0 _oracle_code)

        if(_oracle_code EQUAL 0)

            file(
                RENAME
                "${ORACLE_MODEL_FILE}.part"
                "${ORACLE_MODEL_FILE}"
            )

        else()

            file(REMOVE "${ORACLE_MODEL_FILE}.part")

            message(WARNING
                "Oracle model download failed. "
                "Falling back to Ollama or scripted answers."
            )

        endif()

    endif()

    target_compile_definitions(QuestDomain PRIVATE
        ORACLE_DEFAULT_MODEL_PATH=\"${ORACLE_MODEL_FILE}\"
    )

endif()

# -------------------------------------------------------
# Console Frontend
# -------------------------------------------------------

add_subdirectory(Quest)

# -------------------------------------------------------
# GoogleTest
# -------------------------------------------------------

if(BUILD_TESTING)

    # Reuse an installed GoogleTest package when available (for example via vcpkg).
    find_package(GTest CONFIG QUIET)

    # Otherwise download GoogleTest once, for the entire solution.
    if(NOT TARGET GTest::gtest_main)
        include(FetchContent)

        # Match the MSVC runtime configuration of the project.
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.16.0.zip
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_subdirectory(QuestTests)

endif()

