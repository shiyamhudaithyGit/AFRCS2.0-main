#pragma once

#include "../AFRCS/Driver.hpp"
#include "../AFRCS/DRobot.hpp"
#include "../AFRCS/Robot.hpp"
#include "main.h"


class TankDriver : public Driver
{
private:
    DRobot * robot;
public:
    TankDriver(DRobot *r) : Driver(r), robot(r) {}
    bool reversed = false;
    bool intakeOn = false;
    bool armUp = false;
    bool loaderUp = false;
    bool descoring = false;
    bool loader = true;
    enum ScoringStatus: uint8_t
    {
        SCORING_H,
        SCORING_M, 
        SCORING_L,
        OFF
    };
    ScoringStatus scoring = OFF;


    void doUpdate() override
    {
        int forward = (master.get_analog(ANALOG_LEFT_Y) / 127.0) * 200;
        int turn    = (master.get_analog(ANALOG_RIGHT_X) / 127.0) * 0.5 * 200;

        if(abs(forward) < 5)
            forward = 0;

        if(abs(turn) < 5)
            turn = 0;

        
        
        if(master.get_digital(DIGITAL_R1))
        {
            forward *= 0.3;
            turn *= 0.3;
        }

        if(master.get_digital_new_press(DIGITAL_B))
            reversed = !reversed;

        if(reversed)
            forward *= -1;

        robot->motorControl(forward + turn, forward - turn);

        if(master.get_digital_new_press(DIGITAL_X))
        {
            intakeOn = ! intakeOn;
            robot->intake(intakeOn);
        }

        if(master.get_digital_new_press(DIGITAL_UP))
        {
            if(scoring == SCORING_H)
            {
                robot->scorerOff();
                scoring = OFF;
            } 
            else
            {
                robot->scoreHigh();
                scoring = SCORING_H;
            }
        }
            
        if(master.get_digital_new_press(DIGITAL_RIGHT))
        {
            if(scoring == SCORING_M)
            {
                robot->scorerOff();
                scoring = OFF;
            } 
            else
            {
                robot->scoreMid();
                scoring = SCORING_M;
            }
        }
        
        if(master.get_digital_new_press(DIGITAL_DOWN))
        {
            if(scoring == SCORING_L)
            {
                robot->scorerOff();
                scoring = OFF;
            } 
            else
            {
                robot->scoreLow();
                scoring = SCORING_L;
            }
        }

        if(master.get_digital_new_press(DIGITAL_R2))
        {
            robot->scorerOff();
            scoring = OFF;
        }

        if(master.get_digital_new_press(DIGITAL_L1))
        {
            descoring = ! descoring;
            robot->descore(descoring);
        }

        if(master.get_digital_new_press(DIGITAL_L2))
        {
            loader = !loader;
            robot->loaderIntake(loader);
        }
    }
};
