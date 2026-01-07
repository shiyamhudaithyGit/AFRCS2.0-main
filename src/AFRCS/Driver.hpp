#pragma once

#include "main.h"
#include "StatusFrame.hpp"
#include "Robot.hpp"

extern pros::Controller master;

class Driver 
{
public:
    Robot *r;
    Driver(Robot *r): r(r)
    {
        r->initialize();
    }

    virtual void update() final
    {
        r->repeat();
        doUpdate();
    }
    virtual ~Driver() = default;


protected:
    virtual void doUpdate() = 0;
};