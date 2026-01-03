/*
  ==============================================================================

    FissionX - Professional Saturation Plugin
    Solar Productions 2025
    
    Editor Header - ReflektaX Look and Feel with Neon Orange

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
// FissionX Color Palette - Dark Metal Blue with Neon Orange Accents
// (ReflektaX style adapted for orange)
//==============================================================================
namespace FissionXColors
{
    // Background colors - Dark metal blue (same as ReflektaX)
    const juce::Colour backgroundDark      (0xFF0a0d12);
    const juce::Colour backgroundMid       (0xFF141a24);
    const juce::Colour backgroundLight     (0xFF1e2633);
    const juce::Colour panelDark           (0xFF0d1118);
    const juce::Colour panelMid            (0xFF161d28);
    
    // Steel / Metal (same as ReflektaX)
    const juce::Colour steelDark           (0xFF1a1f28);
    const juce::Colour steelMid            (0xFF2a3344);
    const juce::Colour steelLight          (0xFF3d4a5c);
    const juce::Colour steelHighlight      (0xFF4a5a70);
    
    // Accent colors - Neon Orange gradient (replacing emerald)
    const juce::Colour orangeDark          (0xFF994400);
    const juce::Colour orangeMid           (0xFFcc5500);
    const juce::Colour orangeBright        (0xFFFF6B00);
    const juce::Colour orangeLight         (0xFFFF8C00);
    const juce::Colour orangeWhite         (0xFFFFAA44);
    const juce::Colour orangeGlow          (0xFFFFBB66);
    
    // Text colors (same as ReflektaX)
    const juce::Colour textBright          (0xFFe8eef4);
    const juce::Colour textDim             (0xFF8899aa);
    const juce::Colour textMuted           (0xFF556677);
    
    // UI elements
    const juce::Colour knobBackground      (0xFF1a2030);
    const juce::Colour knobRing            (0xFF252d3d);
    const juce::Colour screwDark           (0xFF0f1318);
    const juce::Colour screwLight          (0xFF3a4555);
    
    // Get accent color based on value (dark to bright orange)
    inline juce::Colour getAccentForValue(float value)
    {
        if (value < 0.33f)
            return orangeDark.interpolatedWith(orangeMid, value * 3.0f);
        else if (value < 0.66f)
            return orangeMid.interpolatedWith(orangeBright, (value - 0.33f) * 3.0f);
        else
            return orangeBright.interpolatedWith(orangeLight, (value - 0.66f) * 3.0f);
    }
    
    // Get glow color for value
    inline juce::Colour getGlowForValue(float value)
    {
        return orangeBright.interpolatedWith(orangeGlow, value);
    }
}

//==============================================================================
// ReflektaX-Style Look and Feel (Neon Orange)
//==============================================================================
class FissionXLookAndFeel : public juce::LookAndFeel_V4
{
public:
    FissionXLookAndFeel()
    {
        setColour(juce::Slider::rotarySliderFillColourId, FissionXColors::orangeBright);
        setColour(juce::Slider::rotarySliderOutlineColourId, FissionXColors::knobRing);
        setColour(juce::Slider::textBoxTextColourId, FissionXColors::orangeBright);
        setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        setColour(juce::Label::textColourId, FissionXColors::textBright);
        
        setColour(juce::ComboBox::backgroundColourId, FissionXColors::knobBackground);
        setColour(juce::ComboBox::textColourId, FissionXColors::textBright);
        setColour(juce::ComboBox::outlineColourId, FissionXColors::steelMid);
        setColour(juce::ComboBox::arrowColourId, FissionXColors::orangeBright);
        
        setColour(juce::PopupMenu::backgroundColourId, FissionXColors::panelDark);
        setColour(juce::PopupMenu::textColourId, FissionXColors::textBright);
        setColour(juce::PopupMenu::highlightedBackgroundColourId, FissionXColors::orangeBright.withAlpha(0.3f));
        setColour(juce::PopupMenu::highlightedTextColourId, FissionXColors::textBright);
    }
    
    // Get Consolas font with kerning (matching ReflektaX)
    static juce::Font getDisplayFont(float height, bool bold = false)
    {
        juce::Font font(juce::FontOptions("Consolas", height, 
                        bold ? juce::Font::bold : juce::Font::plain));
        font.setExtraKerningFactor(0.15f);
        return font;
    }
    
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider& /*slider*/) override
    {
        auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat();
        auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f * 0.85f;
        auto centerX = bounds.getCentreX();
        auto centerY = bounds.getCentreY();
        auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
        
        auto accentColor = FissionXColors::getAccentForValue(sliderPosProportional);
        auto glowColor = FissionXColors::getGlowForValue(sliderPosProportional);
        
        // Outer shadow
        g.setColour(juce::Colours::black.withAlpha(0.5f));
        g.fillEllipse(centerX - radius + 2, centerY - radius + 2, radius * 2, radius * 2);
        
        // Outer ring / bezel gradient
        auto outerRadius = radius * 0.95f;
        juce::ColourGradient outerGrad(
            FissionXColors::steelLight, centerX, centerY - outerRadius,
            FissionXColors::steelDark, centerX, centerY + outerRadius, false);
        g.setGradientFill(outerGrad);
        g.fillEllipse(centerX - outerRadius, centerY - outerRadius, outerRadius * 2, outerRadius * 2);
        
        // Value arc background
        auto arcRadius = radius * 0.88f;
        juce::Path arcBg;
        arcBg.addCentredArc(centerX, centerY, arcRadius, arcRadius, 0,
                            rotaryStartAngle, rotaryEndAngle, true);
        g.setColour(FissionXColors::knobRing);
        g.strokePath(arcBg, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved,
                                                  juce::PathStrokeType::rounded));
        
        // Value arc - gradient based on value
        if (sliderPosProportional > 0.01f)
        {
            juce::Path arcFg;
            arcFg.addCentredArc(centerX, centerY, arcRadius, arcRadius, 0,
                                rotaryStartAngle, angle, true);
            
            // Gradient along the arc
            juce::ColourGradient arcGradient(
                FissionXColors::orangeDark, centerX - arcRadius, centerY,
                accentColor, centerX + arcRadius, centerY, false);
            g.setGradientFill(arcGradient);
            g.strokePath(arcFg, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved,
                                                      juce::PathStrokeType::rounded));
            
            // Glow effect on arc
            g.setColour(glowColor.withAlpha(0.3f * sliderPosProportional));
            g.strokePath(arcFg, juce::PathStrokeType(8.0f, juce::PathStrokeType::curved,
                                                      juce::PathStrokeType::rounded));
        }
        
        // Knob body - brushed metal
        auto knobRadius = radius * 0.70f;
        
        // Drop shadow for knob
        g.setColour(juce::Colours::black.withAlpha(0.4f));
        g.fillEllipse(centerX - knobRadius + 1, centerY - knobRadius + 1,
                      knobRadius * 2, knobRadius * 2);
        
        // Knob gradient - dark metal blue
        juce::ColourGradient knobGrad(
            juce::Colour(0xFF3a4455), centerX, centerY - knobRadius,
            juce::Colour(0xFF1a2230), centerX, centerY + knobRadius, false);
        g.setGradientFill(knobGrad);
        g.fillEllipse(centerX - knobRadius, centerY - knobRadius, knobRadius * 2, knobRadius * 2);
        
        // Knob bevel highlight
        g.setColour(juce::Colour(0xFF4a5566).withAlpha(0.5f));
        g.drawEllipse(centerX - knobRadius + 1, centerY - knobRadius + 1,
                      (knobRadius - 1) * 2, (knobRadius - 1) * 2, 1.0f);
        
        // Brushed metal texture (subtle lines)
        g.setColour(juce::Colours::white.withAlpha(0.03f));
        for (float i = -knobRadius + 2; i < knobRadius - 2; i += 2.0f)
        {
            float halfWidth = std::sqrt(knobRadius * knobRadius - i * i) * 0.9f;
            g.drawHorizontalLine(static_cast<int>(centerY + i),
                                centerX - halfWidth, centerX + halfWidth);
        }
        
        // Inner cap shadow
        auto capRadius = knobRadius * 0.35f;
        g.setColour(juce::Colours::black.withAlpha(0.4f));
        g.fillEllipse(centerX - capRadius + 1, centerY - capRadius + 1, capRadius * 2, capRadius * 2);
        
        // Inner cap gradient
        juce::ColourGradient capGrad(
            juce::Colour(0xFF2a3340), centerX, centerY - capRadius,
            juce::Colour(0xFF0a0f15), centerX, centerY + capRadius, false);
        g.setGradientFill(capGrad);
        g.fillEllipse(centerX - capRadius, centerY - capRadius, capRadius * 2, capRadius * 2);
        
        // Pointer line
        juce::Path pointer;
        auto pointerLength = knobRadius * 0.85f;
        auto pointerThickness = 3.0f;
        
        pointer.addRoundedRectangle(-pointerThickness / 2, -pointerLength,
                                     pointerThickness, pointerLength - capRadius * 0.8f, 1.5f);
        pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(centerX, centerY));
        
        // Pointer shadow
        g.setColour(juce::Colours::black.withAlpha(0.5f));
        g.fillPath(pointer, juce::AffineTransform::translation(1, 1));
        
        // Pointer fill - gradient from accent color
        juce::ColourGradient pointerGrad(
            accentColor, centerX, centerY - pointerLength,
            FissionXColors::orangeDark, centerX, centerY, false);
        g.setGradientFill(pointerGrad);
        g.fillPath(pointer);
        
        // Pointer glow
        g.setColour(glowColor.withAlpha(0.4f));
        g.strokePath(pointer, juce::PathStrokeType(1.0f));
    }
    
    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                          bool /*shouldDrawButtonAsHighlighted*/, bool /*shouldDrawButtonAsDown*/) override
    {
        auto bounds = button.getLocalBounds().toFloat().reduced(1);
        
        if (button.getToggleState())
        {
            // Active - filled with accent
            g.setColour(FissionXColors::orangeBright);
            g.fillRoundedRectangle(bounds, 4.0f);
            g.setColour(FissionXColors::textBright);
        }
        else
        {
            // Inactive - outline only
            g.setColour(FissionXColors::backgroundLight);
            g.fillRoundedRectangle(bounds, 4.0f);
            g.setColour(FissionXColors::steelMid);
            g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
            g.setColour(FissionXColors::textDim);
        }
        
        g.setFont(getDisplayFont(11.0f, true));
        g.drawText(button.getButtonText(), bounds, juce::Justification::centred);
    }
    
    void drawComboBox(juce::Graphics& g, int width, int height, bool /*isButtonDown*/,
                      int buttonX, int buttonY, int buttonW, int buttonH, juce::ComboBox& /*box*/) override
    {
        auto bounds = juce::Rectangle<int>(0, 0, width, height).toFloat().reduced(1);
        
        g.setColour(FissionXColors::backgroundLight);
        g.fillRoundedRectangle(bounds, 4.0f);
        
        g.setColour(FissionXColors::steelMid);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
        
        // Arrow
        auto arrowZone = juce::Rectangle<int>(buttonX, buttonY, buttonW, buttonH).toFloat().reduced(10);
        juce::Path arrow;
        arrow.addTriangle(arrowZone.getX(), arrowZone.getCentreY() - 2,
                         arrowZone.getRight(), arrowZone.getCentreY() - 2,
                         arrowZone.getCentreX(), arrowZone.getCentreY() + 3);
        g.setColour(FissionXColors::orangeBright);
        g.fillPath(arrow);
    }
};

