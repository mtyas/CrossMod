# 🎛️ CrossMod: Polyphonic Cross-Modulation Synthesizer
### Developed by **mtyas** | VST3 • CLAP • AU • Standalone (Windows / macOS / Linux)

[![Latest Release](https://img.shields.io/github/v/release/mtyas/CrossMod?color=brightgreen&label=Download%20Release%20v1.2.0)](https://github.com/mtyas/CrossMod/releases/latest)
[![Presets](https://img.shields.io/badge/Presets-11%20Curated%20Factory-purple.svg)](docs/MANUAL.md#factory-presets)
[![Format](https://img.shields.io/badge/Formats-VST3_%7C_CLAP_%7C_AU_%7C_Standalone-green.svg)](https://github.com/free-audio/clap)
[![Tests](https://img.shields.io/badge/Tests-18%2F18%20Passing-brightgreen.svg)]()
[![Support on Ko-fi](https://img.shields.io/badge/Ko--fi-Support%20My%20Work-ff5e5b?logo=ko-fi&logoColor=white)](https://ko-fi.com/mtyas)

---

> ### ⚡ Quick Action & Download Links
> - [📥 **Download Latest Binaries (Windows / macOS / Linux)**](https://github.com/mtyas/CrossMod/releases/latest)
> - [📖 **Read User Manual & Tutorial**](MANUAL.md)
> - [🎧 **Factory Presets Guide**](#-curated-factory-presets)
> - [🎛️ **Studio Ecosystem Routing**](#-pairs-well-with-studio-ecosystem-synergy)

---

## 🔊 Sonic Character & Overview

From the ethereal, celestial chimes of **"Galactic Bell Matrix"** and the soaring, muscular grit of **"Cybernetic Lead"**, to the rich acoustic body resonances of **"Coupled Harmonic String"** and the warm, opulent sweep of **"Lush Vintage Brass"**, **CrossMod** is an expressive polyphonic instrument built to inspire musicians, sound designers, and producers.

Rather than relying on static wavetables or pre-recorded samples, CrossMod treats its oscillators and voice stages as dynamic, coupled physical and mathematical systems. Two high-resolution analog-modeled oscillators and a dedicated sub-oscillator feed an extensive cross-modulation matrix—unlocking linear FM, phase modulation, true through-zero FM (TZFM), amplitude modulation, ring modulation, and groundbreaking **inter-voice coupling** where active played notes modulate one another in real time.

Paired with a self-oscillating 24dB ladder filter, reorderable studio effects, an authentic green phosphor **CRT Lissajous Vectorscope**, and an intuitive skeuomorphic hardware aesthetic, CrossMod delivers organic warmth, analog bite, and futuristic sound design instantly playable from your keyboard.

---

## 📸 Interface & Visual Tour

<p align="center">
  <img src="docs/images/crossmod_full.png" alt="CrossMod Full Synthesizer Interface" width="100%">
</p>

### 🔍 Detailed Interface Breakdown

| Dual PolyBLEP Oscillators & Cross-Mod Core | Resonant VCF & Master VCA |
| :---: | :---: |
| ![Oscillators & Cross-Mod](docs/images/crossmod_oscillators_crossmod.png) | ![Resonant VCF & VCA](docs/images/crossmod_filter_vca.png) |
| *Pristine anti-aliased Sine, Tri, Saw, Square oscillators, isolated Sub-Oscillator, and bidirectional LinFM / TZFM / PM / AM / RingMod.* | *Classic, ladder, notch, comb and vowel filters with exact 1V/Oct tracking, $C^2$ soft saturation, and master warmth leveling.* |

| Phosphor CRT Lissajous Phase Vectorscope | Voice Coupling, Dual LFOs & Triple Envelopes |
| :---: | :---: |
| ![CRT Vectorscope](docs/images/crossmod_vectorscope.png) | ![Voice, LFOs & Envelopes](docs/images/crossmod_voice_lfo_envelopes.png) |
| *Real-time stereo phase-orbit visualization with authentic cathode-ray phosphor glow and $2.8\times$ analog sensitivity boost.* | *7 voice coupling topologies, poly unison, an arpeggiator and 16-step modulator, dual tempo-synced audio-rate LFOs (up to 2 kHz), and dedicated Amp, Filter, and Mod ADSR envelopes. Drag an envelope's points to shape it; dots show where every playing voice is.* |

| 16-Slot Live Modulation Matrix | Studio Multi-FX Section (Reorderable) |
| :---: | :---: |
| ![Modulation Matrix](docs/images/crossmod_mod_matrix.png) | ![Studio Multi-FX](docs/images/crossmod_studio_fx.png) |
| *8 universal modulation routes with bipolar depth scaling and 0% idle CPU overhead via active-slot caching.* | *Stereo Chorus/Flanger/Phaser, Hermite tape delay with zero-discontinuity flutter, and 4-mode algorithmic reverb.* |

---

## 🌟 Innovation Spotlight: Breakthrough Features

> [!IMPORTANT]
> ### 🎛️ Marquee Breakthrough: Inter-Voice Cross-Modulation Matrix (X-Voice)
> Traditional polyphonic synthesizers operate as a set of isolated parallel voices: voice 1 has no idea what voice 2 is doing. **CrossMod introduces dynamic inter-voice polyphonic coupling**:
> - **Cyclic Ring**: Active voices ring-modulate each other in a continuous cyclic loop ($0 \to 1 \to 2 \dots \to 0$).
> - **Sympathetic All**: Simulates the acoustic soundboard of a grand piano or harp. The vibration of all active strings acoustically excites the body and modulates the resonant filter formants across every active voice.
> - **Root Driver**: The lowest bass note acts as a master carrier driver, heavily modulating upper melody notes while returning second-harmonic acoustic shimmer.
> - **Chaos Diffuse**: Non-linear chaotic differential phase mapping creating evolving organic distortion, analog drift, and unpredictable acoustic timbres.

> [!TIP]
> ### 📺 Real-Time Phosphor CRT Lissajous Vectorscope
> Rather than a generic digital spectrum graph, CrossMod embeds a modeled analog cathode-ray tube (CRT) display with authentic green phosphor decay trails. It traces the stereo phase relationship and cross-modulation phase orbit between oscillators in real time, giving instant visual feedback on timbral tension, stereo width, and modulation depth.

---

## 🎛️ Pairs Well With: Studio Ecosystem & Cross-Routing

CrossMod is part of the **MTYAS Audio Suite**—a collection of specialized tools designed to communicate and synergize in the studio:

```
               +--------------------------------------+
               |          MidiFlux (Sequencer)        |
               | - Algorithmic chord progressions     |
               | - Humanized micro-timing variations  |
               +-------------------+------------------+
                                   | MIDI Note & Velocity Stream
                                   v
               +--------------------------------------+
               |          CrossMod (Synthesizer)      |
               | - Polyphonic X-Voice coupling        |
               | - Glassy LinFM / TZFM & analog VCF   |
               +-------------------+------------------+
                                   | Stereo Audio Stream
                                   v
               +--------------------------------------+
               |          OmniSplit (Audio FX)        |
               | - Surgical Transient / Sustain Split |
               | - Independent multi-band processing  |
               +--------------------------------------+
```

### 1. 🎹 MidiFlux $\to$ CrossMod (Algorithmic Brain $\to$ Polyphonic Voice Coupling)
- **Why It Pairs**: CrossMod's inter-voice coupling topologies (such as *Root Driver* and *Cyclic Ring*) react dramatically to the order, timing, and velocity spread of incoming notes.
- **Workflow**: Route **MidiFlux** into CrossMod. Use MidiFlux's **Scale Progression Sequencer** and **Humanizer** block to feed non-static velocities and organic micro-timing variations. The microscopic timing offsets continuously modulate the cross-voice coupling matrix, creating an evolving, living performance that never loops identically.

### 2. ✂️ CrossMod $\to$ OmniSplit (Extreme Timbre Deconstruction)
- **Why It Pairs**: When dialing in intense Through-Zero FM (TZFM) or hard-clipped oscillator synchronization on CrossMod, the high-frequency harmonic sidebands can become razor-sharp while the low end remains anchored by the Sub-Oscillator.
- **Workflow**: Route CrossMod's audio output into **OmniSplit**. Use OmniSplit's **Transient Splitter** or **3-Band ZDF Filterbank** to separate the biting FM attack click from the sustained Sub-Oscillator foundation. Apply a tape saturation or lush shimmer reverb exclusively to the sustained harmonics while keeping the sub-bass clean and phase-coherent in the mix.

---

## 🎹 Curated Factory Presets

CrossMod includes 11 handcrafted factory presets highlighting its tonal breadth:

1. **`01 - Init Dual Sine`**: Pure starting template with dual sines and clean modulation paths.
2. **`02 - Deep Cross Bass`**: Sub-heavy foundation with LinFM bite and responsive 24dB ladder lowpass filter.
3. **`03 - Galactic Bell Matrix`**: Shimmering, crystalline FM bell texture utilizing through-zero FM and subtle ping-pong delay.
4. **`04 - Inter-Voice Shimmer (X-Voice)`**: Evolving polyphonic pad where played voices acoustically cross-modulate each other's pitch and timbre.
5. **`05 - Coupled Harmonic String (X-Voice)`**: Acoustic soundboard simulation with sympathetic string resonance across active notes.
6. **`06 - Cybernetic Lead`**: Aggressive, biting sync lead with audio-rate LFO filter sweeps and fast pitch glide.
7. **`07 - Lush Vintage Brass`**: Warm, expansive 80s analog brass with multi-voice detune and subtle chorusing.
8. **`08 - Alien Ring Mod Poly (X-Voice)`**: Inharmonic metallic textures modulated across active voice rings.
9. **`09 - BigBass`**: Heavy, focused modern club bass with isolated Sub-Oscillator low-end lock.
10. **`10 - Sick Robot`**: Sci-fi vocalic talkbox timbre utilizing audio-rate through-zero cross-modulation.
11. **`11 - Unstable keys`**: Nostalgic lo-fi keys with tape flutter delay and chaotic voice phase drift.

---

## 📦 Downloads & Installation

Pre-compiled production releases for Windows, macOS, and Linux are available from the [**Releases Page**](https://github.com/mtyas/CrossMod/releases/latest):

| OS / Platform | Download Package | Included Formats | Architecture |
| :--- | :--- | :--- | :--- |
| **Windows** | [📥 **CrossMod-v1.2.0-Windows.zip**](https://github.com/mtyas/CrossMod/releases/download/v1.2.0/CrossMod-v1.2.0-Windows.zip) | VST3, CLAP, Standalone (`CrossMod.exe`) | x86_64 |
| **macOS** | [📥 **CrossMod-v1.2.0-macOS-Universal.zip**](https://github.com/mtyas/CrossMod/releases/download/v1.2.0/CrossMod-v1.2.0-macOS-Universal.zip) | VST3, CLAP, AudioUnit (`.component`), Standalone (`CrossMod.app`) | Universal (Apple Silicon & Intel) |
| **Linux** | [📥 **CrossMod-v1.2.0-Linux-x64.zip**](https://github.com/mtyas/CrossMod/releases/download/v1.2.0/CrossMod-v1.2.0-Linux-x64.zip) | VST3, CLAP, Standalone | x86_64 |

### Standard Installation Directories:
- **Windows**:
  - VST3: `C:\Program Files\Common Files\VST3\CrossMod.vst3`
  - CLAP: `C:\Program Files\Common Files\CLAP\CrossMod.clap`
- **macOS**:
  - VST3: `/Library/Audio/Plug-Ins/VST3/CrossMod.vst3`
  - CLAP: `/Library/Audio/Plug-Ins/CLAP/CrossMod.clap`
  - AU: `/Library/Audio/Plug-Ins/Components/CrossMod.component`
- **Linux**:
  - VST3: `~/.vst3/CrossMod.vst3`
  - CLAP: `~/.clap/CrossMod.clap`

---

## ⚙️ Architecture & Engineering Specifications

CrossMod is built with modern, mission-critical audio development practices:

- **C++20 & JUCE 8**: Standardized on modern C++20 for optimal compiler vectorization and type safety.
- **Zero-Allocation Audio Thread**: 100% lock-free, allocation-free DSP loop ensures rock-solid audio performance and zero buffer underrun clicks at ultra-low buffer sizes (32 samples).
- **PolyBLEP Bandlimited Oscillators**: Analytical polynomial bandlimited step anti-aliasing suppresses digital nyquist reflection artifacts across high registers.
- **$C^2$ Soft Saturation**: Internal non-linear states utilize continuous rational hyperbolic tangent saturation (`fast_tanh`) to prevent digital harshness.
- **Dynamic Matrix Caching**: The 16-slot modulation matrix dynamically bypasses unused slots for zero idle CPU overhead.

### Building from Source

```bash
# Clone repository with dependencies
git clone --recursive https://github.com/mtyas/CrossMod.git
cd CrossMod

# Configure and build
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target CrossMod_All
```

---

## 📖 Documentation & Links

- [Full User Manual (`MANUAL.md`)](MANUAL.md) - Deep architectural guide, DSP equations, and parameter charts.
- [Promotional Material (`PROMO.md`)](PROMO.md) - High-level overview and specifications.

---

## ☕ Support & Community

If you enjoy CrossMod and find it valuable in your musical projects, please consider supporting ongoing development:

[![Support on Ko-fi](https://img.shields.io/badge/Ko--fi-Support%20My%20Work-ff5e5b?logo=ko-fi&logoColor=white)](https://ko-fi.com/mtyas)

---

## 📄 License

Copyright © 2026 **mtyas**. All rights reserved.  
Built with the [JUCE Framework](https://juce.com) and [CLAP Extensions](https://github.com/free-audio/clap).