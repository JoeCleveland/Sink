#include "PatchCable.h"
#include <iostream>

PatchCable::PatchCable(Point start_point) : start_point(start_point), end_point(start_point) {
    this->null_state = false;

    this->cable_points.emplace_back(Point(start_point.x + 1.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 2.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 3.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 4.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 5.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 5.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 5.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 5.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 5.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 5.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 5.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 5.0, start_point.y));
    this->cable_points.emplace_back(Point(start_point.x + 5.0, start_point.y));
}

void PatchCable::set_endpoint(Point end_point) {
    this->end_point = end_point;
}

PatchCable::Point PatchCable::update_point_forces(Point p_prev, Point p_curr, Point p_next, float dt) {
    float dist_pre = p_curr.dist(p_prev);
    float dist_next = p_curr.dist(p_next);
    float OPT_LEN = 4.0;
    float K = 6.0;

    float force_pre = K * (dist_pre - OPT_LEN);
    float theta_pre = std::atan2f(p_prev.y - p_curr.y, p_prev.x - p_curr.x);
    p_curr.v_x += std::cosf(theta_pre) * force_pre * dt;
    p_curr.v_y += std::sinf(theta_pre) * force_pre * dt;

    float force_next = K * (OPT_LEN - dist_next);
    float theta_next = std::atan2f(p_curr.y - p_next.y, p_curr.x - p_next.x);
    p_curr.v_x += std::cosf(theta_next) * force_next * dt;
    p_curr.v_y += std::sinf(theta_next) * force_next * dt;

    return p_curr;
}

void PatchCable::update() {

    float dt = 0.1;

    for(int p_i = 0; p_i < this->cable_points.size(); p_i++) {
        Point prev_cable = this->start_point;
        Point next_cable = this->end_point;

        if(p_i - 1 >= 0)
            prev_cable = this->cable_points[p_i - 1];
        if(p_i + 1 <= this->cable_points.size() - 1)
            next_cable = this->cable_points[p_i + 1];

        this->cable_points[p_i] = this->update_point_forces(
            prev_cable,
            this->cable_points[p_i],
            next_cable,
            dt
        );

        this->cable_points[p_i].step(0.005);
    }
}

void PatchCable::draw_segment(juce::Graphics& g, Point A, Point B) {
    g.setColour(juce::Colour(0xFFFF0000));
    g.drawLine(A.x, A.y, B.x, B.y, 3.0);
    g.setColour(juce::Colour(0xFF00FF00));
    g.drawLine(A.x, A.y, B.x, B.y, 2.0);
    g.setColour(juce::Colour(0xFF00FFFF));
    g.drawLine(A.x, A.y, B.x, B.y, 1.0);
    g.setColour(juce::Colour(0xFFFFFF00));
    g.drawLine(A.x+4, A.y+4, B.x+4, B.y+4, 1.0);
}

void PatchCable::draw(juce::Graphics& g) {
    std::cout << "PATCH CABLE POINTS >>>>>>>> " << std::endl;

    int N_SEG = this->cable_points.size() + 1;
    for(int seg = 0; seg < N_SEG; seg++) {
        Point prev_seg = this->start_point;
        Point next_seg = this->end_point;
        if(seg > 0)
            prev_seg = this->cable_points[seg - 1];
        if(seg < N_SEG - 1)
            next_seg = this->cable_points[seg];
        this->draw_segment(g, prev_seg, next_seg);
    }
}