//==============================================================================
// Waveform Display (ReflektaX style)
//==============================================================================
class WaveformDisplay : public juce::Component, public juce::Timer
{
public:
    WaveformDisplay(FissionXAudioProcessor& p) : processor(p)
    {
        startTimerHz(60);
    }
    
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(1);
        
        // Background panel
        g.setColour(FissionXColors::panelDark);
        g.fillRoundedRectangle(bounds, 4.0f);
        
        // Inner border
        g.setColour(FissionXColors::steelDark);
        g.drawRoundedRectangle(bounds.reduced(1), 3.0f, 1.0f);
        
        // Draw frequency labels at bottom
        g.setColour(FissionXColors::textMuted);
        g.setFont(FissionXLookAndFeel::getDisplayFont(9.0f));
        
        const char* labels[] = { "20", "50", "100", "200", "500", "1k", "2k", "5k", "10k", "20k" };
        float positions[] = { 0.0f, 0.08f, 0.16f, 0.26f, 0.40f, 0.52f, 0.64f, 0.78f, 0.88f, 1.0f };
        
        float labelY = bounds.getBottom() - 14;
        float contentWidth = bounds.getWidth() - 20;
        
        for (int i = 0; i < 10; ++i)
        {
            float xPos = bounds.getX() + 10 + contentWidth * positions[i];
            g.drawText(labels[i], static_cast<int>(xPos - 12), static_cast<int>(labelY), 
                      24, 12, juce::Justification::centred);
            
            // Grid line
            g.setColour(FissionXColors::steelDark.withAlpha(0.4f));
            g.drawVerticalLine(static_cast<int>(xPos), bounds.getY() + 5, labelY - 2);
            g.setColour(FissionXColors::textMuted);
        }
        
