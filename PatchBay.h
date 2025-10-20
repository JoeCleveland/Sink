#pragma once

#include "PatchPoint.h"
#include "PatchCable.h"

class PatchPoint;

class PatchBay : private juce::Timer {
public:
    PatchBay();

    void startCable(PatchPoint* startPoint);
    void finishCable(PatchPoint* finishPoint);
    void moveCable(int drag_dist_x, int drag_dist_y);

    void drawCables(juce::Graphics& g);
    void timerCallback() override;

    PatchPoint* startPoint;

    bool temp_cable_on = false;
    PatchCable temp_cable; 
};