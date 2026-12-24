cmake_minimum_required(VERSION 3.22)
project(HelloGain VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Downloads JUCE 9.0.7 into the build folder on the first configure.
# It bundles the AAX SDK, so no separate Avid SDK is needed.
include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 9.0.7
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE)
FetchContent_MakeAvailable(JUCE)

set(HELLOGAIN_FORMATS VST3 Standalone)
if(WIN32 OR APPLE)
    list(APPEND HELLOGAIN_FORMATS AAX)
endif()

# Hosts identify the plugin by these two codes, so don't change them after a release.
juce_add_plugin(HelloGain
    COMPANY_NAME "EricLeeFriedman"
    BUNDLE_ID com.ericleefriedman.hellogain
    PLUGIN_MANUFACTURER_CODE Erlf
    PLUGIN_CODE Hgn1
    FORMATS ${HELLOGAIN_FORMATS}
    PRODUCT_NAME "HelloGain"
    MICROPHONE_PERMISSION_ENABLED TRUE # The Mac standalone app can't hear any input without this.
    MICROPHONE_PERMISSION_TEXT "HelloGain plays your audio input back through its volume knob."
    VST3_CATEGORIES Fx Tools)

target_sources(HelloGain PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_compile_definitions(HelloGain PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(HelloGain
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)

# Audio test: runs the plugin's own code on known signals and checks the output.
enable_testing()
add_executable(HelloGainTests Tests/AudioTests.cpp)
target_include_directories(HelloGainTests PRIVATE
    Source $<TARGET_PROPERTY:HelloGain,INCLUDE_DIRECTORIES>)
target_compile_definitions(HelloGainTests PRIVATE
    $<TARGET_PROPERTY:HelloGain,COMPILE_DEFINITIONS>)
target_link_libraries(HelloGainTests PRIVATE HelloGain)
add_test(NAME AudioTests COMMAND HelloGainTests)
