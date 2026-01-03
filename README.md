# FissionX - Professional Multi-Mode Saturation Plugin

![Solar Productions](https://img.shields.io/badge/Solar%20Productions-Audio%20Plugins-FF6B00)
![Version](https://img.shields.io/badge/Version-1.0.0-brightgreen)
![JUCE](https://img.shields.io/badge/JUCE-7.0+-blue)

## Overview

**FissionX** is a professional multi-mode saturation plugin from Solar Productions, featuring 7 distinct saturation algorithms inspired by FabFilter Saturn 2. The plugin features a stunning dark UI with neon orange accents and real-time visual feedback showing where saturation is being applied.

## Features

### 🔥 7 Saturation Modes

| Mode | Description |
|------|-------------|
| **SOFT** | Gentle tanh-based soft clipping for subtle warmth |
| **WARM** | Asymmetric saturation adding even harmonics for analog warmth |
| **TUBE** | Classic tube amplifier emulation with grid conduction modeling |
| **TAPE** | Tape saturation with compression and hysteresis characteristics |
| **HARD** | Aggressive hard clipping with adjustable threshold |
| **FUZZ** | Guitar fuzz-style saturation with grit and square wave tendencies |
| **DESTROY** | Extreme waveshaping with wave folding and bit reduction |

### 🎛️ Controls

- **INPUT** - Input gain (-24dB to +24dB)
- **DRIVE** - Saturation intensity (0-100%)
- **TONE** - Post-saturation EQ (-100 dark to +100 bright)
- **DYNAMICS** - Transient preservation
- **MIX** - Dry/wet blend (0-100%)
- **OUTPUT** - Output gain (-24dB to +24dB)
- **HQ 4x** - Enable 4x oversampling for cleaner saturation

### 📊 Visual Feedback

- **Waveform Display** - Real-time audio visualization
- **Saturation Glow** - The waveform glows brighter orange to indicate where saturation is occurring
- **Saturation Intensity Bar** - Visual meter showing overall saturation amount
- **Input/Output Meters** - Level metering with color-coded indicators

### 🎨 Solar Productions Design

- Dark theme with neon orange accents (#FF6B00)
- Custom rotary knobs with glow effects
- Matching visual style to ReflektaX and other Solar Productions plugins

## Technical Specifications

- **Formats**: VST3, AU, Standalone
- **Platforms**: Windows, macOS, Linux
- **Sample Rates**: Up to 192kHz
- **Oversampling**: 4x with polyphase IIR filtering
- **Latency**: Zero latency (without oversampling)
- **CPU Optimized**: SIMD-ready DSP processing

## Building the Plugin

### Prerequisites

- JUCE Framework 7.0 or later
- C++17 compatible compiler
- CMake 3.22+ (for CMake build) or Projucer

### Method 1: Using Projucer

1. Open `FissionX.jucer` in Projucer
2. Set your JUCE modules path in Projucer
3. Select your target platform (VS2022, Xcode, or Linux Makefile)
4. Click "Save and Open in IDE"
5. Build the project in your IDE

### Method 2: Using CMake

```bash
# Clone JUCE into the project directory
git clone https://github.com/juce-framework/JUCE.git

# Create build directory
mkdir build && cd build

# Configure
cmake ..

# Build
cmake --build . --config Release
```

### Output Locations

- **Windows**: `C:\Program Files\Common Files\VST3\FissionX.vst3`
- **macOS**: `~/Library/Audio/Plug-Ins/VST3/FissionX.vst3`
- **Linux**: `~/.vst3/FissionX.vst3`

## Project Structure

```
FissionX/
├── Source/
│   ├── PluginProcessor.h      # DSP engine header
│   ├── PluginProcessor.cpp    # Saturation algorithms & audio processing
│   ├── PluginEditor.h         # UI components & custom look-and-feel
│   └── PluginEditor.cpp       # UI layout & rendering
├── CMakeLists.txt             # CMake build configuration
├── FissionX.jucer              # Projucer project file
└── README.md                  # This file
```

## DSP Architecture

### Saturation Algorithms

Each saturation mode uses carefully designed transfer functions:

```cpp
// Example: Tube Saturation
if (x > 0)
    return (3.0f * x) / (3.0f + x * x);  // Soft knee positive
else
    return (x * knee) / (1.0f + std::abs(x) * knee);  // Grid conduction
```

### Signal Flow

```
Input → Input Gain → High-Pass → [Oversampling] → Saturation → 
[Downsampling] → Tone Filter → Mix → Output Gain → Output
```

### Parameter Smoothing

All parameters use ramped smoothing (20ms) to prevent zipper noise during automation.

## Color Palette

```cpp
neonOrange        = #FF6B00  // Main accent
neonOrangeBright  = #FF8C00  // Highlights
neonOrangeDim     = #994400  // Shadows
background        = #0D0D0D  // Deep black
panelDark         = #141414  // Panel background
textBright        = #FFFFFF  // Primary text
textDim           = #888888  // Secondary text
```

## License

Copyright © 2025 Solar Productions. All rights reserved.

## Support

For support, feature requests, or bug reports, please contact:
- Website: https://solarproductions.audio
- Email: contact@solarproductions.audio

---

**Solar Productions** - Professional Audio Plugins
