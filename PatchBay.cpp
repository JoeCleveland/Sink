#include "PatchBay.h"

PatchBay::PatchBay() {
   startTimer(25); 
}

void PatchBay::startCable(PatchPoint* startPoint) {
    this->startPoint = startPoint;
    this->temp_cable = PatchCable(PatchCable::Point(startPoint->getX(), startPoint->getY()));
}

void PatchBay::finishCable(PatchPoint* finishPoint) {
    this->temp_cable.null_state = true;
}

void PatchBay::moveCable(int drag_dist_x, int drag_dist_y) {
    if(!this->temp_cable.null_state) {
        this->temp_cable.set_endpoint(
            PatchCable::Point(this->startPoint->getX() + drag_dist_x,
                              this->startPoint->getY() + drag_dist_y));
    }
}

void PatchBay::drawCables(juce::Graphics& g) {
    if(!this->temp_cable.null_state) {
        this->temp_cable.draw(g);
    }
}

void PatchBay::timerCallback() {
    this->temp_cable.update();
}