#pragma once

#include "../AFRCS/Driver.hpp"
#include "../AFRCS/XRobot.hpp"
#include <cmath>
#include <algorithm>

class XDriver : public Driver
{
private:
    XRobot* robot;

public:
    XDriver(XRobot* r) : Driver(r), robot(r) {}

    void doUpdate()
    {
        double strafe  = master.get_analog(ANALOG_LEFT_X)  / 127.0;
        double forward = master.get_analog(ANALOG_LEFT_Y)  / 127.0;
        double rotate  = 0.40 * master.get_analog(ANALOG_RIGHT_X) / 127.0; 

        
        if (master.get_digital(DIGITAL_R1))
        {
            strafe  *= 0.3;
            forward *= 0.3;
            rotate  *= 0.3;
        }

        double fl = forward + strafe + rotate;
        double fr = forward - strafe - rotate;
        double bl = forward - strafe + rotate;
        double br = forward + strafe - rotate;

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
