#define JUCE_MODAL_LOOPS_PERMITTED 1
#include <juce_gui_extra/juce_gui_extra.h>
#include <iostream>
#include "../Source/CrossMod/CrossModProcessor.h"
#include "../Source/CrossMod/UI/CrossModEditor.h"
#include "../Source/CrossMod/UI/PatternComponent.h"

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

    const int width = 1060;
    const int height = 830;
    ed->setVisible(true);
    ed->setBounds(0, 0, width, height);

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

    // 1. Full interface snapshot
    auto fullImg = ed->createComponentSnapshot(ed->getLocalBounds(), false, 1.0f);
    saveImage(fullImg, "crossmod_screenshot.png");
    saveImage(fullImg, "crossmod_full.png");

    // Sub-panel crops
    // Oscillators & Cross-Modulation Section
    auto oscCrossMod = fullImg.getClippedImage(juce::Rectangle<int>(24, 48, 638, 218));
    saveImage(oscCrossMod, "crossmod_oscillators_crossmod.png");

    // Resonant VCF & Master VCA
    auto filterVca = fullImg.getClippedImage(juce::Rectangle<int>(664, 48, 370, 218));
    saveImage(filterVca, "crossmod_filter_vca.png");

    // CRT Lissajous Vectorscope with Cross-Mod controls
    auto vectorscope = fullImg.getClippedImage(juce::Rectangle<int>(275, 48, 255, 218));
    saveImage(vectorscope, "crossmod_vectorscope.png");

    // Voice Engine, LFOs & Envelopes
    auto voiceLfoEnv = fullImg.getClippedImage(juce::Rectangle<int>(24, 270, 1010, 225));
    saveImage(voiceLfoEnv, "crossmod_voice_lfo_envelopes.png");

    // 8-Slot Modulation Matrix
    auto modMatrix = fullImg.getClippedImage(juce::Rectangle<int>(24, 500, 1010, 158));
    saveImage(modMatrix, "crossmod_mod_matrix.png");

    // Studio Multi-FX Section
    auto studioFx = fullImg.getClippedImage(juce::Rectangle<int>(24, 661, 1010, 156));
    saveImage(studioFx, "crossmod_studio_fx.png");

    // Arpeggiator and step modulator, with an example pattern
    {
        const auto set = [&](const juce::ParameterID& id, float value)
        {
            auto* parameter = processor.getAPVTS().getParameter(id.getParamID());
            parameter->setValueNotifyingHost(parameter->convertTo0to1(value));
        };
        set(CrossModIDs::arpOn, 1.0f);
        set(CrossModIDs::arpMode, 2.0f);
        set(CrossModIDs::arpOctaves, 2.0f);
        set(CrossModIDs::seqDest, (float) ModDestination::FilterCutoff);
        const float steps[16] = { 0.9f, 0.1f, 0.4f, -0.3f, 0.7f, 0.0f, -0.5f, 0.2f, 1.0f, 0.3f, -0.2f, 0.5f, -0.8f, 0.6f, 0.1f, -0.4f };
        for (int i = 0; i < 16; ++i)
            set(CrossModIDs::seqStep(i), steps[i]);
        PatternComponent pattern(processor);
        for (int i = 0; i < 10; ++i)
            juce::MessageManager::getInstance()->runDispatchLoopUntil(10);
        saveImage(pattern.createComponentSnapshot(pattern.getLocalBounds(), false, 1.0f), "crossmod_arp_steps.png");
    }

    std::cout << "All CrossMod screenshots generated successfully!" << std::endl;
    return 0;
}
