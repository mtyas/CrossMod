#define JUCE_MODAL_LOOPS_PERMITTED 1
#include <juce_gui_extra/juce_gui_extra.h>
#include <iostream>
#include "../Source/PluginProcessor.h"
#include "../Source/PluginEditor.h"

/** The modules and their controls, as the manual lists them */
static void printReference()
{
    for (const auto& item : MidiFlux::MidiBlockFactory::getCatalog())
    {
        const auto block = MidiFlux::MidiBlockFactory::createBlock(item.typeId);
        std::cout << "### " << item.displayName << "\n" << MidiFlux::getModuleHelp(item.typeId) << "\n\n| Control | Values | What it does |\n| :--- | :--- | :--- |\n";
        for (int i = 0; i < block->getNumParameters(); ++i)
        {
            const auto& d = block->getParameterDef(i);
            juce::StringArray options;
            for (const auto& o : d.options) options.add(o);
            const auto values = options.size() > 16 ? "one of " + juce::String(options.size()) : options.isEmpty() ? d.toText(d.minValue) + " to " + d.toText(d.maxValue) : options.joinIntoString(", ");
            std::cout << "| **" << d.name << "** | " << values << " | " << MidiFlux::getControlHelp(item.typeId, i) << " |\n";
        }
        std::cout << "\n";
    }
}

int main(int argc, char* argv[])
{
    juce::ScopedJuceInitialiser_GUI guiInit;
    if (argc > 1 && juce::String(argv[1]) == "--reference")
    {
        printReference();
        return 0;
    }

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

    const int width = MidiFlux::MidiFluxContent::width;
    const int height = MidiFlux::MidiFluxContent::height;
    auto& content = ed->getContent();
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

    juce::AudioBuffer<float> audio(2, 512);
    const auto play = [&](std::initializer_list<juce::MidiMessage> messages, int blocks)
    {
        juce::MidiBuffer midi;
        for (const auto& m : messages) midi.addEvent(m, 0);
        for (int i = 0; i < blocks; ++i)
        {
            processor.processBlock(audio, midi);
            midi.clear();
            juce::MessageManager::getInstance()->runDispatchLoopUntil(11);
        }
    };
    using M = juce::MidiMessage;

    // 1. The rack with keyboard and notes
    play({ M::noteOn(1, 60, (juce::uint8) 100), M::noteOn(1, 64, (juce::uint8) 100), M::noteOn(1, 67, (juce::uint8) 100) }, 70);
    auto standardImg = ed->createComponentSnapshot(ed->getLocalBounds(), false, 2.0f);
    saveImage(standardImg, "midiflux_screenshot.png");
    saveImage(standardImg, "midiflux_full.png");

    // Rack modules crop (Rack cards)
    auto rackBlocks = standardImg.getClippedImage(juce::Rectangle<int>(0, 88, width * 2, 616));
    saveImage(rackBlocks, "midiflux_rack_blocks.png");

    // Virtual Keyboard & Monitor crop
    auto kbdMonitor = standardImg.getClippedImage(juce::Rectangle<int>(0, 1400, width * 2, 200));
    saveImage(kbdMonitor, "midiflux_keyboard_monitor.png");

    // 2. Scale Sequencer view (expanded)
    processor.getChain().getScaleProgression().setEnabled(true);
    content.showPanels(true, false, true);
    for (int i = 0; i < 15; ++i)
        juce::MessageManager::getInstance()->runDispatchLoopUntil(10);
    auto seqImg = ed->createComponentSnapshot(ed->getLocalBounds(), false, 2.0f);
    saveImage(seqImg.getClippedImage({ 0, 0, width * 2, 820 }), "midiflux_scale_sequencer.png");

    // 3. The harmonic modules, with the piano roll open
    auto& chain = processor.getChain();
    chain.getScaleProgression().setEnabled(false);
    chain.clearAllBlocks();
    for (const char* type : { "chords", "voice_leading", "chord_follow", "channel_spread" })
        chain.addBlock(type);
    content.showPanels(false, true, true);
    const int roots[] = { 60, 65, 67, 69, 64, 62, 67, 60 };
    for (int i = 0; i < 64; ++i)
    {
        juce::MidiBuffer midi;
        if (i % 8 == 0) midi.addEvent(juce::MidiMessage::noteOn(1, roots[i / 8], (juce::uint8) 100), 0);
        if (i % 8 == 7) midi.addEvent(juce::MidiMessage::noteOff(1, roots[i / 8]), 0);
        processor.processBlock(audio, midi);
        juce::MessageManager::getInstance()->runDispatchLoopUntil(80);
    }
    saveImage(ed->createComponentSnapshot(ed->getLocalBounds(), false, 2.0f), "midiflux_piano_roll.png");

    std::cout << "All MidiFlux screenshots generated successfully!" << std::endl;
    return 0;
}