        // Center line
        float centerY = bounds.getCentreY() - 8;
        g.setColour(FissionXColors::steelDark.withAlpha(0.6f));
        g.drawHorizontalLine(static_cast<int>(centerY), bounds.getX() + 10, bounds.getRight() - 10);
        
        // Draw waveform
        if (processor.waveformBuffer.getNumSamples() > 0)
        {
            auto& waveBuffer = processor.waveformBuffer;
            int numSamples = waveBuffer.getNumSamples();
            int readPos = processor.waveformWritePosition.load();
            
            float waveHeight = bounds.getHeight() - 30;
            float waveY = bounds.getY() + 5;
            float waveWidth = bounds.getWidth() - 20;
            float waveX = bounds.getX() + 10;
            
            juce::Path waveformPath;
            bool started = false;
            
            for (int i = 0; i < static_cast<int>(waveWidth); ++i)
            {
                int idx = (readPos + (i * numSamples / static_cast<int>(waveWidth))) % numSamples;
                
                float sample = 0.0f;
                for (int ch = 0; ch < waveBuffer.getNumChannels(); ++ch)
                    sample += waveBuffer.getSample(ch, idx);
                sample /= static_cast<float>(waveBuffer.getNumChannels());
                
                float xPos = waveX + static_cast<float>(i);
                float yPos = centerY - (sample * waveHeight * 0.4f);
                yPos = juce::jlimit(waveY, waveY + waveHeight, yPos);
                
                if (!started)
                {
                    waveformPath.startNewSubPath(xPos, yPos);
                    started = true;
                }
                else
                {
                    waveformPath.lineTo(xPos, yPos);
                }
            }
            
            // Glow based on saturation
            float glow = juce::jmin(processor.saturationAmount.load() * 5.0f, 1.0f);
            
            if (glow > 0.05f)
            {
                g.setColour(FissionXColors::orangeBright.withAlpha(glow * 0.3f));
                g.strokePath(waveformPath, juce::PathStrokeType(6.0f, juce::PathStrokeType::curved,
                                                                 juce::PathStrokeType::rounded));
            }
            
            // Main waveform - gradient based on intensity
            auto waveColor = FissionXColors::getAccentForValue(0.5f + glow * 0.5f);
            g.setColour(waveColor);
            g.strokePath(waveformPath, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved,
                                                            juce::PathStrokeType::rounded));
            
