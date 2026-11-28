// The face display: 2.8" ILI9341 SPI TFT, 240 x 320 pixels (D009). The head holds it turned, so
// begin() rotates the drawing by config::DISPLAY_ROTATION, which gives a canvas of 320 x 240
// pixels (D031). It shows one face per state (emotion.h), drawn as large characters of the
// built-in font, with one color per state (D039).
//
// Drawing blocks the loop: a full screen is 240 x 320 x 16 bits, at most 8 MHz SPI, so at least
// 154 ms (D020). Draw only while nothing moves.
#pragma once

#include <Arduino.h>

#include "emotion.h"

namespace display {

// Starts the hardware SPI on the ICSP header, initializes the display with a software reset,
// since its RESET pin is tied high, and sets the rotation. The display cannot be read back (MISO is
// not connected), so success is checked by eye.
void begin();

// Clears the screen and shows `text` in large letters. Used for the boot screen.
void show_text(const char* text);

// Clears the screen and draws the face of `state`: two eyes and a mouth (D039).
void show_face(Emotion state);

}  // namespace display
