#pragma once
#include <algorithm>
#include "main.h"
#include "StatusFrame.hpp"
#include "Robot.hpp"


class XRobot: public Robot
{
    pros::MotorGroup fl;
    pros::MotorGroup fr;
    pros::MotorGroup bl;
    pros::MotorGroup br;

public:
    XRobot(std::initializer_list<int8_t> flP, std::initializer_list<int8_t> frP,
           std::initializer_list<int8_t> blP, std::initializer_list<int8_t> brP, int rpm, int imuP)
    : Robot(rpm, imuP), fl(flP), fr(frP), bl(blP), br(brP)
    {}

    void motorControl(int flS, int frS, int blS, int brS)
    {
        flS = std::clamp(flS, -RPM, RPM);
        frS = std::clamp(frS, -RPM, RPM);
        blS = std::clamp(blS, -RPM, RPM);
        brS = std::clamp(brS, -RPM, RPM);

        fl.move_velocity(flS);
        fr.move_velocity(frS);
        bl.move_velocity(blS);
        br.move_velocity(brS);

        status.fl = flS;
        status.fr = frS;
        status.bl = blS;
        status.br = brS;
    }

    void stopMotors() override
    {
        motorControl(0, 0, 0, 0);
    }

    void doSetMotorStatus(StatusFrame* sf) override
    {
        motorControl(sf->fl, sf->fr, sf->bl, sf->br);
    }

    virtual ~XRobot() = default;
};