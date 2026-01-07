#pragma once

#include "../AFRCS/XRobot.hpp"

class RyanXRobot final : public XRobot
{
public:
    RyanXRobot()
    : XRobot(
        {1, -2}, {9, -10}, {11, -12}, {19, -20}, 600, 5)
    {}

    void doInitialize()
    {
        return;
    }

    void doIntake(bool on) override
    {
        return;
    }

    void doScoreHigh() override
    {
        return;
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
        return;
    }

    virtual void doLoaderIntake(bool on)
    {
        return;
    }

    virtual void doDescore(bool on)
    {
        return;
    }

    virtual void repeat()
    {
        return;
    }
};
