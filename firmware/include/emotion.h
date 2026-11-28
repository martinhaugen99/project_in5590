// The seven states of the face (D009), shared by the behavior layer and the display
// (CLAUDE.md, "Display & emotions"). display::show_face() draws each one (D039). The order is also
// the number of the console command `face 0-6`.
#pragma once

#include <Arduino.h>

enum class Emotion : uint8_t { NEUTRAL, WORKING, HAPPY, SAD, SURPRISED, SCARED, ANGRY };
