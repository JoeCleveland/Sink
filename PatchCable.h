#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class PatchCable {
public:
    class Point{
    public:
        float x = 0;
        float y = 0;
        float v_x = 0.0;
        float v_y = 0.0;

        Point() {}
        Point(float x, float y) : x(x), y(y) {}

        float dist(Point B) {
            return std::sqrtf(
                std::powf(x - B.x, 2) +
                std::powf(y - B.y, 2)
            );
        }

        void step(float dt) {
            x += v_x * dt;
            y += v_y * dt;
            v_x = (1 - dt)*v_x + dt*(v_x * 0.01);
            v_y = (1 - dt)*v_y + dt*(v_y * 0.01);
        }
    };

    PatchCable() {
        null_state = true;
    };
    PatchCable(Point start_point);

    void draw(juce::Graphics& g);
    void set_endpoint(Point end_point);
    void update();

    bool null_state;

private:
    Point start_point;
    Point end_point;
    std::vector<Point> cable_points;

    void draw_segment(juce::Graphics& g, Point A, Point B);
    Point update_point_forces(Point p_prev, Point p_curr, Point p_next, float dt);
};