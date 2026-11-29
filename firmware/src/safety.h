// Safety checks of the low level (D023). The track, arm-servo and actuator modules ask these
// checks before they apply a command, so no caller can get around them, the console included.
#pragma once

#include <Arduino.h>

#include "tracks.h"

namespace safety {

// True when the sensor is running and its last reading is at most config::EDGE_STALE_MS old.
bool sensor_live(Side side);

// True when the sensor is live, its range status is 0 and the distance is at most
// config::EDGE_TABLE_MAX_MM. Every other case counts as "no table".
bool sees_table(Side side);

// True when the track may drive forward: its sensor sees the table, the brush servo is at
// config::BRUSH_DOWN_US (with the brush up, the right sensor cannot tell the table from the edge,
// experiment 001), the arm servo (BUCKET) gets no pulses (D031), the actuator is still, and the
// brush is back: the actuator feedback is at most config::ACT_BRUSH_BACK_MAX_RAW (D034).
bool forward_allowed(Side side);

// True when the track may reverse: its encoder count is above 0, and the same interlocks as
// forward hold, except the brush position and the edge sensor (there are no rear sensors). The
// edge approach resets the counts when it starts driving, so the robot reverses only along the
// path it has just driven, and never farther than the encoders measured (CLAUDE.md, D034).
bool reverse_allowed(Side side);

// True when both tracks may turn the robot in place (tracks::turn(), D041): the arm servo gets no
// pulses, the actuator is still and the brush is back. The edge sensors, the brush position and
// the reverse rule are not checked: Martin starts a turn only with the robot on the table, where
// it stays on the table at every angle.
bool turn_allowed();

// True when the arm servo (BUCKET) may get pulses: both tracks are stopped. The arms carry no
// bucket, so the edge sensors are not checked (D030, D031). The name stays (D030).
bool bucket_may_move();

// True when the actuator may move: both tracks are stopped.
bool actuator_may_move();

// Motor watchdog (D024). A Timer0 compare-B interrupt runs about once per millisecond. When no
// kick has come for config::WATCHDOG_MS while a track or the actuator is commanded, the interrupt
// pulls MOTOR_ENABLE low, so both L293D chips turn off and the motors coast to a stop, even when
// the main loop hangs. Call begin_watchdog() once in setup(), after tracks::begin().
void begin_watchdog();

// Resets the watchdog, and arms it only while a track or the actuator is commanded. The control
// tick and every track and actuator command call it.
void kick_watchdog();

// True once after the watchdog has turned the drivers off. The caller then stops the modules and
// disables the drivers, so their state matches the pin.
bool take_watchdog_trip();

}  // namespace safety
