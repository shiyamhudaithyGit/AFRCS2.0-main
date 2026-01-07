#pragma once
#include <algorithm>
#include "main.h"
#include "StatusFrame.hpp"
#include "Robot.hpp"


class DRobot: public Robot
{
    pros::MotorGroup left;
    pros::MotorGroup right;

public:
    DRobot(std::initializer_list<int8_t> l, std::initializer_list<int8_t> r, int rpm, int imuP)
    : Robot(rpm, imuP), left(l), right(r)
    {}

    void motorControl(int l, int r)
    {
        l = std::clamp(l, -RPM, RPM);
        r = std::clamp(r, -RPM, RPM);

        left.move_velocity(l);
        right.move_velocity(r);

        status.fl = l;
        status.fr = r;
    }

    void stopMotors() override
    {
        motorControl(0, 0);
    }

    void doSetMotorStatus(StatusFrame* sf) override
    {
        motorControl(sf->fl, sf->fr);
    }

    virtual ~DRobot() = default;
};