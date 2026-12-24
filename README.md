Below is an **updated README** that matches the current codebase and examples you provided.
It keeps the original intent/style but corrects outdated APIs, adds missing concepts, and reflects behavioral changes.

---

# AFRCS 2.0 (Updated)

## ⚠️ Do NOT modify code inside the `AFRCS/` directory

This framework follows the **Open/Closed Principle (OCP)**.
You should **extend** the system by adding new robots and drivers, not by editing the core library.

---

## Overview

**AFRCS** is a lightweight C++ framework for VEX (PROS) robots that simplifies:

* Drive control
* Scoring & intake mechanisms
* Driver control abstraction
* Autonomous recording & replay

The framework is built around **three core components**:

1. **Robot** – Hardware + mechanism logic
2. **Driver** – Controller → robot mapping
3. **Auton** – Autonomous recording & playback

---

## Folder Structure

```
AFRCS/
├── Robot.hpp          # Base robot abstraction
├── Driver.hpp         # Base driver abstraction
├── StatusFrame.hpp    # Snapshot of robot state
├── Auton.hpp          # Autonomous record & replay
├── drivers/
│   └── # Custom drivers go here
└── robots/
    └── # Custom robots go here
```

---

## Core Concepts

### StatusFrame

`StatusFrame` represents a **single moment** of robot state and is used for autonomous recording.

It stores:

* Left / right drive speeds
* Intake state
* Loader intake state
* Descore state
* Scoring state

```cpp
struct StatusFrame
{
    int8_t leftSpeed;
    int8_t rightSpeed;
    bool intake;
    bool loaderIntake;
    bool descore;
    ScoreStatus scorer;
};
```

---

## 1. Creating Your Robot

You must **inherit from `Robot`** and implement **all required virtual functions**.

### Required Responsibilities

* Motor & mechanism control
* Scoring logic
* Intake / loader / descore behavior
* Periodic logic via `repeat()`

### Example Robot

```cpp
#pragma once
#include "AFRCS/Robot.hpp"

class MyRobot : public Robot
{
private:
    pros::MotorGroup intake;
    pros::adi::DigitalOut loader;

public:
    MyRobot()
        : Robot({1, 2}, {3, 4}, 600),
          intake({5, 6}),
          loader('A')
    {}

    void initialize() override
    {
        // Runs once when driver is created
    }

    void repeat() override
    {
        // Runs every driver update (use for sensors, automation, etc.)
    }

protected:
    void doScoreHigh() override {}
    void doScoreMid() override {}
    void doScoreLow() override {}
    void doScorerOff() override {}

    void doIntake(bool on) override
    {
        intake.move(on ? 127 : 0);
    }

    void doLoaderIntake(bool on) override
    {
        loader.set_value(on);
    }

    void doDescore(bool on) override {}
};
```

### Important Notes

* **Never call `doX()` functions directly**
* Always use public methods like:

  * `scoreHigh()`
  * `intake(true)`
  * `descore(false)`
* These methods update the `StatusFrame` automatically

---

## 2. Creating Your Driver

Drivers map **controller input → robot actions**.

### IMPORTANT

* `update()` is **final** and cannot be overridden
* You must override **`doUpdate()`**
* `Robot::repeat()` is automatically called every cycle

### Example Driver

```cpp
#pragma once
#include "AFRCS/Driver.hpp"

class MyDriver : public Driver
{
public:
    MyDriver(Robot *r) : Driver(r) {}

protected:
    void doUpdate() override
    {
        int forward = master.get_analog(ANALOG_LEFT_Y);
        int turn    = master.get_analog(ANALOG_RIGHT_X);

        robot->motorControl(forward - turn, forward + turn);

        if (master.get_digital_new_press(DIGITAL_UP))
            robot->scoreHigh();
        else if (master.get_digital_new_press(DIGITAL_DOWN))
            robot->scoreLow();
        else if (master.get_digital_new_press(DIGITAL_L2))
            robot->scorerOff();
    }
};
```

### Driver Lifecycle

Each loop:

1. `robot->repeat()` is called
2. `doUpdate()` is executed

---

## 3. Autonomous Recording & Replay

The `Auton` system records **StatusFrame snapshots** at 20ms intervals and saves them to disk.

### Setup

```cpp
Auton auton(&myRobot, &myDriver);
```

### Recording

```cpp
auton.record(1); // Records path ID 1
```

* Driver controls the robot normally
* Press **POWER** to stop and save
* Data is saved to: `path_1`

### Replay

```cpp
auton.replay(1);
```

During replay:

* Drive motors are restored
* Scoring actions are re-applied
* Intake, loader, and descore states are restored
* Runs at the same 20ms timing as recording

At the end:

* Scorer is turned off
* Drive motors stop automatically

---

## Scoring System

### ScoreStatus Enum

```cpp
enum class ScoreStatus : uint8_t
{
    NONE = 0,
    SCORE_LOW,
    SCORE_MID,
    SCORE_HIGH,
    OFF
};
```

### Automatic State Tracking

Calling any scoring function:

```cpp
robot->scoreHigh();
```

Will:

1. Update `StatusFrame.scorer`
2. Call your robot’s `doScoreHigh()`

---

## Quick Templates

### Robot Template

```cpp
class MyRobot : public Robot
{
public:
    MyRobot() : Robot({/* left */}, {/* right */}, /* RPM */) {}

    void initialize() override {}
    void repeat() override {}

protected:
    void doScoreHigh() override {}
    void doScoreMid() override {}
    void doScoreLow() override {}
    void doScorerOff() override {}
    void doIntake(bool on) override {}
    void doLoaderIntake(bool on) override {}
    void doDescore(bool on) override {}
};
```

### Driver Template

```cpp
class MyDriver : public Driver
{
public:
    MyDriver(Robot *r) : Driver(r) {}

protected:
    void doUpdate() override
    {
        // Controller → robot mapping
    }
};
```

---

## Project history

Developed on a teammate's GitHub account; this repo was published later as a single commit.

Recordings are saved to the V5 microSD card, so a card must be inserted to record or replay.
