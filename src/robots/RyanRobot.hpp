#pragma once

#include "../AFRCS/DRobot.hpp"
#include "main.h"


class RyanRobot final: public DRobot
{

private:
    pros::MotorGroup intake;
    pros::Motor outtakeDoor;
    pros::Motor sorter; 
    pros::adi::DigitalOut loader;
    pros::adi::DigitalOut arm;
    pros::Optical color;
    bool intakeState = false;
    bool outtakeDoorOpen = false;
    bool loaderUp = false;
    bool armUp = false;
    bool sorterShakingOn = true;

    double outtakeOpenPos = -550;
    double outtakeClosePos = -310;
    double sorterClosedPos = -20;
    double sorterOpenPos = -100;
    double currentSorterPosition = sorterClosedPos;
    double sorterLastMoved = 0;
    double sorterShakeAmount = 10;

    enum class Team : uint8_t
    {
        RED,
        BLUE
    };

    Team team = Team::BLUE;

    double redThreshold = 25;
    double blueThreshold = 80;

    uint32_t sorterTimer = 0;
    uint32_t sorterDuration = 450;


    void colorSorting()
    {
        if(pros::millis() - sorterTimer < sorterDuration)
            return;

        double hue = color.get_hue();
        if(team == Team::RED)
        {
            if(hue > blueThreshold)
            {
                sorterTimer = pros::millis();
                sorter.move_absolute(sorterOpenPos, 600);
            }
            else
            {
                sorter.move_absolute(sorterClosedPos, 600);
            }
        }

        if(team == Team::BLUE)
        {
            if(hue < redThreshold)
            {
                sorterTimer = pros::millis();
                sorter.move_absolute(sorterOpenPos, 600);
            }
            else
            {
                sorter.move_absolute(sorterClosedPos, 600);
            }
        }
    }


public:
    RyanRobot() 
        : DRobot({-4, -5, -6} /*left*/, {1, 2, 3} /*right*/, 200 /*rpm*/, 13/*imu*/),
          intake({-20, -19, -15, -14}),  
          outtakeDoor(7),
          sorter(8),
          loader('A'),
          arm('B'),
          color(11)
    {}

    void doInitialize() override
    {
        outtakeDoor.move(20);
        sorter.move(20);
        pros::delay(2000);

        outtakeDoor.move(0);
        sorter.move(0);

        outtakeDoor.tare_position();
        sorter.tare_position();

        outtakeDoor.move_absolute(outtakeClosePos, 200);
        sorter.move_absolute(sorterClosedPos, 200);

        loader.set_value(true);
    }

    void doScoreHigh() override
    {
        doIntake(false);
        outtakeDoor.move_absolute(outtakeClosePos, 200);
        arm.set_value(true);
        intake.move(127);
        pros::delay(350);
        outtakeDoor.move_absolute(outtakeOpenPos, 200);
    }

    void doScoreMid() override
    {
        doIntake(false);
        outtakeDoor.move_absolute(outtakeClosePos, 200);
        arm.set_value(false);
        intake.move(127);
        pros::delay(350);
        outtakeDoor.move_absolute(outtakeOpenPos, 200);
    }

    void doScoreLow() override
    {
        doIntake(false);
        outtakeDoor.move_absolute(outtakeClosePos, 200);
        intake.move(-127);
    }

    void doScorerOff() override
    {
        outtakeDoor.move_absolute(outtakeClosePos, 200);
        intake.move(0);
    }

    void doIntake(bool on) override
    {
        doScorerOff();
        intake.move(on ? 127 : 0);
    }

    void doLoaderIntake(bool on) override
    {
        loader.set_value(on);
    }

    void doDescore(bool on) override
    {
        outtakeDoor.move_absolute(on? outtakeOpenPos: outtakeClosePos, 200);
    }

    void repeat() override
    {
        colorSorting();
    }

};