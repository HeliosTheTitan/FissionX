/*
  ==============================================================================

    FissionX - Professional Saturation Plugin
    Solar Productions 2025
    
    A multi-mode saturation plugin with visual feedback
    Inspired by FabFilter Saturn 2

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
enum class SaturationType
{
    Soft = 0,
    Warm,
    Tube,
    Tape,
    Hard,
    Fuzz,
    Destroy
};

//==============================================================================
class FissionXAudioProcessor  : public juce::AudioProcessor,
                                   public juce::AudioProcessorValueTreeState::Listener
{
public:
    //==============================================================================
    FissionXAudioProcessor();
    ~FissionXAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================
    void parameterChanged(const juce::String& parameterID, float newValue) override;
    
    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    
    // Metering for visualization
    std::atomic<float> inputLevelL { 0.0f };
    std::atomic<float> inputLevelR { 0.0f };
    std::atomic<float> outputLevelL { 0.0f };
    std::atomic<float> outputLevelR { 0.0f };
    std::atomic<float> saturationAmount { 0.0f };
    
    // Waveform buffer for visualization
    juce::AudioBuffer<float> waveformBuffer;
    juce::AudioBuffer<float> saturationBuffer; // Shows where saturation is applied
    std::atomic<int> waveformWritePosition { 0 };
    static constexpr int waveformBufferSize = 2048;

private:
    //==============================================================================
    juce::AudioProcessorValueTreeState apvts;
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    
    // DSP Processing
    float processSaturation(float sample, float drive, SaturationType type);
    float softClip(float sample, float drive);
    float warmSaturation(float sample, float drive);
    float tubeSaturation(float sample, float drive);
    float tapeSaturation(float sample, float drive);
    float hardClip(float sample, float drive);
    float fuzzSaturation(float sample, float drive);
    float destroySaturation(float sample, float drive);
    
    // Filters for tone shaping
    juce::dsp::StateVariableTPTFilter<float> inputHighPass;
    juce::dsp::StateVariableTPTFilter<float> toneFilter;
    juce::dsp::Oversampling<float> oversampling;
    
    // Smoothed parameters
    juce::SmoothedValue<float> driveSmoothed;
    juce::SmoothedValue<float> mixSmoothed;
    juce::SmoothedValue<float> outputSmoothed;
    juce::SmoothedValue<float> toneSmoothed;
    
    // Current parameter values
    std::atomic<float> currentDrive { 0.0f };
    std::atomic<float> currentMix { 1.0f };
    std::atomic<float> currentOutput { 0.0f };
    std::atomic<float> currentTone { 0.0f };
    std::atomic<int> currentType { 0 };
    std::atomic<bool> oversamplingEnabled { true };
    
    double currentSampleRate = 44100.0;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FissionXAudioProcessor)
};
