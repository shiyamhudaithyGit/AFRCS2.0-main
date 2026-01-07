#pragma once
#include "main.h"

enum class ScoreStatus : uint8_t
{
    NONE = 0,
    SCORE_LOW,
    SCORE_MID,
    SCORE_HIGH,
    OFF
};

struct StatusFrame
{
    int16_t fl; // left front
    int16_t fr; // right front
    int16_t bl; // left back
    int16_t br; // right back
    bool intake;
    bool loaderIntake;
    bool descore;
    ScoreStatus scorer;
};