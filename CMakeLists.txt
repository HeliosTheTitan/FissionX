cmake_minimum_required(VERSION 3.22)

project(FissionX VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add JUCE - adjust path as needed
add_subdirectory(JUCE)

# Define the plugin
juce_add_plugin(FissionX
    COMPANY_NAME "Solar Productions"
    COMPANY_COPYRIGHT "Copyright 2025 Solar Productions"
    COMPANY_WEBSITE "https://solarproductions.audio"
    COMPANY_EMAIL "contact@solarproductions.audio"
    
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    
    COPY_PLUGIN_AFTER_BUILD TRUE
    
    PLUGIN_MANUFACTURER_CODE SoPr
    PLUGIN_CODE FisX
    
    FORMATS VST3 AU Standalone
    
    PRODUCT_NAME "FissionX"
    
    VST3_CATEGORIES "Fx" "Distortion"
    AU_MAIN_TYPE "kAudioUnitType_Effect"
)

# Source files
target_sources(FissionX
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
)

# Compile definitions
target_compile_definitions(FissionX
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_REPORT_APP_USAGE=0
        
        # Plugin-specific defines
        JucePlugin_Name="FissionX"
        JucePlugin_Desc="Professional Multi-Mode Saturation"
        JucePlugin_Manufacturer="Solar Productions"
        JucePlugin_ManufacturerWebsite="https://solarproductions.audio"
        JucePlugin_ManufacturerEmail="contact@solarproductions.audio"
        JucePlugin_ManufacturerCode=0x536f5072
        JucePlugin_PluginCode=0x44656c58
        JucePlugin_IsSynth=0
        JucePlugin_WantsMidiInput=0
        JucePlugin_ProducesMidiOutput=0
        JucePlugin_IsMidiEffect=0
        JucePlugin_EditorRequiresKeyboardFocus=0
        JucePlugin_Version=1.0.0
        JucePlugin_VersionCode=0x10000
        JucePlugin_VersionString="1.0.0"
        JucePlugin_VSTUniqueID=JucePlugin_PluginCode
        JucePlugin_VSTCategory=kPlugCategEffect
)

# Link required JUCE modules
target_link_libraries(FissionX
    PRIVATE
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_plugin_client
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
