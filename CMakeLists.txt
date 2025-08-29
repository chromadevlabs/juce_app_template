cmake_minimum_required(VERSION 3.19)

if(NOT CMAKE_BUILD_TYPE OR CMAKE_BUILD_TYPE STREQUAL "")
    message("CMAKE_BUILD_TYPE not configured, defaulting to Debug!")
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build." FORCE)
endif()

set(CMAKE_CXX_STANDARD            20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(JUCE_SDK "" CACHE PATH "Path to the JUCE SDK")

if("${JUCE_SDK}" STREQUAL "")
    message("Downloading JUCE from github..")
    include(FetchContent)
    set(FETCHCONTENT_QUIET OFF)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY "https://github.com/juce-framework/JUCE"
        GIT_TAG        "develop"
    )
    FetchContent_MakeAvailable(JUCE)
else()
    message("Using JUCE @ ${JUCE_SDK}")
    add_subdirectory(${JUCE_SDK} JUCE)
endif()

project(juce_app_template VERSION 0.1)

juce_add_gui_app(${PROJECT_NAME})

target_sources(${PROJECT_NAME}
    PRIVATE
        source/main.cpp
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        juce::juce_gui_basics

        juce::juce_recommended_warning_flags
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
)
