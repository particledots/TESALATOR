// The plugin wrapper. It talks to Logic, reads the control values, the MIDI and the side chain and passes them to the
// engine. It contains no sound-making code.

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <tesalator/Engine.h>
#include "Parameters.h"

class TesalatorAudioProcessor : public juce::AudioProcessor
{
public:
    TesalatorAudioProcessor();
    ~TesalatorAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override  { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 10.0; }   // the longest Release

    // One program, "Init" (every control at its default). The factory presets arrive in 0.2.0.
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return "Init"; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getValueTreeState() { return apvts; }
    tesalator::Params readParams() const;                              // what the engine is given
    tesalator::Engine& getEngine() { return engine; }
    void setScopeActive (bool on) { engine.setScopeActive (on); }     // the panel is open: record the scopes

    // The panel's zoom (saved with the project). Index into kZooms.
    static constexpr int kNumZooms = 5;
    static constexpr float kZooms[kNumZooms] = { 0.75f, 1.0f, 1.25f, 1.5f, 2.0f };
    static constexpr int kDefaultZoom = 1;
    int getZoom() const { return zoom.load(); }
    void setZoom (int z) { zoom = juce::jlimit (0, kNumZooms - 1, z); }

private:
    void handleMidi (const juce::MidiMessage&);

    juce::AudioProcessorValueTreeState apvts;
    tesalator::Engine engine;
    std::atomic<int> zoom { kDefaultZoom };
    juce::AudioBuffer<float> sidechainCopy;              // the side chain, mixed to mono, before the output is written

    // Fast access to the current control values (audio thread).
    std::atomic<float> *coarse {}, *fine {}, *lfoMode {}, *sub {}, *srcRatio {}, *srcFine {}, *srcWave {}, *srcKeys {};
    std::atomic<float> *fmFrom {}, *fmDepth {}, *fmType {}, *syncFrom {}, *pwmWidth {}, *pwmShape {}, *pwmFrom {}, *pwmAmount {};
    std::atomic<float> *fold {}, *symmetry {}, *foldFrom {}, *lfoRate {}, *lfoWave {}, *scGain {}, *mix[5] {}, *volume {};
    std::atomic<float> *envA {}, *envD {}, *envS {}, *envR {}, *velocity {}, *ampMode {};
    std::atomic<float> *voices {}, *glide {}, *snap {}, *scale {}, *key {}, *quality {};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TesalatorAudioProcessor)
};
