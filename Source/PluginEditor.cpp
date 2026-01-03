/*
  ==============================================================================

    FissionX - Professional Saturation Plugin
    Solar Productions 2025
    
    Editor Implementation - ReflektaX Look and Feel with Neon Orange

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
FissionXAudioProcessorEditor::FissionXAudioProcessorEditor(FissionXAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setLookAndFeel(&lookAndFeel);
    
    // Header buttons
    hintsButton.setClickingTogglesState(true);
    hintsButton.setColour(juce::TextButton::buttonColourId, FissionXColors::orangeBright);
    hintsButton.setColour(juce::TextButton::buttonOnColourId, FissionXColors::orangeBright);
    hintsButton.setColour(juce::TextButton::textColourOnId, FissionXColors::textBright);
    hintsButton.setColour(juce::TextButton::textColourOffId, FissionXColors::orangeBright);
    addAndMakeVisible(hintsButton);
    
    hqButton.setClickingTogglesState(true);
    addAndMakeVisible(hqButton);
    
    // Waveform display
    waveformDisplay = std::make_unique<WaveformDisplay>(audioProcessor);
    addAndMakeVisible(waveformDisplay.get());
    
    // Setup knobs
    setupKnob(inputKnob, inputLabel, "INPUT");
    setupKnob(driveKnob, driveLabel, "DRIVE");
    setupKnob(toneKnob, toneLabel, "TONE");
    setupKnob(dynamicsKnob, dynamicsLabel, "DYNAMICS");
    setupKnob(mixKnob, mixLabel, "MIX");
    setupKnob(outputKnob, outputLabel, "OUTPUT");
    
    // Type selector
    typeSelector = std::make_unique<TypeSelectorBar>(audioProcessor);
    addAndMakeVisible(typeSelector.get());
    
    // Attachments
    inputAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getAPVTS(), "input", inputKnob);
    driveAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getAPVTS(), "drive", driveKnob);
    toneAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getAPVTS(), "tone", toneKnob);
    dynamicsAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getAPVTS(), "dynamics", dynamicsKnob);
    mixAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getAPVTS(), "mix", mixKnob);
    outputAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getAPVTS(), "output", outputKnob);
    hqAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        audioProcessor.getAPVTS(), "oversample", hqButton);
    
    setSize(720, 560);
}

FissionXAudioProcessorEditor::~FissionXAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

void FissionXAudioProcessorEditor::setupKnob(juce::Slider& knob, juce::Label& label, const juce::String& name)
{
    knob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    knob.setColour(juce::Slider::textBoxTextColourId, FissionXColors::orangeBright);
    knob.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    knob.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible(knob);
    
    label.setText(name, juce::dontSendNotification);
    label.setFont(FissionXLookAndFeel::getDisplayFont(11.0f));
    label.setColour(juce::Label::textColourId, FissionXColors::textDim);
    label.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(label);
}

//==============================================================================
void FissionXAudioProcessorEditor::paint(juce::Graphics& g)
{
    // Background gradient
    juce::ColourGradient bgGrad(
        FissionXColors::backgroundMid, 0, 0,
        FissionXColors::backgroundDark, 0, static_cast<float>(getHeight()), false);
    g.setGradientFill(bgGrad);
    g.fillAll();
    
    // Header gradient bar
    juce::Rectangle<float> headerBounds(0, 0, static_cast<float>(getWidth()), 50.0f);
    juce::ColourGradient headerGrad(
        FissionXColors::backgroundLight, 0, 0,
        FissionXColors::backgroundMid, 0, 50, false);
    g.setGradientFill(headerGrad);
    g.fillRect(headerBounds);
    
    // Header bottom line
    g.setColour(FissionXColors::steelMid);
    g.fillRect(0.0f, 49.0f, static_cast<float>(getWidth()), 1.0f);
    
    // Title - "FISSION" in orange, "X" in white
    juce::Font titleFont = FissionXLookAndFeel::getDisplayFont(28.0f, true);
    g.setFont(titleFont);
    
    juce::String fission = "FISSION";
    juce::String x = "X";
    
    juce::GlyphArrangement glyphsFission;
    glyphsFission.addLineOfText(titleFont, fission, 0.0f, 0.0f);
    float fissionWidth = glyphsFission.getBoundingBox(0, -1, true).getWidth();
    
    juce::GlyphArrangement glyphsX;
    glyphsX.addLineOfText(titleFont, x, 0.0f, 0.0f);
    float xWidth = glyphsX.getBoundingBox(0, -1, true).getWidth();
    
    float totalWidth = fissionWidth + xWidth;
    float startX = (getWidth() - totalWidth) / 2.0f;
    
    g.setColour(FissionXColors::orangeBright);
    g.drawText(fission, static_cast<int>(startX), 10, static_cast<int>(fissionWidth + 5), 35,
               juce::Justification::centredLeft);
    
    g.setColour(FissionXColors::textBright);
    g.drawText(x, static_cast<int>(startX + fissionWidth), 10, static_cast<int>(xWidth + 5), 35,
               juce::Justification::centredLeft);
    
    // Footer gradient bar
    float footerY = static_cast<float>(getHeight() - 40);
    juce::Rectangle<float> footerBounds(0, footerY, static_cast<float>(getWidth()), 40.0f);
    juce::ColourGradient footerGrad(
        FissionXColors::backgroundMid, 0, footerY,
        FissionXColors::backgroundLight, 0, footerY + 40, false);
    g.setGradientFill(footerGrad);
    g.fillRect(footerBounds);
    
    // Footer top line
    g.setColour(FissionXColors::steelMid);
    g.fillRect(0.0f, footerY, static_cast<float>(getWidth()), 1.0f);
    
    // "SOLAR PRODUCTIONS" centered in footer
    juce::Font footerFont = FissionXLookAndFeel::getDisplayFont(13.0f, true);
    g.setFont(footerFont);
    
    juce::String solar = "SOLAR";
    juce::String productions = " PRODUCTIONS";
    
    juce::GlyphArrangement glyphsSolar;
    glyphsSolar.addLineOfText(footerFont, solar, 0.0f, 0.0f);
    float solarWidth = glyphsSolar.getBoundingBox(0, -1, true).getWidth();
    
    juce::GlyphArrangement glyphsProd;
    glyphsProd.addLineOfText(footerFont, productions, 0.0f, 0.0f);
    float prodWidth = glyphsProd.getBoundingBox(0, -1, true).getWidth();
    
    float footerTotalWidth = solarWidth + prodWidth;
    float footerStartX = (getWidth() - footerTotalWidth) / 2.0f;
    float footerTextY = footerY + 12;
    
    g.setColour(FissionXColors::orangeBright);
    g.drawText(solar, static_cast<int>(footerStartX), static_cast<int>(footerTextY),
               static_cast<int>(solarWidth + 5), 20, juce::Justification::centredLeft);
    
    g.setColour(FissionXColors::textBright);
    g.drawText(productions, static_cast<int>(footerStartX + solarWidth), static_cast<int>(footerTextY),
               static_cast<int>(prodWidth + 5), 20, juce::Justification::centredLeft);
    
    // Subtle panel behind knobs
    juce::Rectangle<float> knobPanel(15, 310, static_cast<float>(getWidth() - 30), 200);
    g.setColour(FissionXColors::panelDark.withAlpha(0.5f));
    g.fillRoundedRectangle(knobPanel, 6.0f);
    g.setColour(FissionXColors::steelDark);
    g.drawRoundedRectangle(knobPanel, 6.0f, 1.0f);
}

void FissionXAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    
    // Header (50px)
    auto header = bounds.removeFromTop(50);
    hintsButton.setBounds(header.removeFromLeft(80).reduced(12, 10));
    hqButton.setBounds(header.removeFromRight(70).reduced(12, 10));
    
    // Footer (40px)
    bounds.removeFromBottom(40);
    
    // Padding
    bounds.reduce(15, 10);
    
    // Waveform display (top area)
    auto waveArea = bounds.removeFromTop(150);
    waveformDisplay->setBounds(waveArea);
    
    bounds.removeFromTop(15);
    
    // Type selector
    auto typeArea = bounds.removeFromTop(32);
    typeSelector->setBounds(typeArea);
    
    bounds.removeFromTop(20);
    
    // Knobs Row 1 - INPUT, DRIVE, TONE, DYNAMICS
    auto row1 = bounds.removeFromTop(130);
    int knobWidth = row1.getWidth() / 4;
    
    auto placeKnob = [](juce::Slider& knob, juce::Label& label, juce::Rectangle<int> area) {
        area.reduce(5, 0);
        label.setBounds(area.removeFromTop(18));
        knob.setBounds(area);
    };
    
    placeKnob(inputKnob, inputLabel, row1.removeFromLeft(knobWidth));
    placeKnob(driveKnob, driveLabel, row1.removeFromLeft(knobWidth));
    placeKnob(toneKnob, toneLabel, row1.removeFromLeft(knobWidth));
    placeKnob(dynamicsKnob, dynamicsLabel, row1);
    
    bounds.removeFromTop(10);
    
    // Knobs Row 2 - MIX, OUTPUT (centered)
    auto row2 = bounds.removeFromTop(130);
    int row2Width = row2.getWidth() / 4;
    row2.removeFromLeft(row2Width);  // Offset to center
    
    placeKnob(mixKnob, mixLabel, row2.removeFromLeft(row2Width));
    placeKnob(outputKnob, outputLabel, row2.removeFromLeft(row2Width));
}
