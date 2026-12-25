#define JUCE_MODAL_LOOPS_PERMITTED 1
#include <juce_gui_extra/juce_gui_extra.h>
#include <iostream>
#include "../Source/TransientSplit/TransientSplitProcessor.h"
#include "../Source/TransientSplit/UI/TransientSplitEditor.h"

int main(int argc, char* argv[])
{
    juce::ignoreUnused(argc, argv);
    juce::ScopedJuceInitialiser_GUI guiInit;

    std::cout << "Starting OmniSplit screenshot generation..." << std::endl;

    TransientSplitProcessor processor;
    processor.setPlayConfigDetails(2, 2, 44100.0, 512);
    processor.prepareToPlay(44100.0, 512);

    std::unique_ptr<juce::AudioProcessorEditor> editor(processor.createEditorIfNeeded());
    if (!editor)
    {
        std::cerr << "Failed to create editor!" << std::endl;
        return 1;
    }

    auto* ed = dynamic_cast<TransientSplitEditor*>(editor.get());
    if (!ed)
    {
        std::cerr << "Failed to cast to TransientSplitEditor!" << std::endl;
        return 1;
    }

    const int width = 1320;
    const int height = 860;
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

    auto captureTab = [&](OmniContent::Page page, const juce::String& filename) {
        for (auto* child : ed->getChildren())
            if (auto* content = dynamic_cast<OmniContent*>(child))
                content->show(page);
        for (int i = 0; i < 20; ++i)
            juce::MessageManager::getInstance()->runDispatchLoopUntil(10);
        auto img = ed->createComponentSnapshot(ed->getLocalBounds(), false, 1.0f);
        saveImage(img, filename);
        return img;
    };

    // 1. Pre-Processor Splitters view (Transient/Sustain, 3-Band ZDF Filterbank, Mid/Side, Dynamic, Spectral, Phase)
    auto preProcImg = captureTab(OmniContent::splitPage, "omnisplit_preprocess_splitters.png");
    saveImage(preProcImg, "omnisplit_screenshot.png");
    saveImage(preProcImg, "omnisplit_full.png");

    // 2. 8-Slot Modular Effects Rack
    captureTab(OmniContent::rackPage, "omnisplit_fx_rack.png");

    // 3. Audio Routing Diagram
    captureTab(OmniContent::routingPage, "omnisplit_routing_diagram.png");

    // 4. Modulators View (LFOs, Follower, Turing Machine, XY Pads)
    captureTab(OmniContent::modulatorsPage, "omnisplit_modulators.png");

    // 5. Modulation Matrix View
    captureTab(OmniContent::matrixPage, "omnisplit_mod_matrix.png");

    std::cout << "All OmniSplit screenshots generated successfully!" << std::endl;
    return 0;
}
