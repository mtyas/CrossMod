# 🎛️ CROSSMOD SYNTHESIZER — USER MANUAL
### Developed by **mtyas** | JUCE 8 Framework | VST3 • CLAP • Standalone (Windows 64-bit)

---

## 📖 TABLE OF CONTENTS
1. [Introduction & Philosophy](#1-introduction--philosophy)
2. [Installation & Supported Formats](#2-installation--supported-formats)
3. [Signal Flow & Block Diagram](#3-signal-flow--block-diagram)
4. [Oscillator Core, Waveforms & 3rd Sub Oscillator](#4-oscillator-core-waveforms--3rd-sub-oscillator)
5. [Cross-Modulation Engine (5 Modes)](#5-cross-modulation-engine-5-modes)
6. [Real-Time Lissajous Scope](#6-real-time-lissajous-scope)
7. [Resonant Filter Section (VCF) & Exact 1V/Oct Key Tracking](#7-resonant-filter-section-vcf--exact-1voct-key-tracking)
8. [VCA, Warmth Saturation & Stereo Imaging](#8-vca-warmth-saturation--stereo-imaging)
9. [Voice Modes (7 Topologies) & Dual Independent Glide](#9-voice-modes-7-topologies--dual-independent-glide)
10. [Audio-Rate LFOs & ADSR Envelopes](#10-audio-rate-lfos--adsr-envelopes)
11. [16-Slot Modulation Matrix & Tuned LFO Tracking](#11-16-slot-modulation-matrix--tuned-lfo-tracking)
12. [Studio Multi-Effects Chain (Order Reconfigurable)](#12-studio-multi-effects-chain-order-reconfigurable)
13. [Presets](#13-presets)
14. [MIDI Learn & Hardware Controller Integration](#14-midi-learn--hardware-controller-integration)
15. [Sound Design Recipes & Pro Tips](#15-sound-design-recipes--pro-tips)
16. [Complete Parameter & MIDI Specification](#16-complete-parameter--midi-specification)

---

## 1. Introduction & Philosophy

<p align="center">
  <img src="docs/images/crossmod_full.png" alt="CrossMod Full Synthesizer Interface" width="100%">
</p>

**CrossMod** is an analog-inspired, cross-modulation synthesizer designed by **mtyas**. Rather than relying on static wave-tables or sample playback, CrossMod treats its oscillators and voice stages as dynamic, coupled physical and mathematical systems. 

From the crystalline shimmer of **"Galactic Bell Matrix"** and the muscular, ripping bite of **"Cybernetic Lead"** to the organic resonance of **"Coupled Harmonic String"** and the opulent spread of **"Lush Vintage Brass"**, CrossMod spans an immense sonic continuum. With **2x sub-sample oversampling**, **PolyBLEP anti-aliasing**, **zero-latency topology-preserving state-variable filtering**, and **5 distinct cross-modulation algorithms**, CrossMod offers deep expressive agility for producers, composers, and sound designers.

### The window at a glance
The sound runs through the window from top to bottom: oscillators, filter and output; voices, LFOs and envelopes; the modulation; the effects in the order in which they work. Drag the bottom right corner to make the window larger or smaller. CrossMod remembers the size with your project.

| To do this | Do that |
| :--- | :--- |
| Turn a knob | Drag it, or use the mouse wheel. Hold **Shift** for fine steps |
| Type a value | Click the value below the knob. `1.2k`, `300 ms` or `L20` all work |
| Reset it | Double-click it |
| Modulate it | Drag a source from the strip in the middle of the window onto it |
| Everything else | Right-click it: amount of each modulation, MIDI learn, reset |
| Find out what it does | Rest the mouse on it |

**The pictures can be dragged too**: the filter curve, the arrow below it, the LFOs, the points of the envelopes, the scope and the steps. Double-click them to reset.

**Amber is what you set, blue is what moves it.** The blue arc around a knob is how far its modulation can take it, the dot where it is now. Point at a source to see which knobs it moves. Controls that do nothing with the present settings are faint.

---

## 2. Installation & Supported Formats

CrossMod is distributed as a universal 64-bit binary across three standard formats:

| Format | Output Location | Default Plugin Directory |
| :--- | :--- | :--- |
| **CLAP** | `build\CrossMod_artefacts\Release\CLAP\CrossMod.clap` | `C:\Program Files\Common Files\CLAP\` |
| **VST3** | `build\CrossMod_artefacts\Release\VST3\CrossMod.vst3` | `C:\Program Files\Common Files\VST3\` |
| **Standalone** | `build\CrossMod_artefacts\Release\Standalone\CrossMod.exe` | Any folder (Portable `.exe` with virtual MIDI/Audio device selector) |

---

## 3. Signal Flow & Block Diagram

```mermaid
graph TD
    MIDI["MIDI Note & CC In"] --> VoiceMgr["Voice Manager (Mono / Unison / Poly / 4 X-Voice Coupling Algos)"]
    
    subgraph "Per Voice (Up to 16 Voices)"
        VoiceMgr --> Osc1["Oscillator 1 (Left Panned)"]
        VoiceMgr --> Osc2["Oscillator 2 (Right Panned)"]
        VoiceMgr --> SubOsc["3rd Sub Osc (-2 to +2 Oct, Center, Isolated)"]
        
        Osc1 <-->|"PolyBLEP Cross-Mod (FM/PM/TZFM/AM/Ring)"| Osc2
        VoiceMgr -. "Inter-Voice Coupling" .-> Osc1
        
        Osc1 --> StereoPanner["Stereo Separation & Width (0 - 100%)"]
        Osc2 --> StereoPanner
        SubOsc --> StereoPanner
        
        StereoPanner --> VCF["Dual 24dB/12dB TPT SVF Filter (KeyTracked 1V/Oct)"]
        VCF --> VCA["VCA & Analog Warmth Saturation"]
    end
    
    VCA --> MasterSum["Master Stereo Bus & Pan"]
    MasterSum --> Visualizer["Lissajous Scope (Pre-FX / Post-FX / X-Mod)"]
    MasterSum --> FXChain["Studio Multi-FX (Modulation -> Delay -> Reverb Reorderable)"]
    FXChain --> Out["Master Output & Peak VU Meters"]
```

---

## 4. Oscillator Core, Waveforms & 3rd Sub Oscillator

<p align="center">
  <img src="docs/images/crossmod_oscillators_crossmod.png" alt="Oscillator & Cross-Mod Core" width="80%">
</p>

### Oscillator 1 (Left Channel Default)
* **Waveform**: Select between **Sine**, **Triangle**, **Saw**, or **Square**. All shapes feature bandlimited **PolyBLEP anti-aliasing** to eliminate high-frequency aliasing clicks.
* **Coarse Tune**: Pitch offset in semitones ($-36\text{ st}$ to $+36\text{ st}$).
* **Fine Tune**: Fine pitch offset in cents ($-100\text{ ct}$ to $+100\text{ ct}$).
* **Level**: Discrete output level ($0.0 - 1.0$).

### Oscillator 2 (Right Channel Default)
* **Waveform**: Select between **Sine**, **Triangle**, **Saw**, or **Square**.
* **Coarse Tune**: Pitch offset in semitones ($-36\text{ st}$ to $+36\text{ st}$).
* **Fine Tune**: Fine pitch offset in cents ($-100\text{ ct}$ to $+100\text{ ct}$).
* **Level**: Discrete output level ($0.0 - 1.0$).

### 3rd Sub Oscillator (Center Channel — Isolated Direct Path)
* **Waveform**: Selectable between **Sine**, **Triangle**, **Saw**, and **Square**.
* **Octave Range**: two octaves or one below Oscillator 1, the **same octave**, or **one or two above** it.
* **Sub Level**: Dedicated sub volume control ($0.0 - 1.0$).
* **Direct Path Isolation**: The Sub Oscillator feeds directly into the VCF pre-filter mix at center pan. It does **not** enter the cross-modulation loop, guaranteeing clean, undistorted sub-bass foundations under wild cross-modulation patches.

---

## 5. Cross-Modulation Engine (5 Modes)

CrossMod provides bidirectional modulation where Osc 1 can modulate Osc 2 and Osc 2 can simultaneously modulate Osc 1.

| Mode | Name | Character & Sound Description |
| :---: | :--- | :--- |
| **1** | **FM (Frequency Modulation)** | Analog exponential frequency modulation. Generates rich sidebands, acoustic growls, and brassy harmonic shifts. |
| **2** | **PM (Phase Modulation)** | True Yamaha DX-style linear phase modulation ($\sin(\theta + k \cdot x)$). Produces bright, punchy, crystalline bells, Rhodes, and glassy plucks. |
| **3** | **TZ-FM (Through-Zero FM)** | Linear Through-Zero FM that reverses phase progression when modulated frequency crosses zero. Retains fundamental pitch stability under extreme modulation depths. |
| **4** | **AM (Amplitude Modulation)** | Classic amplitude modulation. Imparts harmonic body coloration, formant vocal textures, and tremolos without altering carrier pitch. |
| **5** | **Ring Mod (Ring Modulation)** | True 4-quadrant four-multiplier ring modulation. Produces clangorous metallic tones, sci-fi chimes, robotic speech timbres, and harsh industrial textures. |

* **1 $\to$ 2 Depth**: Controls the amount of modulation from Osc 1 into Osc 2.
* **2 $\to$ 1 Depth**: Controls the amount of modulation from Osc 2 into Osc 1.

---

## 6. Real-Time Lissajous Scope

<p align="center">
  <img src="docs/images/crossmod_vectorscope.png" alt="Lissajous scope" width="45%">
</p>

The scope sits above the two depth knobs. In its **MODEL** view you can drag it: sideways for `OSC 1 > 2`, up or down for `OSC 2 > 1`.

1. **MODEL**: Visualizes the internal 2D orbital trajectory between Oscillator 1 ($X$) and Oscillator 2 ($Y$), revealing harmonic ratios, phase locks, and cross-mod deformation.
2. **DRY**: Real-time 2D vector stereo phase scope ($X = \text{Left}, Y = \text{Right}$) of the dry synthesizer engine before the multi-effects rack.
3. **WET**: Real-time 2D vector stereo phase scope after the Multi-FX chain, displaying stereo widening, chorus motion, delay ping-ponging, and reverb diffusion.

---

## 7. Resonant Filter Section (VCF) & Exact 1V/Oct Key Tracking

<p align="center">
  <img src="docs/images/crossmod_filter_vca.png" alt="Resonant VCF & Master VCA" width="60%">
</p>

The picture shows what the filter lets through. Drag it sideways for the cutoff and up or down for the resonance; drag the arrow below it for the envelope amount. The blue curve is the filter as it is at this moment, with all its modulation.

CrossMod features a zero-delay Topology-Preserving Transform (TPT) State Variable Filter:
* **Filter Topologies**: **Lowpass 24dB/oct (4-pole cascade)**, **Lowpass 12dB/oct (2-pole)**, **Bandpass 12dB/oct**, and **Highpass 12dB/oct**.
* **Filter Models**: the left menu changes what kind of filter it is.
  * **Classic**: the state variable filter described above.
  * **Ladder**: four poles with feedback around all of them, for rounder basses and squelchier sweeps. All four types work.
  * **Notch**: removes the frequency at `CUTOFF`; more `RESONANCE` makes the hole narrower.
  * **Transistor**: a warm four-stage ladder. Every stage saturates, and part of the bass goes as the resonance rises.
  * **Diode**: four stages that load each other. A gentler slope at first and a sharp, nasal resonance, for acid lines.
  * **Cascade**: four clean stages that keep their bass. Its whistle is the purest and the loudest.
  * **Screamer**: two stages with diodes in the feedback. Rough and loud, most of all with `DRIVE`.
  * **Comb**: a tuned echo. `CUTOFF` is its pitch and `RESONANCE` how long it rings. The two low-pass types damp it like a string, the band-pass type leaves it bright, and the high-pass type inverts it (hollow, an octave lower). Set `TRACK` to 100% to play it in tune.
  * **Vowel**: `CUTOFF` moves through U, O, A, E and I, and `RESONANCE` makes them more pronounced.
* **Key tracking**: at `TRACK` **100%** the cutoff follows the keys exactly, an octave for an octave; 200% is twice as much. (Up to version 1.3 the same positions of the knob were written as 50% and 100%. Projects sound the same.)
* **Self-oscillation**: **Transistor**, **Diode**, **Cascade** and **Screamer** whistle by themselves from about 88% resonance, in all four types and in tune with the cutoff to within a few cents. With `TRACK` at 100% and the oscillators down you can play the filter like an oscillator. **Ladder** whistles softly from about 95%. **Classic** only rings.
* **Analog Drive**: Soft-saturates the filter core using $C^2$-continuous hyperbolic tangent curves, imparting vintage warmth and harmonic density.
* **Envelope Amount**: Bipolar modulation ($\pm 5\text{ octaves}$) driven by the dedicated Filter ADSR envelope.

---

## 8. VCA, Warmth Saturation & Stereo Imaging

* **Master Volume**: Overall output amplitude gain ($0.0 - 1.0$).
* **Master Pan**: Stereo balance adjustment ($-1.0$ hard left to $+1.0$ hard right).
* **Stereo Width**: Spreads Oscillator 1 to the Left channel and Oscillator 2 to the Right channel ($0\% = \text{true mono mix}, 100\% = \text{full discrete stereo separation}$).
* **VCA Warmth**: Applies tube/tape-style harmonic saturation to the final voice amplifier stage.

---

## 9. Voice Modes (7 Topologies) & Dual Independent Glide

<p align="center">
  <img src="docs/images/crossmod_voice_lfo_envelopes.png" alt="Voice Modes, Dual LFOs, Envelopes" width="85%">
</p>

The **VOICE & GLIDE** section unifies voice management into a single dropdown:

1. **Mono**: Pure monophonic mode with high-note priority legato note buffer.
2. **Mono Unison**: Stacks **8 voices** onto a single note with automatic wide stereo spreading and detuning up to **$\pm 12.0\text{ semitones}$** (1 full octave) via the `THICKNESS` knob (the same knob is `NOTE X-MOD` in modes 4 to 7).
3. **Poly (Multi-Mono)**: Standard 16-voice polyphony where each voice operates independently.
4. **Cyclic Ring**: Daisy-chained closed circular ring modulation loop ($1 \to 2 \to 3 \to \dots \to N \to 1$). Each voice ring-modulates with its neighbor, producing complex metallic bell beating.
5. **Sympathetic All**: Acoustic soundboard body modeling. Computes the composite vibration of all held keys and feeds resonant formant modulation into all voices, sounding like an acoustic grand piano body.
6. **Root Driver**: The lowest held pitch acts as master carrier driver, heavily modulating upper harmonic chords ($v_{\text{root}} \times 2.2$), while upper voices feed 2nd-harmonic shimmer back to the root.
7. **Chaos Diffuse**: Non-linear chaotic phase differential network ($\tanh(2.5 \cdot \Delta v) + 0.35 \cdot \sin(6.28 \cdot v) - 0.2 \cdot v^3$), producing evolving generative textures and analog phase distortion.

In modes 4 to 7 a released note lets go of the others as it fades: the ring closes behind it, or the next lowest note takes over as the root, without a jump at the end of its release.

* **Dual Independent Glide (Glide 1 & Glide 2)**: Set separate portamento glide times for Oscillator 1 and Oscillator 2 ($0.00\text{ s} - 2.50\text{ s}$). Polyphonic glide works across all poly modes!
* **Unison**: In the poly modes, `UNISON` gives every note up to 4 voices. `DETUNE` sets how far apart they are and `SPREAD` how wide they sit. They share the 16 voices, so 4 voices per note leaves 4 notes at once.

### Arpeggiator, Step Modulator and Audio Input

<p align="center">
  <img src="docs/images/crossmod_arp_steps.png" alt="Arpeggiator and step modulator" width="45%">
</p>

Click **ARP + STEPS** below the envelopes.

* **Arpeggiator**: plays the held keys one by one (Up, Down, Up / Down, As Played, Random) or together (Chord), over up to 4 octaves. `GATE` is the length of each note. **HOLD**, or the sustain pedal, keeps it playing after you let go; the next chord replaces the old one. While the host plays, the steps follow its beat.
* **Step modulator**: draw up to 16 values and choose what they move. Right-click sets a step to zero. `GLIDE` slides from one value to the next. It works alongside the matrix, so it does not use up a slot. When the host is stopped, it starts with the first note.
* **Audio In**: choose another track as CrossMod's sidechain input in your DAW, and its loudness becomes the matrix source `Audio In`: a kick can duck the VCA, a voice can open the filter. `SENSITIVITY` sets how loud the track has to be for full effect, `ATTACK` and `RELEASE` how fast the source follows. The input itself is never heard.

---

## 10. Audio-Rate LFOs & ADSR Envelopes

### Audio-Rate LFO 1 & LFO 2
* **Rate Range**: $0.01\text{ Hz}$ (ultra-slow 100-second cycles) to **$2000.0\text{ Hz}$** (audio frequencies).
* **Waveforms**: **Sine**, **Triangle**, **Saw Up**, **Saw Down**, **Square**, and **Sample & Hold**.
* **BPM Sync**: Synchronizes to DAW tempo across 15 musical subdivisions (1/32 to 4 Bars including triplets and dotted notes).
* **RESTART**: starts the LFO again with every note.
* The picture shows its shape and where it is. Drag it up or down for the rate.

### Triple ADSR Envelopes
* **Amp Envelope**: Dedicated amplitude contour with smooth exponential decay and release.
* **Filter Envelope**: Cutoff contour with bipolar depth control.
* **Mod Envelope**: General-purpose modulation envelope routed via the Matrix.
* Drag the three points of an envelope to shape it. The blue dots are the voices that are playing.

---

## 11. 16-Slot Modulation Matrix & Tuned LFO Tracking

<p align="center">
  <img src="docs/images/crossmod_mod_matrix.png" alt="16-Slot Modulation Matrix" width="85%">
</p>

Connect any of the **13 modulation sources** to **25 modulation destinations**:

### Modulation Sources:
`LFO 1`, `LFO 2`, `Amp Env`, `Filter Env`, `Mod Env`, `Random S&H`, `Velocity`, `Mod Wheel (CC 1)`, `Pitch Bend`, `Aftertouch`, `Key Track`, `MPE Slide`, `Audio In`.

### Working with the Matrix
* All 16 slots are visible at once. In each slot, the blue mark shows what comes through now.
* **Drag a source onto a knob** to route it: it takes the first free slot at +25%. Right-click the knob to change or remove it.
* Each slot has a **response curve**: Linear, Exponential, Logarithmic, S-Curve or 8 Steps.

### Drawn Waves and Wavetables
Click the picture of an oscillator to draw its wave, or to load one. Audio files of up to 2048 samples are read as a single cycle; longer files as a wavetable with 2048 samples per frame (up to 64 frames). The **WAVE** knob morphs through the frames and can be modulated (`Osc 1 Wave`, `Osc 2 Wave`). Drawn waves are saved with projects and presets.

### MPE and Tuning
* **MIDI > MPE Controller** gives every key its own bend, pressure (`Aftertouch`) and slide (`MPE Slide`). Set the bend range to match your controller; most use 48 semitones.
* **TUNE** offers historical and equal tunings, and loads Scala scales (`.scl`) and keyboard maps (`.kbm`). If an MTS-ESP master is running, CrossMod follows it. The tuning is saved with the project, not with presets.
* **A B** keeps two versions of the sound to compare: click to switch, right-click to copy the one you hear to the other. B starts as a copy of A. MIDI assignments stay as they are, Undo starts afresh after a switch, and only the version you hear is saved with the project.

### Key Matrix Feature: LFO Pitch Tracking as 3rd/4th Oscillators
* By routing **`Key Track` $\to$ `LFO 1 Rate`** with **`Amount = +0.50`**, the audio-rate LFO tracks the keyboard in **exact 1V/Oct 12-TET tuning**.
* Route LFO 1 to Filter Cutoff or Pitch to achieve tuned 3-oscillator FM or tuned formant modulation!

---

## 12. Studio Multi-Effects Chain (Order Reconfigurable)

<p align="center">
  <img src="docs/images/crossmod_studio_fx.png" alt="Studio Multi-FX Section" width="85%">
</p>

CrossMod includes a three-stage effects processor with **4 selectable routing orders**:
* `MOD > DLY > RVB` (Classic Studio)
* `DLY > MOD > RVB` (Ambient Flanger Delay)
* `MOD > RVB > DLY` (Diffused Delays)
* `RVB > DLY > MOD` (Shoegaze Reverb Chorus)

The window shows the effects in the order that you choose. An effect whose `AMOUNT` is 0% is off and uses no CPU.

### 1. Modulation Effect
* **Types**: **Chorus** (quadrature stereo delay), **Flanger** (high-feedback comb filter), **Phaser** (6-stage allpass ladder), **Ensemble** (multi-tap lush string machine chorus).
* **Controls**: `RATE` ($0.05 - 15\text{ Hz}$), `DEPTH`, `FEEDBACK`, `AMOUNT`.

### 2. Delay Effect
* **Types**: **Tape Delay** (analog tape wow/flutter and pitch-glide inertia), **BBD Analog** (bucket-brigade warm dark roll-off), **Digital Delay** (glitch-free dual-tap crossfade), **Ping-Pong** (alternating stereo bounces).
* **Controls**: `TIME` ($0.01 - 1.8\text{ s}$ or BPM Sync), `FEEDBACK`, `TONE` (lowpass damping), `AMOUNT`.

### 3. Reverb Effect
* **Types**: **Plate Reverb** (bright, fast diffusion), **Room Reverb** (warm studio ambience), **Hall Reverb** (deep cinematic space with 40ms pre-delay).
* **Controls**: `DECAY` ($0.1 - 10.0\text{ s}$), `DAMPING`, `TONE`, `AMOUNT`.

---

## 13. Presets

Click the preset name to open the browser.

* **On the left** are the categories, with **All presets**, **Favourites**, **Last used** and **Your presets** above them. The numbers say how many presets match.
* **Type** to search in names, categories and descriptions.
* **Click a star** to mark a favourite.
* **A click, or the up and down keys**, load a preset while the browser stays open, so you can try one after the other. Return, a double-click, Escape or a click outside close it.
* **Random** loads any of the presets shown. The **<** and **>** buttons in the header stay within what the browser shows too: choose Favourites, for example, and they go through your favourites only.
* **SAVE** asks for a name and a category. Choose one or type a new one: categories are folders inside `Documents/mtyas/CrossMod/Presets`, where you can also sort your files by hand.
* **Right-click one of your own presets** to rename or delete it. Deleted presets go to the bin.

CrossMod has 63 presets. The mod wheel does something in nearly all of the new ones; what the preset is about is written at the bottom of the browser. The eleven presets of version 1 are still there, unchanged, in a category of their own. Projects keep their own settings whatever happens to the presets.

**Start here**

* **Init**: Two plain sines, one on each side: a place to start from.

**Bass**

* **Rubber Transistor**: Transistor filter, two saws. Mod wheel opens it.
* **Acid Diode**: Diode filter at the edge of whistling, sliding steps. Mod wheel adds bite.
* **Deep Phase**: Phase modulation between two sines: solid and round. Mod wheel adds growl.
* **Growler**: Screamer filter moved by a synced LFO. Mod wheel changes how far.
* **Square Root**: Two squares and a sub at unison, clean cascade filter.
* **Slap FM**: A short FM knock on every note. Velocity makes it harder.
* **Comb Pluck Bass**: The comb filter as a string. The cutoff is its tuning.

**Lead**

* **Whistling Cascade**: No oscillators at all: the filter whistles, in tune, and you play it.
* **Hard Screamer**: Two saws into the rough filter. Mod wheel adds cross modulation.
* **Sync-ish Zero**: Through-zero FM sweeps like a hard sync lead.
* **Glass Flute**: Soft triangle, breathing filter. Aftertouch or the wheel for vibrato.
* **Wide Unison**: Eight stacked voices. Mod wheel closes the filter.
* **Table Slider**: A drawn wave scanned by the mod envelope. The wheel sets where it starts.
* **Diode Talker**: A talking lead: diode band-pass moved by the envelope and the wheel.

**Pad**

* **Sympathetic Choir**: Every note bends the others through the filter. Play chords.
* **Slow Glacier**: Four voices to a note, drifting very slowly.
* **Vowel Clouds**: The vowel filter wanders from U to I.
* **Notched Dawn**: A deep notch drifts through a bright chord.
* **Root Tide**: The lowest note plays the others. Change the bass to change the chord.
* **Octave Halo**: The sub oscillator plays two octaves up, like a faint organ.
* **Morphing Tables**: Two drawn waves morph against each other. The wheel pushes them further.
* **Dark Engine**: Low, dense and slightly alarming. The wheel lets the filter whistle.

**Keys**

* **Tine Piano**: Phase modulated tines. Play harder for more bark.
* **Clav Comb**: A comb filter gives the strings, velocity the brightness.
* **Pipe Dream**: A small organ: unison, octave and two octaves.
* **Electric Harpsi**: Bright plucked saws, an octave apart.
* **Felt Hammer**: Soft, muffled and close. Velocity opens it.
* **Ring Toy**: A broken toy piano: ring modulation set by the note.

**Pluck and bell**

* **Galactic Bells**: Bells from ring modulation, wide and long.
* **Ping!**: The filter alone, struck by its envelope. The keys tune it.
* **Karplus Garden**: Plucked comb strings in a bright room. Try chords.
* **Diode Marimba**: A short woody knock with a nasal edge.
* **Frozen Harp**: An arpeggio of thin glass, three octaves.
* **Zero Gravity Bell**: Through-zero FM, metallic at first and pure at the end.

**Brass and strings**

* **Lush Phase Brass**: Two phase modulated oscillators swell like a brass section.
* **Diode Horns**: A sharper, narrower section, for stabs.
* **Coupled Strings**: Each string bows the next. Hold a chord and let go of one note.
* **Solo Bow**: One player. The wheel presses the bow harder.

**Rhythm**

* **Acid Runner**: Diode arpeggio with an accent pattern.
* **Gated Choir**: A held chord, chopped by the step modulator.
* **Stepping Stones**: Steps play a tune on the pitch of oscillator 2.
* **Random Machine**: Sample and hold on a whistling filter.
* **Pumping Saws**: Four-on-the-floor breathing, in time with the song.
* **Chord Stabber**: One chord per beat: the arpeggiator plays all keys at once.

**Texture and effect**

* **Alien Parliament**: Chaotic coupling: every chord argues.
* **Sick Robot II**: An audio-rate LFO on a nasal diode filter.
* **Radio Between Stations**: Two whistles beat against each other in the noise of FM.
* **Falling Apart**: Pitch, filter and pan drop away while you hold the key.
* **Submarine**: Slow pings in deep water.
* **Tape Heart**: A detuned, fluttering memory. The wheel makes it worse.
* **Vowel Machine**: Speaks in steps, a syllable to every eighth.

---

## 14. MIDI Learn & Hardware Controller Integration

* **Right-click a knob** and choose **MIDI learn**, then move a knob or fader on your controller.
* **Forget one** in the same menu, or under **MIDI** in the header, which lists all assignments.
* Assignments are saved with the project. **MIDI > Use these for new projects** keeps them for new projects too.

---

## 15. Sound Design Recipes & Pro Tips

### 🌟 1. Glassy DX7-Style Electric Piano
* **Osc 1**: Sine Wave, Coarse = 0, Level = 0.8
* **Osc 2**: Sine Wave, Coarse = +14 st (Octave + Major 2nd), Level = 0.0
* **Cross-Mod Mode**: **PM (Phase Mod)**, `1 -> 2 Depth` = 0.45
* **Mod Matrix**: `Velocity` $\to$ `CrossMod 1->2` (Amount = +0.65)
* **Effects**: Chorus (Rate 0.8 Hz, Mix 35%) + Plate Reverb (Decay 2.5s, Mix 25%)

### 🌟 2. Massive Sub-Bass with Crisp Attack
* **Osc 1**: Saw Wave, Level = 0.6
* **Osc 2**: Square Wave, Coarse = 0, Level = 0.4
* **3rd Sub Osc**: **Sine Wave**, Octave = **-2 Octaves**, Sub Level = 0.9
* **Filter**: Lowpass 24dB, Cutoff = 350 Hz, Resonance = 0.15, Env Amt = +0.40, Filter Decay = 0.25s
* **Stereo Width**: 0% (solid mono bass punch)

### 🌟 3. Tuned 3rd Oscillator FM Growl
* **LFO 1**: Rate = 220 Hz, Shape = Sine
* **Mod Matrix Slot 0**: `Key Track` $\to$ `LFO 1 Rate` (Amount = +0.50) -> *Now LFO 1 is in perfect 1V/Oct keyboard tune!*
* **Mod Matrix Slot 1**: `LFO 1` $\to$ `Filter Cutoff` (Amount = +0.60)
* **Filter**: Cutoff = 600 Hz, Resonance = 0.75, Drive = 0.50

---

## 15.5 Studio Ecosystem & Cross-Routing Recipes

CrossMod is part of the **MTYAS Audio Suite** and is designed to interface directly with sister plugins:

### 🎹 Recipe A: Generative Voice Coupling (MidiFlux $\to$ CrossMod)
* **Concept**: CrossMod's polyphonic coupling topologies (*Root Driver*, *Cyclic Ring*, *Sympathetic All*) dynamically recalculate based on the exact timing and velocity of active voices.
* **Routing**: Feed **MidiFlux** into CrossMod. In MidiFlux, activate the **Scale Progression Sequencer** and the **Humanizer** block with $\pm 10\text{ms}$ time jitter and velocity dynamics.
* **Result**: Instead of static repetition, the humanized micro-variations trigger varying voice-modulation phase states, yielding an organic acoustic response that continually evolves.

### ✂️ Recipe B: Extreme Screaming Leads with Clean Sub (CrossMod $\to$ OmniSplit)
* **Concept**: High-intensity Through-Zero FM (TZFM) generates rich high-frequency harmonic spray, but heavy processing can smear the low end.
* **Routing**: Route CrossMod into **OmniSplit**. In OmniSplit, engage the **Transient Splitter**:
  * Apply a wavefolder or bitcrusher to the **Attack Transient** stream for razor-sharp mix cut.
  * Keep the **Sustain Sub** stream completely clean and centered, locking the $-2\text{ Oct}$ sub-oscillator in phase.

---

## 16. Complete Parameter & MIDI Specification

| Parameter ID | Name | Range | Default | Description |
| :--- | :--- | :--- | :--- | :--- |
| `voiceMode` | Voice Mode | 0 to 6 | 2 (Poly) | Mono, Unison, Poly, Cyclic, Symp, Root, Chaos |
| `glideTime` / `osc1Glide` | Osc 1 Glide | 0.0 to 2.5 s | 0.05 s | Osc 1 Portamento Glide Time |
| `osc2Glide` | Osc 2 Glide | 0.0 to 2.5 s | 0.05 s | Osc 2 Portamento Glide Time |
| `voiceCrossMod` | Voice X-Mod | 0.0 to 1.0 | 0.0 | Unison detune or Poly X-Mod depth |
| `stereoWidth` | Stereo Width | 0.0 to 1.0 | 0.75 | 0% Mono to 100% Discrete Stereo |
| `crossModMode` | X-Mod Mode | 0 to 4 | 0 (FM) | FM, PM, TZFM, AM, RingMod |
| `crossMod1to2` | 1 -> 2 Depth | 0.0 to 1.0 | 0.0 | Modulation Osc 1 into Osc 2 |
| `crossMod2to1` | 2 -> 1 Depth | 0.0 to 1.0 | 0.0 | Modulation Osc 2 into Osc 1 |
| `subOscWaveform` | Sub Wave | 0 to 3 | 0 (Sine) | Sine, Tri, Saw, Square |
| `subOscOctave` | Sub Octave | 5 choices | -1 Octave | -1, -2, same, +1 or +2 octaves |
| `subOscLevel` | Sub Level | 0.0 to 1.0 | 0.0 | Volume of isolated 3rd Sub Osc |
| `filterCutoff` | Cutoff | 20 to 20000 Hz | 15000 Hz | Filter Cutoff Frequency |
| `filterResonance` | Resonance | 0.0 to 1.0 | 0.1 | Filter Q / Self-oscillation |
| `filterKeyTrack` | Key Track | 0% to 200% | 100% (in tune) | How much the cutoff follows the keys |
| `filterModel` | Filter Model | 9 choices | Classic | Classic, Ladder, Transistor, Diode, Cascade, Screamer, Notch, Comb, Vowel |
| `unisonVoices` | Unison | 1 to 4 | 1 | Voices per note in the poly modes |
| `unisonDetune` | Detune | 0 to 100 ct | 12 ct | Distance of the outer unison voices |
| `unisonWidth` | Spread | 0.0 to 1.0 | 0.6 | Stereo width of the unison voices |
| `arpOn`, `arpMode`, `arpRate`, `arpOctaves`, `arpGate`, `arpHold` | Arpeggiator | | Off | See section 9 |
| `seqDest`, `seqAmount`, `seqRate`, `seqLength`, `seqGlide`, `seqStep_0` to `_15` | Step Modulator | | None | See section 9 |
| `inputGain`, `inputAttack`, `inputRelease` | Audio In | -12 to 36 dB, 0.5 to 500 ms, 5 to 3000 ms | 6 dB, 5 ms, 150 ms | See section 9 |
| `vcaSaturation` | VCA Warmth | 0.0 to 1.0 | 0.1 | Analog Tube Saturation |
| `fxRoutingOrder` | FX Order | 0 to 3 | 0 (M-D-R) | Multi-FX stage order |

---
*Manual compiled for CrossMod Synthesizer Release v1.3.0.*
