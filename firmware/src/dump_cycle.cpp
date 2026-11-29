#include "dump_cycle.h"

#include "actuator.h"
#include "config.h"
#include "display.h"
#include "edge_approach.h"
#include "emotion.h"
#include "servos.h"
#include "tracks.h"

namespace {

using dump_cycle::Step;

Step step_ = Step::IDLE;
uint32_t step_ms_ = 0;     // start of the current step
int8_t turn_duty_ = 0;     // duty of tracks::turn(): positive turns left (D041)
int32_t turn_counts_ = 0;  // counts of both tracks together that end the turn

void enter(Step step, uint32_t now_ms) {
    step_ = step;
    step_ms_ = now_ms;
}

// Stops everything, prints the end line and draws the state. The actuator stops first, so
// tracks::stop() disarms the watchdog before the blocking draw (display.h, D024).
void finish(bool done, bool stopped) {
    const Step at = step_;
    actuator::stop();
    tracks::stop();
    if (at == Step::TURN) {
        tracks::reset_counts();  // a turn is no path to reverse along (D041)
    }
    step_ = done ? Step::DONE : Step::ABORTED;
    Serial.print(F("cycle,"));
    if (done) {
        Serial.println(F("done"));
    } else {
        Serial.print(stopped ? F("stopped,") : F("aborted,"));
        Serial.print(static_cast<int>(at));
        Serial.print(',');
        Serial.println(actuator::feedback_raw());
    }
    // A cycle that fails shows Sad (proposed in D030); `stop` or `en 0` shows Neutral, and so does
    // a completed turn (D041).
    Emotion face = Emotion::SAD;
    if (stopped || (done && at == Step::TURN)) {
        face = Emotion::NEUTRAL;
    } else if (done) {
        face = Emotion::HAPPY;
    }
    display::show_face(face);
}

// Turns in place until both tracks together have gone turn_counts_, so their mean has gone half
// of it. The tracks run in opposite directions, so the difference of the counts is that sum.
// Both tracks stop together.
void update_turn(uint32_t in_step_ms) {
    // abs() is a macro in the Arduino core (Arduino.h), so the counts are read once.
    const int32_t sum = tracks::counts(Side::RIGHT) - tracks::counts(Side::LEFT);
    if (abs(sum) >= turn_counts_) {
        finish(true, false);
    } else if (in_step_ms > config::TURN_MAX_MS ||
               tracks::turn(turn_duty_, config::TRACK_LEASE_MS) == 0) {
        finish(false, false);
    }
}

// The refusals shared by start() and turn(), each with its message.
bool may_start() {
    if (dump_cycle::active() || edge_approach::active()) {
        Serial.println(F("refused: a run is active, `stop` first"));
        return false;
    }
    if (!tracks::driver_enabled()) {
        Serial.println(F("refused: drivers off, `en 1` first"));
        return false;
    }
    return true;
}

// Moves the actuator toward `target_raw` with a lease, like the tracks in the edge approach.
// Returns true when the target is reached. Ends the cycle on a timeout or a refused command.
bool move_actuator(actuator::Motion motion, uint16_t target_raw, uint32_t in_step_ms) {
    const uint16_t raw = actuator::feedback_raw();
    const bool reached = motion == actuator::Motion::EXTEND ? raw >= target_raw : raw <= target_raw;
    if (reached) {
        actuator::stop();
        return true;
    }
    if (in_step_ms > config::ACT_MOVE_MAX_MS || actuator::jog(motion, config::ACT_LEASE_MS) == 0) {
        finish(false, false);
    }
    return false;
}

// Reverses both tracks along the path of the approach. The first refused reverse, when that
// track is back at the start of the path (safety::reverse_allowed()), stops both, so one track
// never has to turn the robot about the other, braked track (D037, D040).
void update_back_away(uint32_t in_step_ms) {
    if (in_step_ms > config::BACK_AWAY_MAX_MS) {
        finish(false, false);
        return;
    }
    for (size_t i = 0; i < 2; ++i) {
        if (tracks::run(static_cast<Side>(i), -config::BACK_AWAY_DUTY_PCT,
                        config::TRACK_LEASE_MS) == 0) {
            finish(true, false);  // stops both tracks
            return;
        }
    }
}

}  // namespace

namespace dump_cycle {

bool start() {
    if (!may_start()) {
        return false;
    }
    Serial.println(F("cycle,start"));
    servos::set_pulse_us(ServoId::BRUSH, config::BRUSH_DOWN_US);
    enter(Step::BRUSH_DOWN, millis());
    return true;
}

bool turn(int16_t degrees) {
    if (!may_start()) {
        return false;
    }
    Serial.println(F("cycle,turn"));
    tracks::stop();  // the draw below blocks the loop, so nothing may be moving
    display::show_face(Emotion::SURPRISED);
    tracks::reset_counts();
    turn_duty_ = degrees > 0 ? config::TURN_DUTY_PCT : -config::TURN_DUTY_PCT;
    // Both tracks together: 2 * |degrees| * TURN_COUNTS_PER_REV / 360. Unsigned math reuses the
    // helpers that Serial.print() already links (libgcc).
    turn_counts_ = static_cast<int32_t>(static_cast<uint32_t>(abs(degrees)) *
                                        config::TURN_COUNTS_PER_REV / 180u);
    enter(Step::TURN, millis());
    return true;
}

void abort() {
    if (!active()) {
        return;
    }
    edge_approach::abort();
    finish(false, true);
}

void update(uint32_t now_ms) {
    if (!active()) {
        return;
    }
    if (!tracks::driver_enabled()) {  // `en 0` or the motor watchdog
        edge_approach::abort();
        finish(false, true);
        return;
    }
    const uint32_t in_step_ms = now_ms - step_ms_;
    switch (step_) {
        case Step::BRUSH_DOWN:
            if (in_step_ms >= config::BRUSH_SETTLE_MS) {
                // start() prints its reason when it refuses, and blocks for the display draw.
                if (!edge_approach::start(config::APPROACH_DEFAULT_DUTY_PCT, false)) {
                    finish(false, false);
                    return;
                }
                enter(Step::APPROACH, millis());
            }
            break;
        case Step::APPROACH:
            if (edge_approach::active()) {
                break;
            }
            if (edge_approach::state() != edge_approach::State::DONE) {
                finish(false, false);
                return;
            }
            enter(Step::PUSH, now_ms);
            break;
        case Step::PUSH:
            if (move_actuator(actuator::Motion::EXTEND, config::ACT_PUSH_STOP_RAW, in_step_ms)) {
                enter(Step::HOLD, now_ms);
            }
            break;
        case Step::HOLD:
            if (in_step_ms >= config::PUSH_HOLD_MS) {
                enter(Step::RETRACT, now_ms);
            }
            break;
        case Step::RETRACT:
            if (move_actuator(actuator::Motion::RETRACT, config::ACT_RETRACT_STOP_RAW,
                              in_step_ms)) {
                servos::set_pulse_us(ServoId::BRUSH, config::BRUSH_UP_US);
                enter(Step::BRUSH_UP, now_ms);
            }
            break;
        case Step::BRUSH_UP:
            if (in_step_ms >= config::BRUSH_SETTLE_MS) {
                enter(Step::BACK_AWAY, now_ms);
            }
            break;
        case Step::BACK_AWAY:
            update_back_away(in_step_ms);
            break;
        case Step::TURN:
            update_turn(in_step_ms);
            break;
        default:
            break;
    }
}

bool active() {
    return step_ != Step::IDLE && step_ != Step::DONE && step_ != Step::ABORTED;
}

}  // namespace dump_cycle
