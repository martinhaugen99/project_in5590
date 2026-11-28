// Dump cycle (D034), started with `start` on the console (D031). High level: lower the brush,
// run the edge approach at the tuned duty (D033), push the brush over the edge with the
// actuator, pull it back, raise the brush and back away. It only sends commands, and the
// low-level checks in safety.h still apply: the edge gate, the brush interlock and the rule that
// the robot reverses only along the path it has just driven.
#pragma once

#include <Arduino.h>

namespace dump_cycle {

// The steps, in order. The number of a step is printed when a cycle ends early.
enum class Step : uint8_t {
    IDLE,
    BRUSH_DOWN,  // 1: brush servo to config::BRUSH_DOWN_US, then wait for it to settle
    APPROACH,    // 2: edge approach at config::APPROACH_DEFAULT_DUTY_PCT
    PUSH,        // 3: extend until the feedback reaches config::ACT_PUSH_STOP_RAW
    HOLD,        // 4: keep the brush out for config::PUSH_HOLD_MS
    RETRACT,     // 5: retract until the feedback falls to config::ACT_RETRACT_STOP_RAW
    BRUSH_UP,    // 6: brush servo to config::BRUSH_UP_US, then wait for it to settle
    BACK_AWAY,   // 7: reverse both tracks until the first has gone config::BACK_AWAY_COUNTS
    DONE,
    ABORTED,
};

// Starts a cycle. Refused when a cycle or an approach is running, or the drivers are off.
// Prints `cycle,start`.
bool start();

// Stops the tracks and the actuator and ends an active cycle as stopped. Does nothing when no
// cycle is active.
void abort();

// Runs the cycle. Call in every loop tick, after edge_approach::update() and before
// tracks::update(). At the end it prints `cycle,done`, or `cycle,aborted,<step>,<act_raw>` or
// `cycle,stopped,<step>,<act_raw>`, and draws Happy, Sad or Neutral.
void update(uint32_t now_ms);

bool active();

}  // namespace dump_cycle
