cmake_minimum_required(VERSION 3.22)
project(ProteinFoldMusic VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(APPLE)
  set(CMAKE_OSX_DEPLOYMENT_TARGET "10.15" CACHE STRING "" FORCE)
endif()

include(FetchContent)
FetchContent_Declare(JUCE
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG 8.0.6
  GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(ProteinFoldMusic
  COMPANY_NAME "Protein Fold Music"
  BUNDLE_ID com.proteinfoldmusic.plugin
  IS_SYNTH TRUE
  NEEDS_MIDI_INPUT FALSE
  NEEDS_MIDI_OUTPUT TRUE
  IS_MIDI_EFFECT FALSE
  EDITOR_WANTS_KEYBOARD_FOCUS FALSE
  COPY_PLUGIN_AFTER_BUILD FALSE
  PLUGIN_MANUFACTURER_CODE Pfmu
  PLUGIN_CODE Pfm1
  FORMATS AU VST3 Standalone
  PRODUCT_NAME "Protein Fold Music")

juce_add_binary_data(ProteinFoldMusicData SOURCES Resources/proteins.bin)
set_target_properties(ProteinFoldMusicData PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

target_sources(ProteinFoldMusic PRIVATE
  Source/PluginProcessor.cpp
  Source/PluginEditor.cpp
  Source/ProteinData.cpp
  Source/Sequencer.cpp)

target_compile_definitions(ProteinFoldMusic PUBLIC
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0
  JUCE_DISPLAY_SPLASH_SCREEN=0
  JUCE_REPORT_APP_USAGE=0)

target_link_libraries(ProteinFoldMusic
  PRIVATE
    ProteinFoldMusicData
    juce::juce_audio_utils
    juce::juce_dsp
  PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags)
