#include "display.h"

#include <Adafruit_ILI9341.h>
#include <SPI.h>

#include "config.h"
#include "pins.h"

namespace {

// Hardware SPI on the default pins (ICSP header). RESET is tied to 3V3, so rst = -1 and
// Adafruit_ILI9341::begin() sends a software reset.
Adafruit_ILI9341 tft_(pins::TFT_CS, pins::TFT_DC, -1);

// One face per state (D039): eyes and mouth are characters of the built-in 5 x 7 font
// (glcdfont.c in Adafruit GFX), drawn large in one color. 0xEF is the CP437 glyph for an arch
// (a frown), which needs cp437(true) in begin().
struct Face {
    char eyes[4];  // three characters
    char mouth;
    uint16_t color;  // RGB565
};

// Light blue (90, 160, 255) for Sad: the library's ILI9341_BLUE (0, 0, 255) is dark on black.
constexpr uint16_t LIGHT_BLUE = 0x5D1F;

// In the order of Emotion (emotion.h), which is also the number of the console command `face`.
const Face FACES[] PROGMEM = {
    {"O O", '-', ILI9341_WHITE},    // 0 Neutral
    {"= =", 'o', ILI9341_GREEN},    // 1 Working
    {"^ ^", 'U', ILI9341_YELLOW},   // 2 Happy
    {"T T", '\xEF', LIGHT_BLUE},    // 3 Sad
    {"O O", 'O', ILI9341_ORANGE},   // 4 Surprised
    {"> <", '~', ILI9341_MAGENTA},  // 5 Scared
    {"\\ /", '\xEF', ILI9341_RED},  // 6 Angry
};
static_assert(sizeof(FACES) / sizeof(FACES[0]) == static_cast<uint8_t>(Emotion::ANGRY) + 1,
              "one face per state");

// Layout on the 320 x 240 canvas (D031). Each character takes 6 x 8 font pixels: a 5 x 7 glyph
// and one column and one row of space (Adafruit_GFX.cpp, drawChar()). At text size 12, a glyph is
// 60 x 84 screen pixels, and the next character starts 72 pixels to the right. Chosen: eyes in
// the upper half and the mouth below them, both centered.
constexpr uint8_t FACE_TEXT_SIZE = 12;
constexpr int16_t CANVAS_WIDTH = 320;
constexpr int16_t GLYPH_WIDTH = 5 * FACE_TEXT_SIZE;
constexpr int16_t CELL_WIDTH = 6 * FACE_TEXT_SIZE;
constexpr int16_t EYES_X = (CANVAS_WIDTH - (2 * CELL_WIDTH + GLYPH_WIDTH)) / 2;
constexpr int16_t EYES_Y = 16;
constexpr int16_t MOUTH_X = (CANVAS_WIDTH - GLYPH_WIDTH) / 2;
constexpr int16_t MOUTH_Y = 128;

}  // namespace

namespace display {

void begin() {
    tft_.begin();
    tft_.setRotation(config::DISPLAY_ROTATION);
    tft_.cp437(true);  // the real CP437 glyphs above 175, such as 0xEF in FACES
}

void show_text(const char* text) {
    tft_.fillScreen(ILI9341_BLACK);
    tft_.setTextColor(ILI9341_WHITE);
    tft_.setTextSize(3);
    tft_.setCursor(10, 10);
    tft_.print(text);
}

void show_face(Emotion state) {
    Face face;
    memcpy_P(&face, &FACES[static_cast<uint8_t>(state)], sizeof(face));
    tft_.fillScreen(ILI9341_BLACK);
    tft_.setTextColor(face.color);
    tft_.setTextSize(FACE_TEXT_SIZE);
    tft_.setCursor(EYES_X, EYES_Y);
    tft_.print(face.eyes);
    tft_.setCursor(MOUTH_X, MOUTH_Y);
    tft_.write(static_cast<uint8_t>(face.mouth));
}

}  // namespace display
