# TesalatorCheck: a console program that runs the plugin layer (controls, saved state, Init, quality switching, MIDI,
# side chain, the panel) without a host. It compiles the plugin's own source files, so what it checks is what Logic
# gets. Not part of the plugin; the build workflow runs it on every push.

juce_add_console_app(TesalatorCheck PRODUCT_NAME "TesalatorCheck")

target_sources(TesalatorCheck PRIVATE
    Check.cpp
    ../plugin/Source/Parameters.cpp
    ../plugin/Source/PluginProcessor.cpp
    ../plugin/Source/PluginEditor.cpp
    ../plugin/Source/Controls.cpp
)

target_include_directories(TesalatorCheck PRIVATE ../plugin/Source)

target_compile_definitions(TesalatorCheck PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_ALSA=0
    JUCE_JACK=0
    JUCE_MODAL_LOOPS_PERMITTED=0
    TESALATOR_GOLDEN_DIR="${CMAKE_CURRENT_SOURCE_DIR}/golden"
    JucePlugin_Name="TESALATOR"
    JucePlugin_VersionString="${PROJECT_VERSION}"
)

target_link_libraries(TesalatorCheck
    PRIVATE
        tesalator_engine
        tesalator_engine010
        TesalatorFonts
        juce::juce_audio_processors
        juce::juce_gui_basics
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)
