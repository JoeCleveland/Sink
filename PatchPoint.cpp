#include "PatchPoint.h"
#include <iostream>

PatchPoint::PatchPoint(PatchBay* bay) : bay(bay) {

}

void PatchPoint::paint(juce::Graphics& g) {
    g.setColour(juce::Colour(0xFF00FFFF));
    g.drawRect(0, 0, 20, 20);

    if(this->mouse_down) {
        g.setColour(juce::Colour(0x44FF55BB));
        g.fillRect(0, 0, 20, 20);

        g.setColour(juce::Colour(0xFF00FFAA));
        g.drawRect(0, 0, 20, 20, 2.0);
    }
}

void PatchPoint::resized() {

}

void PatchPoint::mouseDown(const juce::MouseEvent& e) {
    this->mouse_down = true;
    this->bay->startCable(this);
    // this->repaint();
    this->getParentComponent()->repaint();
}

void PatchPoint::mouseUp(const juce::MouseEvent& e) {
    this->mouse_down = false;
    this->bay->finishCable(this);
    // this->repaint();
    this->getParentComponent()->repaint();
}

void PatchPoint::mouseDrag(const juce::MouseEvent& e) {
    this->bay->moveCable(e.x, e.y);
    // this->repaint();
    this->getParentComponent()->repaint();
}