            // Bright core when saturating
            if (glow > 0.3f)
            {
                g.setColour(FissionXColors::orangeLight);
                g.strokePath(waveformPath, juce::PathStrokeType(1.0f, juce::PathStrokeType::curved,
                                                                juce::PathStrokeType::rounded));
            }
        }
        
        // Label
        g.setColour(FissionXColors::textDim);
        g.setFont(FissionXLookAndFeel::getDisplayFont(10.0f));
        g.drawText("SATURATION", bounds.reduced(8).removeFromTop(14), juce::Justification::centredLeft);
    }
    
    void timerCallback() override { repaint(); }
    
private:
    FissionXAudioProcessor& processor;
};

//==============================================================================
// Type Selector Buttons (like PING PONG / FREEZE in ReflektaX)
//==============================================================================
class TypeSelectorBar : public juce::Component
{
public:
    TypeSelectorBar(FissionXAudioProcessor& p) : processor(p)
    {
        for (int i = 0; i < 7; ++i)
        {
            auto* btn = new juce::TextButton(typeNames[i]);
            btn->setClickingTogglesState(true);
            btn->setRadioGroupId(1001);
            btn->onClick = [this, i]() {
                if (auto* param = processor.getAPVTS().getParameter("type"))
                    param->setValueNotifyingHost(param->convertTo0to1(static_cast<float>(i)));
            };
            addAndMakeVisible(btn);
            buttons.add(btn);
        }
        
        int current = static_cast<int>(*processor.getAPVTS().getRawParameterValue("type"));
        if (current >= 0 && current < buttons.size())
            buttons[current]->setToggleState(true, juce::dontSendNotification);
    }
    
