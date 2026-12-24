#define JUCE_MODAL_LOOPS_PERMITTED 1
#include <juce_gui_extra/juce_gui_extra.h>
#include <iostream>
#include "../Source/PluginProcessor.h"
#include "../Source/PluginEditor.h"

int main(int argc, char* argv[])
{
    juce::ignoreUnused(argc, argv);
    juce::ScopedJuceInitialiser_GUI guiInit;

    std::cout << "Starting MidiFlux screenshot generation..." << std::endl;

    MidiFlux::MidiFluxAudioProcessor processor;
    processor.prepareToPlay(44100.0, 512);

    std::unique_ptr<juce::AudioProcessorEditor> editor(processor.createEditorIfNeeded());
    if (!editor)
    {
        std::cerr << "Failed to create editor!" << std::endl;
        return 1;
    }

    auto* ed = dynamic_cast<MidiFlux::MidiFluxAudioProcessorEditor*>(editor.get());
    if (!ed)
    {
        std::cerr << "Failed to cast to MidiFluxAudioProcessorEditor!" << std::endl;
        return 1;
    }

    const int width = 1180;
    const int height = 680;
    ed->setVisible(true);
    ed->setBounds(0, 0, width, height);

    for (int i = 0; i < 30; ++i)
        juce::MessageManager::getInstance()->runDispatchLoopUntil(10);

    juce::File imagesDir = juce::File::getCurrentWorkingDirectory().getChildFile("docs/images");
    imagesDir.createDirectory();

    auto saveImage = [&](const juce::Image& img, const juce::String& filename) {
        juce::File outFile = imagesDir.getChildFile(filename);
        if (outFile.existsAsFile())
            outFile.deleteFile();
        juce::FileOutputStream fos(outFile);
        if (fos.openedOk())
        {
            juce::PNGImageFormat png;
            png.writeImageToStream(img, fos);
            std::cout << "  Saved: " << outFile.getFullPathName() << " (" << img.getWidth() << "x" << img.getHeight() << ", " << outFile.getSize() << " bytes)" << std::endl;
        }
        else
        {
            std::cerr << "  Failed to save: " << outFile.getFullPathName() << std::endl;
        }
    };

    // 1. Standard view (Modular Rack + Keyboard + Monitor)
    ed->setScaleSequencerVisible(false);
    for (int i = 0; i < 15; ++i)
        juce::MessageManager::getInstance()->runDispatchLoopUntil(10);
    auto standardImg = ed->createComponentSnapshot(ed->getLocalBounds(), false, 1.0f);
    saveImage(standardImg, "midiflux_screenshot.png");
    saveImage(standardImg, "midiflux_full.png");

    // Rack modules crop (Rack cards)
    auto rackBlocks = standardImg.getClippedImage(juce::Rectangle<int>(0, 50, width, 400));
    saveImage(rackBlocks, "midiflux_rack_blocks.png");

    // Virtual Keyboard & Monitor crop
    auto kbdMonitor = standardImg.getClippedImage(juce::Rectangle<int>(0, 450, width, 230));
    saveImage(kbdMonitor, "midiflux_keyboard_monitor.png");

    // 2. Scale Sequencer view (expanded)
    ed->setScaleSequencerVisible(true);
    for (int i = 0; i < 15; ++i)
        juce::MessageManager::getInstance()->runDispatchLoopUntil(10);
    auto seqImg = ed->createComponentSnapshot(ed->getLocalBounds(), false, 1.0f);
    saveImage(seqImg, "midiflux_scale_sequencer.png");

    // 3. The harmonic modules, with the piano roll open
    ed->setScaleSequencerVisible(false);
    auto& chain = processor.getChain();
    chain.clearAllBlocks();
    for (const char* type : { "chords", "voice_leading", "chord_follow", "channel_spread" })
        chain.addBlock(type);
    ed->setPianoRollVisible(true);
    juce::AudioBuffer<float> audio(2, 512);
    const int roots[] = { 60, 65, 67, 69, 64, 62, 67, 60 };
    for (int i = 0; i < 64; ++i)
    {
        juce::MidiBuffer midi;
        if (i % 8 == 0) midi.addEvent(juce::MidiMessage::noteOn(1, roots[i / 8], (juce::uint8) 100), 0);
        if (i % 8 == 7) midi.addEvent(juce::MidiMessage::noteOff(1, roots[i / 8]), 0);
        processor.processBlock(audio, midi);
        juce::MessageManager::getInstance()->runDispatchLoopUntil(60);
    }
    saveImage(ed->createComponentSnapshot(ed->getLocalBounds(), false, 1.0f), "midiflux_piano_roll.png");

    std::cout << "All MidiFlux screenshots generated successfully!" << std::endl;
    return 0;
}
