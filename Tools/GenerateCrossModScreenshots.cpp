#define JUCE_MODAL_LOOPS_PERMITTED 1
#include <juce_gui_extra/juce_gui_extra.h>
#include <iostream>
#include "../Source/CrossMod/CrossModProcessor.h"
#include "../Source/CrossMod/UI/CrossModEditor.h"

int main(int argc, char* argv[])
{
    juce::ignoreUnused(argc, argv);
    juce::ScopedJuceInitialiser_GUI guiInit;

    std::cout << "Starting CrossMod screenshot generation..." << std::endl;

    CrossModProcessor processor;
    processor.setPlayConfigDetails(0, 2, 44100.0, 512);
    processor.prepareToPlay(44100.0, 512);

    std::unique_ptr<juce::AudioProcessorEditor> editor(processor.createEditorIfNeeded());
    if (!editor)
    {
        std::cerr << "Failed to create editor!" << std::endl;
        return 1;
    }

    auto* ed = dynamic_cast<CrossModEditor*>(editor.get());
    if (!ed)
    {
        std::cerr << "Failed to cast to CrossModEditor!" << std::endl;
        return 1;
    }

    ed->setSize(CrossModContent::width, CrossModContent::height);
    ed->addToDesktop(0);
    ed->setVisible(true);

    // An example sound: a chord with some movement
    const auto set = [&](const juce::ParameterID& id, float value)
    {
        auto* parameter = processor.getAPVTS().getParameter(id.getParamID());
        parameter->setValueNotifyingHost(parameter->convertTo0to1(value));
    };
    set(CrossModIDs::voiceMode, (float) VoiceMode::PolyMultiMono);
    set(CrossModIDs::crossMod1to2, 0.22f);
    set(CrossModIDs::osc2Coarse, 7.0f);
    set(CrossModIDs::filterCutoff, 1400.0f);
    set(CrossModIDs::filterResonance, 0.42f);
    set(CrossModIDs::filterEnvAmt, 0.35f);
    set(CrossModIDs::modFxMix, 0.3f);
    set(CrossModIDs::reverbFxMix, 0.35f);
    const auto connect = [&](int row, ModSource source, ModDestination dest, float amount)
    {
        set(CrossModIDs::modSlotSource(row), (float) source);
        set(CrossModIDs::modSlotDest(row), (float) dest);
        set(CrossModIDs::modSlotAmount(row), amount);
    };
    connect(0, ModSource::LFO1, ModDestination::FilterCutoff, 0.25f);
    connect(1, ModSource::LFO2, ModDestination::CrossMod1to2, 0.2f);
    connect(2, ModSource::ModEnv, ModDestination::Osc2Level, 0.3f);
    {
        juce::AudioBuffer<float> buffer(2, 512);
        juce::MidiBuffer midi;
        for (const int note : { 48, 55, 60, 64 })
            midi.addEvent(juce::MidiMessage::noteOn(1, note, 0.8f), 0);
        for (int i = 0; i < 40; ++i)
        {
            buffer.clear();
            processor.processBlock(buffer, midi);
            midi.clear();
        }
    }

    // Pump message queue to ensure components are positioned and updated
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

    // Twice the size, so that they are sharp
    const auto save = [&](juce::Rectangle<int> area, const char* name) { saveImage(ed->createComponentSnapshot(area, false, 2.0f), name); };
    const auto all = ed->getLocalBounds();
    save(all, "crossmod_screenshot.png");
    save(all, "crossmod_full.png");
    save({ 8, 48, 638, 236 }, "crossmod_oscillators_crossmod.png");
    save({ 766, 48, 466, 236 }, "crossmod_filter_vca.png");
    save({ 188, 48, 278, 236 }, "crossmod_vectorscope.png");
    save({ 8, 284, 1224, 226 }, "crossmod_voice_lfo_envelopes.png");
    save({ 8, 510, 1224, 150 }, "crossmod_mod_matrix.png");
    save({ 8, 660, 1224, 132 }, "crossmod_studio_fx.png");

    // Arpeggiator and step modulator, with an example pattern
    set(CrossModIDs::arpOn, 1.0f);
    set(CrossModIDs::arpMode, 2.0f);
    set(CrossModIDs::arpOctaves, 2.0f);
    set(CrossModIDs::seqDest, (float) ModDestination::FilterCutoff);
    const float steps[16] = { 0.9f, 0.1f, 0.4f, -0.3f, 0.7f, 0.0f, -0.5f, 0.2f, 1.0f, 0.3f, -0.2f, 0.5f, -0.8f, 0.6f, 0.1f, -0.4f };
    for (int i = 0; i < 16; ++i)
        set(CrossModIDs::seqStep(i), steps[i]);
    ed->getContent().showPage(1);
    for (int i = 0; i < 10; ++i)
        juce::MessageManager::getInstance()->runDispatchLoopUntil(10);
    save({ 8, 510, 1224, 150 }, "crossmod_arp_steps.png");

    std::cout << "All CrossMod screenshots generated successfully!" << std::endl;
    return 0;
}