    void resized() override
    {
        auto bounds = getLocalBounds();
        int btnWidth = (bounds.getWidth() - 30) / 7;
        int x = 15;
        
        for (auto* btn : buttons)
        {
            btn->setBounds(x, 0, btnWidth - 4, bounds.getHeight());
            x += btnWidth;
        }
    }
    
    void paint(juce::Graphics& g) override
    {
        for (auto* btn : buttons)
        {
            auto b = btn->getBounds().toFloat();
            
            if (btn->getToggleState())
            {
                // Glow behind
                g.setColour(FissionXColors::orangeBright.withAlpha(0.2f));
                g.fillRoundedRectangle(b.expanded(2), 5.0f);
                
                g.setColour(FissionXColors::orangeBright);
                g.fillRoundedRectangle(b, 4.0f);
                g.setColour(FissionXColors::textBright);
            }
            else
            {
                g.setColour(FissionXColors::backgroundLight);
                g.fillRoundedRectangle(b, 4.0f);
                g.setColour(FissionXColors::steelMid);
                g.drawRoundedRectangle(b, 4.0f, 1.0f);
                g.setColour(FissionXColors::textDim);
            }
            
            g.setFont(FissionXLookAndFeel::getDisplayFont(10.0f, true));
            g.drawText(btn->getButtonText(), b, juce::Justification::centred);
        }
    }
    
private:
    FissionXAudioProcessor& processor;
    juce::OwnedArray<juce::TextButton> buttons;
    juce::StringArray typeNames { "SOFT", "WARM", "TUBE", "TAPE", "HARD", "FUZZ", "DESTROY" };
};

//==============================================================================
// Main Editor
//==============================================================================
class FissionXAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    FissionXAudioProcessorEditor(FissionXAudioProcessor&);
    ~FissionXAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    FissionXAudioProcessor& audioProcessor;
    FissionXLookAndFeel lookAndFeel;
    
    // Header buttons
    juce::TextButton hintsButton { "HINTS" };
    juce::TextButton hqButton { "HQ" };
    
    // Waveform
    std::unique_ptr<WaveformDisplay> waveformDisplay;
    
    // Knobs Row 1
    juce::Slider inputKnob, driveKnob, toneKnob, dynamicsKnob;
    juce::Label inputLabel, driveLabel, toneLabel, dynamicsLabel;
    
    // Knobs Row 2  
    juce::Slider mixKnob, outputKnob;
    juce::Label mixLabel, outputLabel;
    
    // Type selector
    std::unique_ptr<TypeSelectorBar> typeSelector;
    
    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inputAtt, driveAtt, toneAtt, dynamicsAtt, mixAtt, outputAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> hqAtt;
    
    void setupKnob(juce::Slider& knob, juce::Label& label, const juce::String& name);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FissionXAudioProcessorEditor)
};
