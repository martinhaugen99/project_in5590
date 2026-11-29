// Serial command console over USB for the bench checks, the experiments, the dump cycle and
// `turn` (D023, D034, D041). Type `help` for the commands.
#pragma once

#include <Arduino.h>

namespace console {

// Prints the banner and the command list.
void begin();

// Reads console input without waiting, runs complete commands and prints the status stream.
// Call in every loop iteration.
void update(uint32_t now_ms);

}  // namespace console
