#pragma once
#include <vector>
#include <cstdio>
#include "main.h"
#include "Robot.hpp"
#include "Driver.hpp"
#include "StatusFrame.hpp"


class Auton final
{
    Robot *robot;
    Driver *driver;

public:
    Auton(Robot *r, Driver *d)
        : robot(r), driver(d) {}

    void recordFrame()
    {
        StatusFrame *frame = robot->getStatusFrame();
        path.push_back(*frame);
    }

    void record(int i)
    {
        i = abs(i);
        path.clear();
        pathNum = i;
        std::uint32_t now = pros::millis();

        pros::lcd::set_text(1, "Recording, Press 'POWER' to stop and save!");
        while(!master.get_digital_new_press(DIGITAL_POWER))
        {
            driver->update();
            recordFrame();
            pros::Task::delay_until(&now, 20);
        }

        if(save(i))
            pros::lcd::set_text(1, "path saved");
        else
            pros::lcd::set_text(1, "save failed: check SD card");

    }

    void replay(int i)
    {
        robot->initialize();
        i = abs(i);
        if(pathNum != i)
            load(i);
        
        std::uint32_t now = pros::millis();
        for (StatusFrame p : path)
        {
            robot->setStatus(&p);
            pros::Task::delay_until(&now, 20);
        }

        robot->scorerOff();
        robot->stopMotors();
    }


private:
    std::vector<StatusFrame> path;
    int pathNum = -1;

    void load(int i) 
    {
        path.clear();
        pathNum = -1;
        char fname[256];
        snprintf(fname, sizeof(fname), "/usd/path_%d", i);
        FILE* f = fopen(fname, "rb");
        if (!f)
        {
            pros::lcd::set_text(1, "no recording found on SD card");
            return;
        }

        fseek(f, 0, SEEK_END);
        size_t count = ftell(f) / sizeof(StatusFrame);
        rewind(f);

        path.resize(count);
        fread(path.data(), sizeof(StatusFrame), count, f);
        fclose(f);

        pathNum = i;
    }

    bool save(int i) 
    {
        char fname[256];
        snprintf(fname, sizeof(fname), "/usd/path_%d", i);
        FILE* f = fopen(fname, "wb");
        if (!f) return false;

        size_t written = fwrite(path.data(), sizeof(StatusFrame), path.size(), f);
        bool closed = fclose(f) == 0;
        return closed && written == path.size();
    }
};
