#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PatchBay.h"

class PatchBay;

class PatchPoint : public juce::Component {
public:
    PatchPoint(PatchBay* bay);

private:
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;

    bool mouse_down = false;

    PatchBay* bay;
};