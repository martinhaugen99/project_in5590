// Named constants for the firmware. Each value states its source: a datasheet, the installed
// core or library, a measurement on the robot, or a chosen limit. The step 2 values are
// explained in D023 and checked in docs/experiments/001-edge-calibration.md, and the dump cycle
// values in D034.
#pragma once

#include <Arduino.h>

namespace config {

// --- Serial console --------------------------------------------------------------------------
// The Leonardo console is USB CDC, which ignores the baud rate. The value matches
// monitor_speed in platformio.ini.
constexpr uint32_t CONSOLE_BAUD = 115200;
// Longest command line. Chosen: the longest command is about 30 characters.
constexpr uint8_t CONSOLE_LINE_MAX = 48;
// Period of the CSV status lines for `stream on`. Chosen: 10 lines per second.
constexpr uint32_t STREAM_PERIOD_MS = 100;

// --- Bring-up safety limits (chosen, not measured) ------------------------------------------
// Longest run of one track command, such as `drive`.
constexpr uint32_t TRACK_MAX_RUN_MS = 3000;
// Longest run of one `act` command: about 5 mm at the no-load speed of 10 mm/s of the
// PQ12 100:1 (PQ12 datasheet). The PQ12-P has no limit switches, so jog in short steps.
constexpr uint32_t ACT_MAX_JOG_MS = 500;

// --- Track PWM ---------------------------------------------------------------------------------
// analogWrite() takes 0..255 (Arduino AVR core, wiring_analog.c). Timer0 (D11) runs fast PWM
// with prescaler 64, 16 MHz / 64 / 256 = 977 Hz. tracks::begin() switches Timer4 (D6) from
// phase and frequency correct to fast PWM, so both tracks run at about 977 Hz (ATmega32U4
// datasheet 7766J, Table 15-18; OCR4C resets to 0xFF, section 15.12).
constexpr uint8_t MOTOR_PWM_MAX = 255;

// --- Servos ----------------------------------------------------------------------------------
// The Servo library sends a 20 ms frame (Servo.h, REFRESH_INTERVAL). Each servo is clamped to
// its own signal range (D028).
// Brush arm, DFRobot SER0006: 500-2500 us, neutral 1500 us (DFRobot product page).
constexpr uint16_t BRUSH_SERVO_MIN_US = 500;
constexpr uint16_t BRUSH_SERVO_MAX_US = 2500;
// Bucket arms, Parallax Standard Servo #900-00005: 0.75-2.25 ms high pulse every 20 ms, center
// 1.5 ms (Parallax datasheet v2.2).
constexpr uint16_t BUCKET_SERVO_MIN_US = 750;
constexpr uint16_t BUCKET_SERVO_MAX_US = 2250;

// --- Display ---------------------------------------------------------------------------------
// The head holds the display turned, so the text must be rotated 90° clockwise (D009). In
// Adafruit ILI9341 1.7.0, setRotation() takes 0-3, and rotations 1 and 3 give a canvas of
// 320 x 240 pixels (Adafruit_ILI9341.cpp). The library does not say which way each step turns,
// so 1 is a first guess: set 3 if the text is upside down on the robot (D031).
constexpr uint8_t DISPLAY_ROTATION = 1;

// --- Motor and actuator direction -------------------------------------------------------------
// Checked on the bench on 2026-11-22 (README.md, bench checklist): `drive L 30 500` and
// `drive R 30 500` move each track forward. Flip a flag if a part is rewired.
constexpr bool LEFT_MOTOR_REVERSED = false;
constexpr bool RIGHT_MOTOR_REVERSED = true;
constexpr bool ACT_EXTEND_ON_IN1 = true;

// --- Edge sensors (VL53L4CD) ----------------------------------------------------------------
// 7-bit I2C addresses. A sensor answers at 0x29 after it boots (DS13812 Rev 8, section 3, gives
// the 8-bit form 0x52). Each sensor gets its own address at start-up through its XSHUT pin.
constexpr uint8_t TOF_DEFAULT_ADDRESS = 0x29;
constexpr uint8_t TOF_LEFT_ADDRESS = 0x2A;
constexpr uint8_t TOF_RIGHT_ADDRESS = 0x2B;
// I2C standard mode (D026). The bus has little noise margin: the 3.3 V pull-ups are below the
// 0.7 VCC = 3.5 V that the ATmega32U4 needs for a high (7766J, Table 29-4). 100 kHz gives the
// slowest edges and the longest bit times on the long sensor wires. A poll of both sensors then
// takes about 1 ms, and up to about 5 ms when both have a new result.
constexpr uint32_t I2C_CLOCK_HZ = 100000;
// Longest wait for one I2C transfer. The longest transfer in edge_sensors.cpp is a 4-byte write:
// 7 bytes of 9 bits, about 0.65 ms at 100 kHz. Chosen: 5 ms, so a tick with a failed transfer
// on both sensors stays well below the motor watchdog (WATCHDOG_MS).
constexpr uint32_t I2C_TIMEOUT_US = 5000;
// A sensor counts as faulted after this many failed polls in a row (D026). One failed poll keeps
// the last reading and tries again in the next tick, and EDGE_STALE_MS still stops a track whose
// reading gets old. Chosen: 3 polls, 15 ms.
constexpr uint8_t TOF_FAULT_AFTER = 3;
// A faulted sensor is restarted at most this often, and only while nothing moves (D026).
// Chosen: a restart blocks the loop for the start-up of the sensor.
constexpr uint32_t TOF_RETRY_MS = 1000;
// The sensor boots in at most 1.2 ms after XSHUT rises (DS13812 Rev 8, section 2.7).
// Chosen: 2 ms.
constexpr uint32_t TOF_BOOT_MS = 2;
// Longest wait for each step of the start-up: the boot, the VHV calibration and the first
// result. 1000 polls of 1 ms each, the same limit as the wait loops in VL53L4CD_SensorInit() and
// VL53L4CD_StartRanging() (vl53l4cd_api.cpp, STM32duino VL53L4CD 1.0.5).
constexpr uint16_t TOF_START_WAIT_MS = 1000;
// VL53L4CD_SetRangeTiming() accepts 10-200 ms, and its default is 50 ms (vl53l4cd_api.cpp).
// Tuned in step 2 for the edge reflex.
constexpr uint32_t TOF_TIMING_BUDGET_MS = 50;
static_assert(TOF_TIMING_BUDGET_MS >= 10 && TOF_TIMING_BUDGET_MS <= 200,
              "timing budget outside 10-200 ms");
// How often the main loop asks each sensor for new data. Chosen: 10 polls per timing budget.
constexpr uint32_t TOF_POLL_PERIOD_MS = 5;

// --- Step 2: edge gate and edge approach (D023) ----------------------------------------------
// Period of the control tick in main.cpp: edge sensors, edge approach, track gate. Chosen to
// match TOF_POLL_PERIOD_MS.
constexpr uint32_t LOOP_PERIOD_MS = 5;
// A sensor sees the table when its distance is at most this value with range status 0.
// Raised from 75 to 100 mm in D035. Experiment 001 with the brush down at 1270 us: at most 71 mm
// (left) and 67 mm (right) on the table (runs 5 and 7), and at least 156 mm past the edge
// (run 6). The brush-up readings do not limit it, since forward needs the brush down (D034).
// Anything in view less than about 30 mm below the table top counts as table.
constexpr uint16_t EDGE_TABLE_MAX_MM = 100;
// A reading older than this counts as "no table". Chosen: three timing budgets.
constexpr uint32_t EDGE_STALE_MS = 3 * TOF_TIMING_BUDGET_MS;
// Speed cap for every track command. Raised from 70 to 100 % in D033: experiment 001 left gaps of
// 70-75 mm in front of the tracks at 70 % (2026-11-27). Experiment 002 tests 80, 90 and 100 % in
// that order, and stops raising the duty once a track gap falls below 30 mm.
constexpr int8_t TRACK_MAX_DUTY_PCT = 100;
// Default duty of `start` and of `approach` without a duty: 72 %, chosen in experiment 002 (D033).
// The brush stopped at a mean of 17 mm before the edge (range 13-21 mm), and the track gaps
// stayed at 60 mm or more. The slowest duty that moves the robot reliably is 50 % (2026-11-22).
constexpr int8_t APPROACH_DEFAULT_DUTY_PCT = 72;
// The edge approach renews each track command with this run time in every tick, so a track
// stops by itself when the approach stops renewing it. Chosen: 10 ticks.
constexpr uint32_t TRACK_LEASE_MS = 50;
// Longest edge approach, from the start of the tracks. Chosen: the GIF lasts at most 10 s.
constexpr uint32_t APPROACH_MAX_MS = 8000;
// Longest square-up turn after the first track has stopped. Chosen: ends a stalled turn.
constexpr uint32_t SQUARE_MAX_MS = 3000;
// Motor watchdog (D024): Timer0 cycles (1.024 ms each) without a kick before the interrupt turns
// the drivers off. Chosen: 10 control ticks, about 51 ms.
constexpr uint8_t WATCHDOG_MS = 50;

// --- Step 4: dump cycle (D034) -----------------------------------------------------------------
// Brush servo pulses, measured on 2026-11-28 after the brush was moved on the servo horn: the
// brush rests on the table at 1270 us and is clear of it at 1450 us. Forward driving needs the
// brush at BRUSH_DOWN_US (safety::forward_allowed()).
constexpr uint16_t BRUSH_DOWN_US = 1270;
constexpr uint16_t BRUSH_UP_US = 1450;
static_assert(BRUSH_DOWN_US >= BRUSH_SERVO_MIN_US && BRUSH_UP_US <= BRUSH_SERVO_MAX_US,
              "brush pulses outside the servo range");
// Wait after a brush command before the next step. Chosen: the SER0006 speed is not measured.
constexpr uint32_t BRUSH_SETTLE_MS = 500;
// Actuator feedback (raw ADC) at the ends, measured on 2026-11-28: 29 fully retracted and 1023
// fully extended. Jogs of 300 ms moved it about 150 raw each, so a full stroke takes about 2.1 s,
// about 10 mm/s over the 20 mm stroke (PQ12 datasheet).
constexpr uint16_t ACT_RETRACTED_RAW = 29;
constexpr uint16_t ACT_EXTENDED_RAW = 1023;
// The push stops at this reading, about 0.5 mm before the end (about 50 raw per mm), so the
// actuator does not drive into its end stop: the PQ12-P has no limit switches. Chosen.
constexpr uint16_t ACT_PUSH_STOP_RAW = 1000;
// The retract stops at ACT_RETRACT_STOP_RAW, about 0.4 mm from the retracted end (chosen). The
// tracks stay locked while the feedback is above ACT_BRUSH_BACK_MAX_RAW, the brush interlock
// (safety.h). That limit is 100 raw since D038, about 1.4 mm out: with the actuator still, the
// feedback read 40-47 raw, with spikes to 65-66 raw while the tracks drove (D037).
constexpr uint16_t ACT_RETRACT_STOP_RAW = 50;
constexpr uint16_t ACT_BRUSH_BACK_MAX_RAW = 100;
static_assert(ACT_RETRACTED_RAW < ACT_RETRACT_STOP_RAW &&
                  ACT_RETRACT_STOP_RAW < ACT_BRUSH_BACK_MAX_RAW &&
                  ACT_BRUSH_BACK_MAX_RAW < ACT_PUSH_STOP_RAW &&
                  ACT_PUSH_STOP_RAW < ACT_EXTENDED_RAW,
              "actuator limits out of order");
// The cycle renews each actuator command with this run time in every tick, so the actuator stops
// by itself when the cycle stops renewing it. Chosen: 10 ticks, like TRACK_LEASE_MS.
constexpr uint32_t ACT_LEASE_MS = 50;
// Longest push or retract. Chosen: the measured full stroke takes about 2.1 s.
constexpr uint32_t ACT_MOVE_MAX_MS = 3000;
// How long the brush stays pushed out over the edge. Chosen, for the demo.
constexpr uint32_t PUSH_HOLD_MS = 1000;
// Back away: both tracks reverse at this duty, and both stop when the first is back at the start
// of the approach (safety::reverse_allowed(), D037, D040). The brush is up during the back-away.
// At 50 %, one track could not turn the robot about the other (D036). Martin (2026-11-28): 60 %
// reverses reliably with the brush up, but not with it down. Raised to 70 % for more margin over
// the longer path (Martin, 2026-11-29, D042).
constexpr int8_t BACK_AWAY_DUTY_PCT = 70;
// Longest back-away (D040). The approach drives at most APPROACH_MAX_MS, at up to about 230
// counts/s at 72 % (226 counts in 993 ms, experiment 002), so at most about 1,840 counts. The
// slowest back-away measured is 100 counts in 0.8 s at 60 % (D037), so the whole path takes at
// most about 14.7 s. At 70 % it is faster.
constexpr uint32_t BACK_AWAY_MAX_MS = 15000;

// --- Turn in place (D041) ----------------------------------------------------------------------
// Duty of both tracks in `turn`. 80 % at first (D041). In the first `turn 360` (2026-11-29), the
// forward track nearly stopped for 0.8 s, so raised to 90 % (D042).
constexpr int8_t TURN_DUTY_PCT = 90;
// Encoder counts per track (the mean of both) for a full turn, from experiment 004
// (docs/experiments/004-turn-calibration.md). The first estimate of 1,020 (pi * 220 mm track
// center distance / about 0.68 mm per count, D041) turned the robot about 300 degrees at 80 %, so
// 1,224 (D042). That turned it about 340 degrees at 90 %, so 1224 * 360 / 340 = 1,296, which
// turned it 360 degrees within a couple of degrees (run 3, by eye, lab table).
constexpr uint16_t TURN_COUNTS_PER_REV = 1296;
// Longest turn (D042). The first `turn 360` took 9.0 s for 2,040 counts of both tracks together
// at 80 %, about 227 counts/s, so 2 * 1,224 counts would take about 10.8 s, and 1.5 times that is
// 16.2 s. At 90 %, the rate was about 393 counts/s (experiment 004), so 2 * 1,296 counts take
// about 6.6 s.
constexpr uint32_t TURN_MAX_MS = 17000;

}  // namespace config
