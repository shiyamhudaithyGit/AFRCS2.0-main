#pragma once
#include "../AFRCS/DRobot.hpp"

class BaraaRobot : public DRobot
{
    pros::MotorGroup intake;
    pros::MotorGroup scorer;
    pros::Optical color;
    pros::Motor sorter;

public:
    BaraaRobot() : DRobot({-1, -2, -3, -4}, {5, 6, 7, 8}, 200, 11), intake({-14, 10, -19}), scorer({-19}), color(13), sorter(11) {}

protected:
    void doInitialize() override
    {
        sorter.move(20);
        pros::delay(2000);

        sorter.move(0);

        sorter.tare_position();

        sorter.move_absolute(sorterClosedPos, 600);
    }

    void doScoreHigh() override
    {
        scorer.move_velocity(RPM);
    }

    void doScoreMid() override 
    {
        return;
    }
    void doScoreLow() override 
    {
        return;
    }
    void doScorerOff() override 
    {
        scorer.move_velocity(0);
    }
    void doIntake(bool on) override 
    {
        intake.move_velocity(on? 600: 0);
    }
    void doLoaderIntake(bool on) override 
    {
        return;
    }

    void doDescore(bool on) override
    {
        return;
    }

    void repeat() override
    {
        colorSorting();
    }


    enum class Team : uint8_t
    {
        RED,
        BLUE
    };

    Team team = Team::BLUE;

    double redThreshold = 25;
    double blueThreshold = 80;

    uint32_t sorterTimer = 500;
    uint32_t sorterDuration = 0;

    int sorterClosedPos = -140;
    int sorterOpenPos = -50;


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
};