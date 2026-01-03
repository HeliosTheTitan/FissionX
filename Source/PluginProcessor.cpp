/*
  ==============================================================================

    FissionX - Professional Saturation Plugin
    Solar Productions 2025
    
    Multi-mode saturation DSP processing

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
FissionXAudioProcessor::FissionXAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#endif
    apvts(*this, nullptr, "Parameters", createParameterLayout()),
    oversampling(2, 2, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR)
{
    // Initialize waveform buffers
    waveformBuffer.setSize(2, waveformBufferSize);
    waveformBuffer.clear();
    saturationBuffer.setSize(2, waveformBufferSize);
    saturationBuffer.clear();
    
    // Add parameter listeners
    apvts.addParameterListener("drive", this);
    apvts.addParameterListener("mix", this);
    apvts.addParameterListener("output", this);
    apvts.addParameterListener("tone", this);
    apvts.addParameterListener("type", this);
    apvts.addParameterListener("oversample", this);
}

FissionXAudioProcessor::~FissionXAudioProcessor()
{
    apvts.removeParameterListener("drive", this);
    apvts.removeParameterListener("mix", this);
    apvts.removeParameterListener("output", this);
    apvts.removeParameterListener("tone", this);
    apvts.removeParameterListener("type", this);
    apvts.removeParameterListener("oversample", this);
}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout FissionXAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    
    // Drive (0-100%)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("drive", 1),
        "Drive",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f, 0.7f),
        25.0f,
        juce::AudioParameterFloatAttributes()
            .withStringFromValueFunction([](float value, int) { return juce::String(value, 1) + "%"; })));
    
    // Mix (dry/wet)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("mix", 1),
        "Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f),
        100.0f,
        juce::AudioParameterFloatAttributes()
            .withStringFromValueFunction([](float value, int) { return juce::String(value, 1) + "%"; })));
    
    // Output (-24 to +24 dB)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("output", 1),
        "Output",
        juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f),
        0.0f,
        juce::AudioParameterFloatAttributes()
            .withStringFromValueFunction([](float value, int) { return juce::String(value, 1) + " dB"; })));
    
    // Tone (-100 to +100)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("tone", 1),
        "Tone",
        juce::NormalisableRange<float>(-100.0f, 100.0f, 0.1f),
        0.0f,
        juce::AudioParameterFloatAttributes()
            .withStringFromValueFunction([](float value, int) { 
                if (value < 0) return juce::String(value, 1) + " (Dark)";
                if (value > 0) return juce::String(value, 1) + " (Bright)";
                return juce::String("Neutral");
            })));
    
    // Saturation Type
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID("type", 1),
        "Type",
        juce::StringArray({ "Soft", "Warm", "Tube", "Tape", "Hard", "Fuzz", "Destroy" }),
        2)); // Default to Tube
    
    // Oversampling toggle
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("oversample", 1),
        "HQ (4x)",
        true));
    
    // Input Gain
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("input", 1),
        "Input",
        juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f),
        0.0f,
        juce::AudioParameterFloatAttributes()
            .withStringFromValueFunction([](float value, int) { return juce::String(value, 1) + " dB"; })));
    
    // Dynamics (preserve transients)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("dynamics", 1),
        "Dynamics",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f),
        50.0f,
        juce::AudioParameterFloatAttributes()
            .withStringFromValueFunction([](float value, int) { return juce::String(value, 1) + "%"; })));
    
    return { params.begin(), params.end() };
}

void FissionXAudioProcessor::parameterChanged(const juce::String& parameterID, float newValue)
{
    if (parameterID == "drive")
        currentDrive = newValue;
    else if (parameterID == "mix")
        currentMix = newValue / 100.0f;
    else if (parameterID == "output")
        currentOutput = newValue;
    else if (parameterID == "tone")
        currentTone = newValue;
    else if (parameterID == "type")
        currentType = static_cast<int>(newValue);
    else if (parameterID == "oversample")
        oversamplingEnabled = newValue > 0.5f;
}

//==============================================================================
const juce::String FissionXAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool FissionXAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool FissionXAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool FissionXAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double FissionXAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int FissionXAudioProcessor::getNumPrograms()
{
    return 1;
}

int FissionXAudioProcessor::getCurrentProgram()
{
    return 0;
}

void FissionXAudioProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused(index);
}

const juce::String FissionXAudioProcessor::getProgramName (int index)
{
    juce::ignoreUnused(index);
    return {};
}

void FissionXAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

//==============================================================================
void FissionXAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    
    // Prepare oversampling
    oversampling.initProcessing(static_cast<size_t>(samplesPerBlock));
    
    // Prepare filters
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = 2;
    
    inputHighPass.prepare(spec);
    inputHighPass.setType(juce::dsp::StateVariableTPTFilterType::highpass);
    inputHighPass.setCutoffFrequency(20.0f);
    
    toneFilter.prepare(spec);
    toneFilter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
    
    // Initialize smoothed values
    driveSmoothed.reset(sampleRate, 0.02);
    mixSmoothed.reset(sampleRate, 0.02);
    outputSmoothed.reset(sampleRate, 0.02);
    toneSmoothed.reset(sampleRate, 0.05);
    
    // Set initial values
    driveSmoothed.setCurrentAndTargetValue(*apvts.getRawParameterValue("drive"));
    mixSmoothed.setCurrentAndTargetValue(*apvts.getRawParameterValue("mix") / 100.0f);
    outputSmoothed.setCurrentAndTargetValue(*apvts.getRawParameterValue("output"));
    toneSmoothed.setCurrentAndTargetValue(*apvts.getRawParameterValue("tone"));
}

void FissionXAudioProcessor::releaseResources()
{
    oversampling.reset();
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool FissionXAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

//==============================================================================
// SATURATION ALGORITHMS
//==============================================================================

float FissionXAudioProcessor::softClip(float sample, float drive)
{
    // Gentle soft clipping using tanh
    float gain = 1.0f + drive * 4.0f;
    return std::tanh(sample * gain) / std::tanh(gain);
}

float FissionXAudioProcessor::warmSaturation(float sample, float drive)
{
    // Asymmetric warm saturation with even harmonics
    float gain = 1.0f + drive * 3.0f;
    float x = sample * gain;
    
    // Add asymmetry for even harmonics (warmth)
    float asymmetry = 0.2f * drive;
    x = x + asymmetry * x * x;
    
    // Soft saturation curve
    if (x > 0)
        return 1.0f - std::exp(-x);
    else
        return -1.0f + std::exp(x);
}

float FissionXAudioProcessor::tubeSaturation(float sample, float drive)
{
    // Classic tube-style saturation with grid conduction modeling
    float gain = 1.0f + drive * 5.0f;
    float x = sample * gain;
    
    // Asymmetric transfer function (tube-like)
    float k = 2.0f * drive;
    
    if (x > 0)
    {
        // Soft knee positive
        return (3.0f * x) / (3.0f + x * x);
    }
    else
    {
        // Harder negative (grid conduction)
        float knee = 1.0f + k;
        return (x * knee) / (1.0f + std::abs(x) * knee);
    }
}

float FissionXAudioProcessor::tapeSaturation(float sample, float drive)
{
    // Tape saturation with hysteresis approximation
    float gain = 1.0f + drive * 4.0f;
    float x = sample * gain;
    
    // Tape compression curve
    float threshold = 0.5f - (drive * 0.3f);
    
    if (std::abs(x) < threshold)
    {
        return x;
    }
    else
    {
        float sign = (x > 0) ? 1.0f : -1.0f;
        float excess = std::abs(x) - threshold;
        float compressed = threshold + (excess / (1.0f + excess));
        return sign * compressed;
    }
}

float FissionXAudioProcessor::hardClip(float sample, float drive)
{
    // Hard clipping with adjustable threshold
    float gain = 1.0f + drive * 6.0f;
    float threshold = 1.0f - (drive * 0.5f);
    threshold = juce::jmax(threshold, 0.1f);
    
    float x = sample * gain;
    return juce::jlimit(-threshold, threshold, x) / threshold;
}

float FissionXAudioProcessor::fuzzSaturation(float sample, float drive)
{
    // Aggressive fuzz with square wave tendencies
    float gain = 1.0f + drive * 8.0f;
    float x = sample * gain;
    
    // Fuzz transfer function
    float sign = (x > 0) ? 1.0f : -1.0f;
    float absX = std::abs(x);
    
    // Square-ish wave shaping
    float fuzz = 1.0f - std::exp(-absX * (2.0f + drive * 3.0f));
    
    // Add some crackle/grit
    float grit = std::sin(x * 3.14159f * (1.0f + drive)) * 0.1f * drive;
    
    return sign * fuzz + grit;
}

float FissionXAudioProcessor::destroySaturation(float sample, float drive)
{
    // Extreme destruction with bit reduction and folding
    float gain = 1.0f + drive * 10.0f;
    float x = sample * gain;
    
    // Wave folding
    while (std::abs(x) > 1.0f)
    {
        if (x > 1.0f) x = 2.0f - x;
        else if (x < -1.0f) x = -2.0f - x;
    }
    
    // Bit crushing effect
    float bits = 16.0f - (drive * 12.0f);
    bits = juce::jmax(bits, 2.0f);
    float levels = std::pow(2.0f, bits);
    x = std::round(x * levels) / levels;
    
    return x;
}

float FissionXAudioProcessor::processSaturation(float sample, float drive, SaturationType type)
{
    float normalizedDrive = drive / 100.0f;
    
    switch (type)
    {
        case SaturationType::Soft:    return softClip(sample, normalizedDrive);
        case SaturationType::Warm:    return warmSaturation(sample, normalizedDrive);
        case SaturationType::Tube:    return tubeSaturation(sample, normalizedDrive);
        case SaturationType::Tape:    return tapeSaturation(sample, normalizedDrive);
        case SaturationType::Hard:    return hardClip(sample, normalizedDrive);
        case SaturationType::Fuzz:    return fuzzSaturation(sample, normalizedDrive);
        case SaturationType::Destroy: return destroySaturation(sample, normalizedDrive);
        default:                      return softClip(sample, normalizedDrive);
    }
}

//==============================================================================
void FissionXAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);
    juce::ScopedNoDenormals noDenormals;
    
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
    
    // Get parameters
    float drive = *apvts.getRawParameterValue("drive");
    float mix = *apvts.getRawParameterValue("mix") / 100.0f;
    float output = *apvts.getRawParameterValue("output");
    float tone = *apvts.getRawParameterValue("tone");
    float input = *apvts.getRawParameterValue("input");
    int type = static_cast<int>(*apvts.getRawParameterValue("type"));
    bool useOversampling = *apvts.getRawParameterValue("oversample") > 0.5f;
    
    // Set target values for smoothing
    driveSmoothed.setTargetValue(drive);
    mixSmoothed.setTargetValue(mix);
    outputSmoothed.setTargetValue(juce::Decibels::decibelsToGain(output));
    
    // Calculate tone filter frequency
    float toneFreq = 8000.0f;
    if (tone < 0)
        toneFreq = 1000.0f + (tone + 100.0f) * 70.0f; // 1000 - 8000 Hz
    else
        toneFreq = 8000.0f + tone * 120.0f; // 8000 - 20000 Hz
    toneFilter.setCutoffFrequency(toneFreq);
    
    SaturationType satType = static_cast<SaturationType>(type);
    
    // Input gain
    float inputGain = juce::Decibels::decibelsToGain(input);
    buffer.applyGain(inputGain);
    
    // Calculate input levels for metering
    inputLevelL = buffer.getRMSLevel(0, 0, buffer.getNumSamples());
    if (buffer.getNumChannels() > 1)
        inputLevelR = buffer.getRMSLevel(1, 0, buffer.getNumSamples());
    
    // Store dry signal for mix
    juce::AudioBuffer<float> dryBuffer;
    dryBuffer.makeCopyOf(buffer);
    
    // Process with or without oversampling
    if (useOversampling)
    {
        // Upsample
        juce::dsp::AudioBlock<float> block(buffer);
        auto oversampledBlock = oversampling.processSamplesUp(block);
        
        float* oversampledData[2] = { 
            oversampledBlock.getChannelPointer(0),
            oversampledBlock.getNumChannels() > 1 ? oversampledBlock.getChannelPointer(1) : nullptr
        };
        
        int numOversampledSamples = static_cast<int>(oversampledBlock.getNumSamples());
        
        float totalSaturation = 0.0f;
        
        for (int sample = 0; sample < numOversampledSamples; ++sample)
        {
            float currentDriveVal = driveSmoothed.getNextValue();
            
            for (int channel = 0; channel < static_cast<int>(oversampledBlock.getNumChannels()); ++channel)
            {
                if (oversampledData[channel] != nullptr)
                {
                    float dry = oversampledData[channel][sample];
                    float wet = processSaturation(dry, currentDriveVal, satType);
                    
                    // Track saturation amount
                    totalSaturation += std::abs(wet - dry);
                    
                    oversampledData[channel][sample] = wet;
                }
            }
        }
        
        saturationAmount = totalSaturation / (numOversampledSamples * 2);
        
        // Downsample
        oversampling.processSamplesDown(block);
    }
    else
    {
        float totalSaturation = 0.0f;
        
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            float currentDriveVal = driveSmoothed.getNextValue();
            
            for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            {
                float dry = buffer.getSample(channel, sample);
                float wet = processSaturation(dry, currentDriveVal, satType);
                
                totalSaturation += std::abs(wet - dry);
                
                buffer.setSample(channel, sample, wet);
            }
        }
        
        saturationAmount = totalSaturation / (buffer.getNumSamples() * buffer.getNumChannels());
    }
    
    // Apply tone filter
    juce::dsp::AudioBlock<float> filterBlock(buffer);
    juce::dsp::ProcessContextReplacing<float> filterContext(filterBlock);
    toneFilter.process(filterContext);
    
    // Apply mix (dry/wet)
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
    {
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            float wet = buffer.getSample(channel, sample);
            float dry = dryBuffer.getSample(channel, sample);
            float currentMixVal = mixSmoothed.getNextValue();
            float currentOutputVal = outputSmoothed.getNextValue();
            
            float mixed = dry * (1.0f - currentMixVal) + wet * currentMixVal;
            buffer.setSample(channel, sample, mixed * currentOutputVal);
        }
    }
    
    // Update waveform buffer for visualization
    int writePos = waveformWritePosition.load();
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        for (int channel = 0; channel < juce::jmin(2, buffer.getNumChannels()); ++channel)
        {
            waveformBuffer.setSample(channel, writePos, buffer.getSample(channel, sample));
            
            // Calculate saturation intensity at this sample
            float dry = dryBuffer.getSample(channel, sample);
            float wet = buffer.getSample(channel, sample);
            float satIntensity = std::abs(wet - dry * outputSmoothed.getCurrentValue());
            saturationBuffer.setSample(channel, writePos, satIntensity);
        }
        
        writePos = (writePos + 1) % waveformBufferSize;
    }
    waveformWritePosition.store(writePos);
    
    // Calculate output levels
    outputLevelL = buffer.getRMSLevel(0, 0, buffer.getNumSamples());
    if (buffer.getNumChannels() > 1)
        outputLevelR = buffer.getRMSLevel(1, 0, buffer.getNumSamples());
}

//==============================================================================
bool FissionXAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* FissionXAudioProcessor::createEditor()
{
    return new FissionXAudioProcessorEditor (*this);
}

//==============================================================================
void FissionXAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void FissionXAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(apvts.state.getType()))
    {
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new FissionXAudioProcessor();
}
