#pragma once
#include <algorithm>
#include "main.h"
#include "StatusFrame.hpp"


extern pros::Controller master;


class Robot
{

public:
    const int RPM;

    Robot(int rpm, int imuP)
    :RPM(rpm), imu(imuP)
    {}


    virtual void initialize() final
    {
        while(imu.is_calibrating());
        doInitialize();
    }

    StatusFrame* getStatusFrame()
    {
        return &status;
    }

    virtual void setStatus(StatusFrame* sf) final
    {
        doSetMotorStatus(sf);

        switch(sf->scorer)
        {
            case ScoreStatus::SCORE_HIGH: scoreHigh();   break;
            case ScoreStatus::SCORE_MID:  scoreMid();    break;
            case ScoreStatus::SCORE_LOW:  scoreLow();    break;
            case ScoreStatus::OFF:        scorerOff();   break;
            case ScoreStatus::NONE:       scorerOff();   break;
        }

        descore(sf->descore);
        intake(sf->intake);
        loaderIntake(sf->loaderIntake);
    }

    virtual void scoreHigh() final
    {
        status.scorer = ScoreStatus::SCORE_HIGH;
        doScoreHigh();
    }

    virtual void scoreMid() final
    {
        status.scorer = ScoreStatus::SCORE_MID;
        doScoreMid();
    }

    virtual void scoreLow() final
    {
        status.scorer = ScoreStatus::SCORE_LOW;
        doScoreLow();
    }

    virtual void scorerOff() final
    {
        status.scorer = ScoreStatus::OFF;
        doScorerOff();
    }

    virtual void intake(bool on) final
    {
        status.intake = on;
        doIntake(on);
    }

    virtual void loaderIntake(bool on) final
    {
        status.loaderIntake = on;
        doLoaderIntake(on);
    }

    virtual void descore(bool on) final
    {
        status.descore = on;
        doDescore(on);
    }

    virtual double getHeading() final
    {
        return imu.get_heading();
    }

    virtual void repeat() =  0;
    virtual void stopMotors() = 0;

    virtual ~Robot() = default;

protected:
    // inheritors MUST implement these
    virtual void doSetMotorStatus(StatusFrame *sf)   = 0;
    virtual void doScoreHigh()  = 0;
    virtual void doScoreMid()   = 0;
    virtual void doScoreLow()   = 0;
    virtual void doScorerOff()  = 0;
    virtual void doInitialize() = 0;
    virtual void doIntake(bool on)       = 0;
    virtual void doLoaderIntake(bool on) = 0;
    virtual void doDescore(bool on)      = 0;

protected:
    StatusFrame status{};
    pros::IMU imu;
};