#pragma once

#include "../AFRCS/Driver.hpp"
#include "../AFRCS/XRobot.hpp"
#include <cmath>
#include <algorithm>

class XDriverFOC : public Driver
{
private:
    XRobot* robot;

    double continuousHeading = 0.0;
    double lastHeading = 0.0;
    bool firstUpdate = true;

public:
    XDriverFOC(XRobot* r) : Driver(r), robot(r) {}

    void doUpdate() override
    {
        double strafe  = master.get_analog(ANALOG_LEFT_X)  / 127.0;
        double forward = master.get_analog(ANALOG_LEFT_Y)  / 127.0;
        double rotate  = 0.4* master.get_analog(ANALOG_RIGHT_X) / 127.0;

        if(abs(strafe) < 5 || abs(forward) < 5 || abs(rotate) < 3)

        if (master.get_digital(DIGITAL_R1))
        {
            strafe  *= 0.3;
            forward *= 0.3;
            rotate  *= 0.3;
        }

        double rawHeading = robot->getHeading();
        
        if (!std::isfinite(rawHeading))
            return;

        if (firstUpdate)
        {
            lastHeading = rawHeading;
            firstUpdate = false;
        }

        double delta = -(rawHeading - lastHeading);


        if (delta > 180.0)  delta -= 360.0;
        if (delta < -180.0) delta += 360.0;

        continuousHeading += delta;
        lastHeading = rawHeading;

        double headingRad = continuousHeading * M_PI / 180.0;

        double robotX =
            strafe  * std::cos(headingRad) +
            forward * std::sin(headingRad);

        double robotY =
           -strafe  * std::sin(headingRad) +
            forward * std::cos(headingRad);

        double fl = robotY + robotX + rotate;
        double fr = robotY - robotX - rotate;
        double bl = robotY - robotX + rotate;
        double br = robotY + robotX - rotate;


        double maxVal = std::max({
            std::fabs(fl),
            std::fabs(fr),
            std::fabs(bl),
            std::fabs(br),
            1.0
        });

        fl /= maxVal;
        fr /= maxVal;
        bl /= maxVal;
        br /= maxVal;

        robot->motorControl(
            fl * r->RPM,
            fr * r->RPM,
            bl * r->RPM,
            br * r->RPM
        );

    }
};
