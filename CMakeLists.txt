cmake_minimum_required(VERSION 3.22)

# Universal binary for macOS 10.13 High Sierra or later (the oldest target current Xcode can build;
# the Apple Silicon slice needs 11.0 and Xcode raises it for that slice automatically). Must be set before project().
if(NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "Minimum macOS version")
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "Universal binary")
else()
    set(CMAKE_OSX_DEPLOYMENT_TARGET "12.0" CACHE STRING "Minimum iOS version")
endif()

project(HB500 VERSION 1.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(HB500_TESTS_ONLY "Build only the DSP tests (no JUCE download)" OFF)
option(HB500_RENDER_TOOL "Also build the headless faceplate renderer used for the guide's screenshots" OFF)
set(HB500_JUCE_DIR "" CACHE PATH "Use a local JUCE checkout instead of downloading it")

# ---------------------------------------------------------------- tests
add_executable(hb500_tests tests/core_test.cpp)
target_include_directories(hb500_tests PRIVATE Source)
if(HB500_TESTS_ONLY)
    return()
endif()

# ---------------------------------------------------------------- JUCE
if(HB500_JUCE_DIR)
    add_subdirectory(${HB500_JUCE_DIR} JUCE EXCLUDE_FROM_ALL)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.10
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

# ---------------------------------------------------------------- formats
if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    set(_default_formats "AUv3;Standalone")
elseif(APPLE)
    set(_default_formats "AU;VST3;Standalone")
else()
    set(_default_formats "VST3;Standalone")
endif()
set(HB500_FORMATS "${_default_formats}" CACHE STRING "Plug-in formats to build")

set(BUNDLE_ID "com.humblebexaraudio.hb500")
if(APPLE AND NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
    set(_copy_after_build TRUE)
else()
    set(_copy_after_build FALSE)
endif()

juce_add_plugin(HB500
    COMPANY_NAME "Humble Bexar Audio"
    COMPANY_WEBSITE "https://humblebexaraudio.com"
    BUNDLE_ID ${BUNDLE_ID}
    PLUGIN_MANUFACTURER_CODE Hmbx          # keep the same in every version
    PLUGIN_CODE Msnp                       # keep the same in every version
    PRODUCT_NAME "HB500"
    DESCRIPTION "500-series style preamp: gain, tone, input VU"
    FORMATS ${HB500_FORMATS}
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    AU_MAIN_TYPE kAudioUnitType_Effect
    VST3_CATEGORIES Fx Tools
    COPY_PLUGIN_AFTER_BUILD ${_copy_after_build}
    HARDENED_RUNTIME_ENABLED TRUE
    REQUIRES_FULL_SCREEN FALSE
    IPHONE_SCREEN_ORIENTATIONS UIInterfaceOrientationPortrait UIInterfaceOrientationPortraitUpsideDown
    IPAD_SCREEN_ORIENTATIONS UIInterfaceOrientationPortrait UIInterfaceOrientationLandscapeLeft UIInterfaceOrientationLandscapeRight
    STATUS_BAR_HIDDEN TRUE)

juce_add_binary_data(HB500FontData
    HEADER_NAME HB500Fonts.h
    NAMESPACE HB500Fonts
    SOURCES
        Resources/fonts/FiraSans-Bold.ttf
        Resources/fonts/FiraSans-SemiBold.ttf
        Resources/fonts/FiraSans-Medium.ttf)
set_target_properties(HB500FontData PROPERTIES POSITION_INDEPENDENT_CODE ON)

target_sources(HB500 PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_compile_definitions(HB500 PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

# Humble Bexar bear head logo for the faceplate label (Source/BexarLogo.h)
juce_add_binary_data(HB500BexarLogoData HEADER_NAME BexarLogoData.h NAMESPACE BexarLogoData SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/Resources/logo/humble-bexar-bear-head.png
    ${CMAKE_CURRENT_SOURCE_DIR}/Resources/logo/humble-bexar-bear-head-cream.png)
set_target_properties(HB500BexarLogoData PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_link_libraries(HB500 PRIVATE HB500BexarLogoData)

target_link_libraries(HB500
    PRIVATE
        HB500FontData
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

# ---------------------------------------------------------------- screenshot renderer (dev tool)
if(HB500_RENDER_TOOL)
    juce_add_console_app(HB500Render PRODUCT_NAME "HB500Render")
    target_link_libraries(HB500Render PRIVATE HB500BexarLogoData)
    target_sources(HB500Render PRIVATE
        tools/render_faceplate.cpp
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp)
    target_compile_definitions(HB500Render PRIVATE
        JucePlugin_Name="HB500"
        JucePlugin_Manufacturer="Humble Bexar Audio"
        JucePlugin_VersionString="1.1.0"
        JucePlugin_IsSynth=0 JucePlugin_WantsMidiInput=0 JucePlugin_ProducesMidiOutput=0
        JucePlugin_IsMidiEffect=0 JucePlugin_EditorRequiresKeyboardFocus=0
        HB500_RENDER_ONLY=1
        JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_ALSA=0 JUCE_JACK=0 JUCE_USE_XRANDR=0 JUCE_USE_XINERAMA=0 JUCE_USE_XSHM=0
        JUCE_USE_XCURSOR=0 JUCE_USE_XRENDER=0 JUCE_MODAL_LOOPS_PERMITTED=1)
    target_link_libraries(HB500Render PRIVATE
        HB500FontData juce::juce_audio_processors juce::juce_dsp juce::juce_gui_extra
        juce::juce_recommended_config_flags)
endif()
