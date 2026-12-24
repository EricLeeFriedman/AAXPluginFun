cmake_minimum_required(VERSION 3.22)
project(AAXPluginFun VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Downloads JUCE 9.0.7 once into the build folder on the first configure.
# All plugins in this repo share this single JUCE checkout (which bundles the AAX SDK).
include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 9.0.7
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE)
FetchContent_MakeAvailable(JUCE)

set(AAXPLUGINFUN_FORMATS VST3 Standalone)
if(WIN32 OR APPLE)
    list(APPEND AAXPLUGINFUN_FORMATS AAX)
endif()

enable_testing()

# Plugins (add new plugin subdirectories here)
add_subdirectory(HelloGain)
