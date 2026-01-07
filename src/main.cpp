#include "main.h"

#include "AFRCS/Auton.hpp"
#include "AFRCS/Driver.hpp"
#include "AFRCS/Robot.hpp"
#include "robots/RyanRobot.hpp"
#include "robots/BaraaRobot.hpp"
#include "robots/RyanXRobot.hpp"
#include "robots/AboodRobot.hpp"
#include "drivers/XDriver.hpp"
#include "drivers/XDriverFOC.hpp"
#include "drivers/TankDriver.hpp"

void disabled() {}

void competition_initialize() {}

pros::Controller master(pros::E_CONTROLLER_MASTER);
DRobot* robot;
Driver* driver;
Auton* auton;

void initialize() 
{
    pros::lcd::initialize();
    robot = new RyanRobot();
    driver = new TankDriver(robot);
    auton = new Auton(robot, driver);
}

void autonomous() 
{
    auton->replay(1);
}

void opcontrol() 
{
    // while(true)
    // {
    //     driver->update();
    //     pros::delay(20);
    // }

    while(true)
    {
        if(master.get_digital_new_press(DIGITAL_Y))
            auton->record(1);

        if(master.get_digital_new_press(DIGITAL_LEFT))
            auton->replay(1);
    }
    
}



