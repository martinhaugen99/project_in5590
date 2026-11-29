# M.A.T.S

M.A.T.S (Mechanized Assistant for Tabletop Sanitation) is a small animatronic robot on tracks that cleans a desk, built for IN5590 (Rapid Prototyping of Robotic Systems) at UiO. It pushes debris with a brush to the table edge and over it. A face on a display shows what it is doing and what it needs, and it must never drive off the table. This repository holds the CAD, electronics, firmware, host-side tools and documentation.

## Results

The demo build (tag `demo-2026-11-30`) runs a full dump cycle on `start`, backs away to where it started, and turns in place on `turn <deg>`. The changes since Project part 1 and 2 are listed in [`CHANGELOG.md`](CHANGELOG.md).

### The dump cycle

<img src="docs/figures/dump_cycle.gif" width="480" alt="M.A.T.S on a lab table runs one dump cycle: it drives to the table edge, pushes the brush over the edge, pulls it back and backs away, while the face changes from Neutral to Working to Happy.">

*One dump cycle at real speed (10.5 s). After `start`, the face changes from Neutral to Working. The robot lowers the brush, drives to the edge at 72 % and squares up, pushes the brush over the edge with the linear actuator, holds it for 1 s and pulls it back. Then it raises the brush, backs away along its own path and shows Happy (D034, D040).*

<img src="docs/figures/dump_cycle_push.png" width="480" alt="Close-up of M.A.T.S at the table edge with the brush pushed out over the edge and the Working face on the display.">

*The brush pushed out over the table edge, 4.5 s into the cycle.*

### Optimization: where the brush stops

<img src="docs/figures/002_brush_stop.png" width="720" alt="Two panels against the approach duty from 50 to 90 percent. Top: the brush stops closer to the edge as the duty rises, from a mean of 37 mm before the edge at 50 percent to 5.6 mm at 90 percent; the mean at 72 percent, 17.0 mm, lies in the 16 to 18 mm target band. Bottom: the smaller track gap falls from about 87 mm to about 54 mm, and stays above 50 mm in every run.">

- **Target:** the brush stops 16–18 mm before the edge, so that the 20 mm push of the actuator moves it just past the edge. Both track gaps must stay above 0 (D033).
- **Result:** 72 % was chosen. The brush stops on average 17.0 mm before the edge, with single runs from 13 to 21 mm, and the smaller track gap is at least 60 mm ([experiment 002](docs/experiments/002-brush-overshoot.md)).
- **The tracks stay on the table:** the smallest gap in all 30 runs is 52 mm, at 90 %.
- **The plot** is made from the raw data in `data/` with `uv run python -m mats.figures`. The numbers per duty are in the Result table of experiment 002.

### Back-away and turn

- **Back-away:** the robot reverses until the first track is back where the approach started (D040, D042).
- **Turn:** `turn 360` turns the robot 360° within a couple of degrees, and `turn 90` and `turn -90` within 10°, judged by eye on the lab table ([experiment 004](docs/experiments/004-turn-calibration.md), D041, D042).
- **More than one line:** in `start`, `turn 90`, `start`, the robot cleaned both parts of the table without being moved by hand.

### Safety and faces

- **Safety checks on the demo build:** the watchdog, the refused reverse, the brush interlock, the loose USB cable and the cut-off switch, also during a turn. All passed on 2026-11-29 (see the [test ladder](#test-ladder)).
- **Faces:** seven static faces, one color per state. See [Faces](#faces-d039) for each face and when it is shown.

## Future work

The demo build meets the Must goals for the dump cycle and edge safety, but not every goal of the Part 1 plan ([Deliverable 1](docs/261024_deliverable-1_draft-v7.md), Section 2). [`CHANGELOG.md`](CHANGELOG.md) gives the status of each Part 1 goal. A board with more memory comes first, since most of the other items need flash that the Leonardo does not have.

### A board with more memory

- **Why:** the firmware uses 28,638 of 28,672 bytes of flash, so 34 bytes are left (D041). Faces drawn from shapes did not fit (D039), and the IMU was dropped because the Leonardo has no free serial input (D020). D4 is damaged, and the bootloader drives the left XSHUT on D13 up to 5 V (D029). The 5 V logic also needs resistor dividers for the display and leaves little noise margin on the I2C bus of the 3.3 V edge sensors (D020, D026).
- **What it allows:** animated faces, the IMU, a stall check, the reactions and autonomous cleaning (below).
- **Candidates,** to compare in a decision entry before anything is requested from the faculty. The values are from the official product pages:
  - [Arduino Nano ESP32](https://docs.arduino.cc/hardware/nano-esp32/): course equipment. A u-blox NORA-W106 module with an ESP32-S3, 16 MB of flash, Wi-Fi and Bluetooth, and 3.3 V logic (D004). It was replaced because it had too few pins (D020), so it needs an I/O expander or a leaner pin map.
  - [Arduino UNO Q](https://docs.arduino.cc/hardware/uno-q/): course equipment. An STM32U585 microcontroller (Arm Cortex-M33 at up to 160 MHz, 2 MB of flash, 786 kB of SRAM) for the control loop, and a Qualcomm Dragonwing QRB2210 (quad-core Arm Cortex-A53 at 2.0 GHz) that runs Debian Linux and could also run the camera.
  - [Arduino Mega 2560 Rev3](https://docs.arduino.cc/hardware/mega-2560/): an ATmega2560 at 16 MHz, with 54 digital I/O pins (15 with PWM), 16 analog inputs and 4 hardware UARTs, so the IMU gets its own serial port. It is in the same AVR family as the Leonardo, so the firmware port is the smallest, but the logic levels must be checked against the 3.3 V parts. It is not in the lab (D026).
- **Order:** the new pin map goes on the wiring sheets first (D015), then `pins.h` and the firmware port, as in D020.

### Bucket and arms (Part 1 goals 1 and 4)

- **The buzz:** the arm servo buzzes at every pulse, also without the arms (D032). Take it out of gear and send pulses. If it is quiet, look at the gears and the rod. If it still buzzes, replace it.
- **More torque at the rod:** neither servo could lift the bucket (D028, D030), and the 20:10 gears give the rod at most half of the servo torque (D019). Options: a stronger servo, a lighter bucket, a counterweight behind the arm pivot (Deliverable 1, risk table), or a body with room for a larger rod gear. Measure the stall current: the BEC budget allows at most 2.68 A for this servo (D028).
- **Arm limits and animations:** run [experiment 003](docs/experiments/003-arm-limits.md), then add the arm poses and animations of D030.
- **The bucket:** then the Part 1 tests: reach past the edge, an upright bucket, removable with one hand, and no tipping with a full bucket. The push starts only when both edge sensors see the bucket (D008).

### Collection rate (Part 1 goal 6)

The original optimization task: the share of a weighed amount of spread debris that is collected, at least 80 % by mass after tuning (D003, D022). Without the bucket it needs a new measure (D030), for example the debris mass that lands in a catch below the edge divided by the mass spread. The catch must sit more than about 30 mm below the table top, or the edge sensors read it as table (D035). Tune the approach duty, the push length and the brush height (Deliverable 1, Section 3).

### Faces and reactions (Part 1 goals 5 and 8)

- **Animations:** the Part 1 plan asks for animations with anticipation and slow in and slow out (Deliverable 1, Inspiration). A full-screen draw blocks the loop for at least 154 ms on the Leonardo (D020), so draw only the parts that change, in small pieces between control ticks.
- **Recognition test:** at least 10 people outside the group name each state from a list of the seven (D009). `face 0-6` in a random order works for it today (D039).
- **Reactions:** Angry when a track is driven but its encoder shows no motion, Scared when the reflex stops the robot at an edge it did not plan to approach, and Surprised when the robot is picked up (with an IMU, D010).

### Safety and robustness (Part 1 goal 2)

- **Stall check:** stop a track whose encoder shows no motion while it is driven. It was planned to protect the driver chips (D006), but the firmware has none, so a stalled track makes the robot pivot about it (D040, D041).
- **Sensor restarts:** both edge sensors restart during the retract and at the start of a turn (D034, D042). Fit the hardware of D026: C1–C4 and R4–R9 (drawn on sheet 02, not fitted), a 0.1 µF capacitor at each track motor, a bulk capacitor, twisted sensor cables and one ground point. Then run the scope test of D026, and add an I2C level shifter if the restarts remain (D026, option 3).
- **XSHUT on D13:** a Schottky diode, so the bootloader cannot drive the left sensor to 5 V (D029). A new board removes the problem.
- **Edge sensors with the brush up:** with the brush up, the right sensor cannot tell the table from the edge (experiment 001), so `turn` checks no edge (D041). Sensor mounts that do not move with the brush arm would let the turn keep the edge gate.
- **Part 1 tests that were not run:** approaches at 45° and on three tables, 10 of 10 per speed; stopping distance versus speed; 10 dump cycles in a row.
- **Tipping check in CAD** with weighed masses. [`docs/cad_parameters.md`](docs/cad_parameters.md) has no masses yet.

### Driving and autonomous cleaning (Part 1 goals 3 and 7)

- **Track speed control:** the tracks run at a fixed duty without feedback, and in a turn the left track counted 1.1–1.7 times as much as the right (D042). Speed control from the encoders would make both tracks equal, and would help the 1 m test along a taped line, which was not run.
- **Autonomous cleaning:** repeat the dump cycle, the back-away and a turn along different edges, for 5 minutes on each of three tables with no fall. It needs the stall check and a turn that checks its corners (above).
- **A tighter brush stop:** at 72 % the brush stops 13–21 mm before the edge, against the 16–18 mm target (experiment 002). Each sensor gives a new reading every 50 ms, about 5 mm of travel. The sensor accepts 10–200 ms (`TOF_TIMING_BUDGET_MS` in `firmware/include/config.h`), so a shorter budget may narrow the spread. Run experiment 002 again after the change.
- **Mechanics:** the brush arm still tilts a little when it is raised (`CHANGELOG.md`), and the CAD model still holds the Nano ESP32 and the IMU ([`cad/README.md`](cad/README.md)).

### Camera (Part 1 goal 9, Could)

A Raspberry Pi 5 with a Raspberry Pi camera to find dirty spots (D004, `bom.csv` item 21). Two processors then need the protocol rules in `CLAUDE.md`: framed messages with a checksum, a `HELLO` message with the protocol version, and one shared message definition with a host-side test. With an UNO Q, the camera code could run on its Linux side instead of a second board.

### Tools and traceability

- **Experiment logger:** experiments 001, 002 and 004 have no recorded git commit. A host-side command that saves the console stream together with the commit and the dirty flag, through the Hydra entry point in `src/mats/experiment.py`, would make every run traceable (D002).
- **Host tests for the firmware logic:** the edge gate, the interlocks and the cycle steps with `pio test` on the laptop, as planned in D013.
- **Without the cable:** a wireless console and a battery. The lease and the motor watchdog must still stop the motors when the link drops, and the battery rules in `CLAUDE.md` ("Safety") apply.

## Repository layout

```
project_in5590/
├── cad/                # SolidWorks source (structure and lock workflow: cad/README.md)
├── configs/            # Hydra configs for experiments
├── data/               # Raw experiment data: CSV files and console logs
├── docs/               # Deliverables, decisions, experiment reports, figures
├── electronics/        # WireViz wiring sheets, schematic and datasheets
├── firmware/           # Robot firmware for the Arduino Leonardo (PlatformIO, C++)
├── print/              # STL files and print settings for the printed parts
├── src/mats/           # Host-side Python package (experiments, analysis, tools)
├── tests/              # Host-side tests (pytest)
├── bom.csv             # Bill of materials
├── CHANGELOG.md        # Changes since Project part 1 and 2
├── pyproject.toml      # Python project, dependencies and tool settings
├── uv.lock             # Exact versions of every Python package (committed)
├── .python-version     # Python version used by uv (3.13)
├── .pre-commit-config.yaml
└── CLAUDE.md           # Project rules for coding agents
```

The other folders in the layout of `CLAUDE.md`, such as `software/` for the camera, are added when they are needed.

The software that runs the robot is the firmware in `firmware/`, written in C++. It runs on an Arduino Leonardo (D020). The Python package in `src/mats/` only holds host-side tools for experiments on the laptop.

## Setup

1. Install [uv](https://docs.astral.sh/uv/getting-started/installation/) once. It is the only tool installed outside the project.
2. From the repository root:

   ```bash
   git lfs install --local     # Git LFS hooks for the SolidWorks files (cad/README.md)
   uv sync                     # creates .venv/ with the exact versions in uv.lock
   uv run pre-commit install   # runs the checks below on every git commit
   ```

uv downloads Python 3.13 if it is not on your machine. Do not use `pip install` or activate the environment by hand. `uv run <command>` always runs inside the project environment and syncs it first.

## Daily commands

```bash
uv run ruff format .               # format code
uv run ruff check --fix .          # lint and sort imports
uv run mypy                        # type check (strict)
uv run pytest -q                   # run tests
uv run pre-commit run --all-files  # run every hook on all tracked files
uv run python -m mats.figures      # redraw the result plot from data/
```

## Adding dependencies

```bash
uv add <package>          # needed by the code
uv add --dev <package>    # only needed for development (tools, tests)
```

Both commands update `pyproject.toml` and `uv.lock`. Commit both files together. After pulling changes from the other team member, run `uv sync`.

## Firmware

The firmware runs on the Arduino Leonardo (D020) and is built with [PlatformIO](https://docs.platformio.org/), which `uv sync` installs into the project environment (D013). The pins and every wire are drawn in the WireViz sheets in `electronics/wiring/` (D015), and `firmware/include/pins.h` must match them. Render a sheet with `uv run wireviz -f s electronics/wiring/<sheet>.yml`, which needs Graphviz (`brew install graphviz`). `electronics/wiring/Project_wiring-diagram.svg` is an overview drawn in draw.io. It is not the source of truth, and on 2026-11-26 it differs from the sheets (for example in the XSHUT pins), so wire from the sheets.

**Step 2: edge gate and edge approach (D023).** A serial console tests each part on its own and starts the edge approach for the optimization task (D025). The edge gate is always on: a track drives forward only while the edge sensor ahead of it sees the table. Reverse was refused until D034. A motor watchdog in a timer interrupt turns the drivers off if the control loop stalls for about 51 ms while anything moves (D024). An edge sensor that fails three polls in a row is faulted, which stops its track, and the firmware restarts it while nothing moves (D026). Step 4 added the rest of the dump cycle (push the debris over the edge, pull the brush back, back away, D034).

**Step 3 (D031):**
- **No buttons:** the robot has none. `start` on the console is the start trigger, and `stop` and the cut-off switch stop it.
- **Arms:** removed for the demo, and the arm servo is unplugged from J11. It buzzes at every pulse (D032). `servo bucket` is still in the firmware: do not use it.
- **Display:** rotated for the head with `DISPLAY_ROTATION` in `firmware/include/config.h` (value 1, checked on the robot on 2026-11-28).

**Step 4 (current): the dump cycle (D034).** `start` runs the whole cycle: brush down (1270 µs), edge approach at 72 %, push the brush over the edge, hold 1 s, pull it back, brush up (1450 µs), back away at 70 % until the first track is back at the start of the approach (D040, D042). It prints `cycle,done` and shows Happy. A failed cycle prints `cycle,aborted,<step>,<act_raw>` and shows Sad; `stop`, `en 0` or the watchdog print `cycle,stopped,<step>,<act_raw>` and show Neutral. The steps are numbered 1 brush down, 2 approach, 3 push, 4 hold, 5 retract, 6 brush up, 7 back away. Three low-level interlocks came with it:
- **Brush down:** forward only while the brush servo is at 1270 µs.
- **Brush back:** the tracks are locked, in both directions, while `act_raw` is above 100 (D038, the brush is not fully back) or the actuator moves.
- **Reverse along the driven path:** reverse only while the track's encoder count is above 0. The approach resets the counts when it starts, so the robot never backs up farther than it has just driven.

**Turn in place (D041).** `turn <deg>` turns the robot in place, so it can clean the next line from the same spot: positive turns left (counter-clockwise seen from above), negative right, −360..360. It shows Surprised while it turns and Neutral at `cycle,done`. Both tracks run at 90 % in opposite directions until their mean count reaches the angle (`TURN_COUNTS_PER_REV`, 1,296 counts per full turn, experiment 004). The turn checks no edge, no brush position and no reverse rule: send it only with the robot on the table, clear of every edge at every angle. It keeps the brush interlock (actuator still and back, arm servo off), the speed cap, the lease and the watchdog. It ends like a cycle, with step 8: `cycle,aborted,8,...` and Sad after 15 s or a refused turn, `cycle,stopped,8,...` and Neutral after `stop`, `en 0` or the watchdog. The counts are reset at the end, so no reverse follows a turn.

### Before the first flash

- **Checked on 2026-11-27:** everything is connected, and Martin has checked the voltages.
- **Uploads and reset (D029):** upload, and press reset, only with the 12 V adapter connected. The bootloader drives D13, the left XSHUT, up to 5 V for up to 8 s, and the sensor must have power then. Avoid the reset button.
- **Edge-sensor supply:** set the LM2596 to 3.3 V and measure its output before the edge sensors are connected. It was set above 5.2 V for the motors, and more than 3.6 V destroys the sensors (D021).
- **Servo supply:** measure 5.2 V at the BEC output before the servos are connected (D014).
- **Power order:** plug in the laptop USB first and the 12 V adapter second. Unplug the adapter first (D021). The edge sensors get their power from the 12 V adapter, so they fail to start if it comes in after the boot. The firmware then retries them once per second, and prints `tof L recovered` and `tof R recovered` when they run (D026).
- **Open checks from D020:** measure about 2.2 kΩ from VDD to SDA and to SCL on both sensor boards (power off), and test the display and the sensors for damage if they were ever powered while wired straight to the Leonardo.

### Build, flash and connect

Run from the repository root:

```bash
uv sync                                    # installs PlatformIO and clang-format
uv run pio run -d firmware                 # build (the first build downloads the AVR toolchain to ~/.platformio)
uv run pio run -d firmware -t upload       # flash over USB (hardware action)
uv run pio device monitor -d firmware      # open the serial console (Ctrl+C to quit)
```

The upload opens the USB port at 1200 baud, which restarts the Leonardo into its bootloader, and then waits for the bootloader port to appear (PlatformIO board `leonardo`). Close the serial monitor before uploading.

There is one build (`env:leonardo`). The bench build of D027 was removed in D031.

The build prints the flash and RAM use. The limits are 28,672 bytes of flash and 2,560 bytes of RAM (D020), and the firmware uses 28,638 and 864 bytes (D041). Flash is the tight one: only 34 bytes are left. The display libraries take about 8.6 KB and the console about 5.1 KB (D026). Keep float math out of the firmware (track duty is an integer percent), and wrap console strings in `F()` so they stay in flash.

Format the C++ code with `uv run clang-format -i firmware/src/*.cpp firmware/src/*.h firmware/include/*.h`. The pre-commit hook does this on every commit.

### Console commands

| Command | What it does |
|---|---|
| `help` | List the commands |
| `stream on` / `stream off` | CSV status lines every 100 ms, for logging. The last three columns are `table_l`, `table_r` (1 = the sensor sees the table) and `run` (approach state: 0 idle, 1 starting, 2 driving, 3 squaring, 4 done, 5 aborted) |
| `en 1` / `en 0` | Enable or disable both L293D chips (tracks and actuator share the enable pin). `en 0` also ends a dump cycle, a turn or an approach run |
| `stop` | End a dump cycle or an approach run, stop the tracks and the actuator, and disable the drivers. The servos keep their pulses |
| `start` | Run the dump cycle (D034), the start trigger (D031). Needs `en 1`. Prints `cycle,start` and one `cycle,...` line at the end |
| `approach [duty]` | Edge approach at 1–100 % (default 72 %, experiment 002): both tracks drive forward, and each stops for good when its sensor stops seeing the table. Prints one `result` line at the end (below) |
| `turn <deg>` | Turn in place, −360..360 and not 0, positive to the left (D041). Needs `en 1`. No edge check: only with the robot on the table, clear of every edge. Prints `cycle,turn` and one `cycle,...` line at the end |
| `drive L\|R\|B <duty> <ms>` | Run the left, right or both tracks for at most 3000 ms. The duty is capped at 100 % (D033). Forward is refused while the sensor ahead of the track does not see the table, or the brush is not at 1270 µs. Reverse only while the track's encoder count is above 0. Both directions are refused while the actuator moves or `act_raw` is above 100 (D034, D038) |
| `enc reset` | Zero the encoder counts |
| `tof` | Distance and range status of both edge sensors (status 0 = valid), and `table` or `NO TABLE`. Then `err` (failed polls and start-ups since the reset), `code` (the last error, see below) and `rec` (recoveries). `FAULT` means the sensor did not start or failed three polls in a row. The firmware restarts it while nothing moves |
| `servo brush\|bucket <us>` / `servo brush\|bucket off` | Send a pulse, or stop the pulses. The pulse is clamped to 500–2500 µs for the brush (SER0006) and 750–2250 µs for the bucket (Parallax Standard Servo, D028). Do not use `bucket`: the arms are removed and the arm servo is unplugged (D032). The firmware still refuses it while a track runs, and locks the tracks while it gets pulses (D031) |
| `act extend\|retract <ms>` | Jog the linear actuator at full speed for at most 500 ms. Refused while a track runs. The tracks are locked while it moves, and until `act_raw` is back at 100 or below (D034, D038). Retracted reads 29, extended 1023 |
| `face 0-6` | Draw the face of one state (below, D039). Refused while a cycle or an approach runs. It blocks the loop while it draws, so the watchdog stops a track that `drive` moves |

### Faces (D039)

The display draws one face per state: two eyes and a mouth as large characters of the built-in font, in one color per state. The table is `FACES` in `firmware/src/display.cpp`. The boot screen shows "M.A.T.S".

| Command | State | Eyes | Mouth | Color | Shown by the firmware |
|---|---|---|---|---|---|
| `face 0` | Neutral | `O O` | `-` | white | after `stop`, `en 0` or the watchdog during a cycle, a turn or an approach, and at the end of a `turn` |
| `face 1` | Working | `= =` | `o` | green | from the start of an approach, also inside a cycle |
| `face 2` | Happy | `^ ^` | `U` | yellow | at `cycle,done`, or `result,done` of a plain `approach` |
| `face 3` | Sad | `T T` | `∩` | light blue | when a cycle fails (`cycle,aborted`) |
| `face 4` | Surprised | `O O` | `O` | orange | during a `turn` (D041) |
| `face 5` | Scared | `> <` | `~` | magenta | when a plain `approach` ends without `done` |
| `face 6` | Angry | `\ /` | `∩` | red | only with `face 6` |

How they look, rendered from the font (each font pixel is 12 × 12 screen pixels, and the colors are left out):

```
face 0 Neutral      face 1 Working      face 2 Happy        face 3 Sad
▄▀▀▀▄       ▄▀▀▀▄                        ▄▀▄         ▄▀▄    █▀█▀█       █▀█▀█
█   █       █   █   ▀▀▀▀▀       ▀▀▀▀▀   ▀   ▀       ▀   ▀     █           █
█   █       █   █   ▀▀▀▀▀       ▀▀▀▀▀                         █           █
 ▀▀▀         ▀▀▀                                              ▀           ▀
                                              █   █               ▄▀▀▀▄
      ▄▄▄▄▄               ▄▀▀▀▄               █   █               █   █
                          █   █               █   █               █   █
                           ▀▀▀                 ▀▀▀                ▀   ▀
face 4 Surprised    face 5 Scared       face 6 Angry
▄▀▀▀▄       ▄▀▀▀▄    ▀▄            ▄▀   ▄               ▄
█   █       █   █      ▀▄        ▄▀      ▀▄           ▄▀
█   █       █   █     ▄▀          ▀▄       ▀▄       ▄▀
 ▀▀▀         ▀▀▀     ▀              ▀
      ▄▀▀▀▄               ▄▀▄ ▄               ▄▀▀▀▄
      █   █                  ▀                █   █
      █   █                                   █   █
       ▀▀▀                                    ▀   ▀
```

**Check after a flash:** `face 0` to `face 6`, each readable in the head, then one `start` cycle that shows Working, then Happy. Passed on 2026-11-28 (D039).

**Edge-sensor faults (D026).** When a sensor faults, the console prints one line, such as `tof L fault: code 2, own addr no, 0x29 yes`. When it runs again, it prints `tof L recovered`.
- **`code`:** the last error.
  - 2: no device answered at the address
  - 3: a data byte was not acknowledged
  - 4: other bus error
  - 5: timeout
  - 6: a read came back short
  - 7: wrong model ID at start-up
  - 8: a start-up wait ran out
- **`own addr yes`:** the sensor still answered at its own address, so the bus had a glitch.
- **`own addr no, 0x29 yes`:** the sensor reset itself and is back at its default address, after a glitch on XSHUT or on its 3.3 V supply.
- **`no` and `no`:** the sensor is off the bus: no power, a loose wire, or a bus held low.

### Bench checklist

Do these in order, with the tracks off the ground and a hand near the cut-off switch:

1. **Wiring:** check the wiring against sheets 01–03, especially the display dividers (R10–R17), the XSHUT wires (D13 to the left sensor, D5 to the right sensor, D029) and the 3.3 V rail of the edge sensors. With power on and the sensors running, measure XSHUT at J7: it should be close to 3.3 V (D029).
2. **Boot:** flash and open the console. `edge sensors` must report `ok`, and the display must show "M.A.T.S", readable in the head. If the text is upside down, set `DISPLAY_ROTATION` to 3 in `firmware/include/config.h` and flash again (D031).
3. **Motors stay off through reset:** with 12 V on, press reset. `MOTOR_ENABLE` (D12) must stay low during reset and boot (multimeter), and the actuator must not move. The pins float during reset, and R2 holds the line low (D020).
4. **Encoders:** turn each track by hand with `stream on`. The counts must not change, since an encoder counts only while its track has a command (D036). In step 5, each count must rise while its track drives forward.
5. **Directions:** put a surface about 50 mm under both sensors, so the edge gate allows forward motion. Then `en 1`, and `drive L 30 500` must move the left track forward, and `drive R 30 500` the right track. `act extend 300` must extend the actuator. If one moves the wrong way, flip `LEFT_MOTOR_REVERSED`, `RIGHT_MOTOR_REVERSED` or `ACT_EXTEND_ON_IN1` in `firmware/include/config.h`. The track directions were checked on 2026-11-22.
6. **Values measured on 2026-11-22** (D023): the slowest reliable duty, 50 %. The sensor values of that day came from the old sensor mounts.
   **Measured on 2026-11-27, with the new sensor mounts** (experiment 001, Part A):
   - `tof` with the brush down: 60–67 mm on the table, and at least 597 mm past the edge (run 3, 10 s streams).
   - From CAD: 92.44 mm from each sensor point to the front of its track.
   - Brush servo: 1500 µs put the brush on the table (down), and 1700 µs lifted it off (up). The brush was moved on the servo horn on 2026-11-28: now 1270 µs is down and 1450 µs is up (D034).
   - With the brush up, the right sensor reads 84–170 mm both on the table and past the edge, so it cannot tell them apart. At the 100 mm threshold (D035), some of these count as table, so the firmware allows forward driving only with the brush servo at 1270 µs (D034).

   **Measured on 2026-11-28** (D034): actuator feedback 29 raw fully retracted and 1023 fully extended, about 150 raw per 300 ms jog, so about 2.1 s for the full 20 mm stroke. `start` at 72 % stops the brush about 17 mm before the edge.

   **Dump cycle, first runs (2026-11-28, D034):** three cycles ended with `cycle,done`. The push took the brush just past the edge on most runs. After the back-away of 100 counts, each track front was about 135 mm from the edge. The brush settle time of 500 ms worked.

   **Spot check with the brush at 1270 µs (2026-11-28, experiment 001 run 4):** left 64–72 mm, right 60–67 mm, but 4 of 148 right lines read "no table" (511 mm, or status 6) while standing still. After new sensor cables (run 5): left 66–71 mm, right 60–66 mm, and no bad lines in 176. D035 raised the threshold from 75 to 100 mm for more margin on the table. All three D035 checks passed after flashing: past the edge, with a free view to the floor, the readings are at least 156 mm (right); on the table, at most 70 mm; and five `start` cycles stopped the brush 16–18 mm before the edge. During the retract, both sensors restart and the encoder counts rise while the tracks are stopped (D034). The restarts are accepted for the demo. D036 stops the counting while a track is stopped. After flashing it, the counts stayed the same during the push, the hold and the retract. In that cycle, the back-away aborted: the right track stalled at −50 % after the left had stopped (D036). Since D037, both tracks stop when the first has gone back 100 counts, and the back-away runs at 60 %. 60 % is not reliable for reverse with the brush down. Three cycles after flashing D037 ended with `cycle,done`, with both tracks stopping together. The actuator feedback spiked to 65–66 raw twice while the tracks drove, above the 60 raw of the brush interlock (D037). D038 raised that limit to 100 raw, and the cycle after flashing it ended with `cycle,done`. The arm limits (experiment 003) are cancelled (D032).

### Test ladder

Each step needs the one before it to pass. Keep a hand at the cut-off switch, the arm servo unplugged (D032), and the actuator fully retracted (`act_raw` at most 100, D038). Send `servo brush 1270` first: forward needs the brush down (D034).

1. **Bench, tracks off the ground**, with a board about 50 mm under both sensors (`tof` shows `table` on both sides):
   - `en 1`, then `drive B 50 500`. Both tracks must stop after 500 ms, and the console must still answer. This failed before D024.
   - `drive B 50 2000`, and pull the board away from one sensor. That track must stop at once, and the other keep running.
   - **Sensor faults (D026):** `stream on`, then `drive B 50 2000` ten times. Note every `tof ... fault` line and the `err` counts in `tof`. Each fault must stop its track and be followed by `tof ... recovered` within about 1 s after the tracks stop.
   - Pull the SDA wire of one sensor during `drive B 50 2000`. Its track must stop, and a fault line must print. Plug it back in: the console must print `recovered`.
   - Boot with the 12 V adapter unplugged, then plug it in. Both sensors must print `recovered` within about 1 s.
   - **Watchdog:** `drive B 30 3000`, then at once `face 0`. The draw blocks the loop, so the console must print `watchdog: loop stalled, drivers off` and both tracks must stop. `en 1` to go on.
   - **USB:** unplug the USB cable during `drive B 30 3000`. Both tracks must stop: R2 holds MOTOR_ENABLE low, so both L293D chips turn off. The input pull-downs R4–R9 on sheet 02 are not fitted on the robot (D026).
   - **Cut-off switch:** flip it during `drive B 30 3000`. Everything that moves must stop.
   - **Reverse (D034):** `enc reset`, then `drive L -30 500` must be refused. Then `drive L 30 1000`, then `drive L -30 3000`: the track must stop when its count in `stream` is back at 0.
   - **Brush interlocks (D034):** `servo brush 1450`, then `drive B 30 500` must be refused. `servo brush 1270` again. `act extend 300`: `drive B 30 500` must be refused until `act retract` brings `act_raw` to 100 or below.
   - **Dump cycle (D034):** `start`, then pull the board away from both sensors after the brush is down. The console must print `result,done,...`. The actuator must extend to about 1000 raw, hold, retract to about 50, the brush must lift, the tracks must reverse until the first count in `stream` is back at 0 (D040), and the console must print `cycle,done`. Run it again and send `stop` during the push: it must print `cycle,stopped,3,...` and the actuator must stop.
   - **Turn (D041):** with `stream on`, `turn 90`: the face shows Surprised, the left track reverses and the right drives forward, and both stop at about 324 counts each (90 × 1,296 / 360, experiment 004), with `cycle,done` and Neutral. `turn -90` turns the other way. `stop` during `turn 360` must print `cycle,stopped,8,...`. Unplugging the USB and flipping the cut-off switch during `turn 360` must stop both tracks. `act extend 300`, then `turn 90`, must print `cycle,aborted,8,...` and show Sad, with no track moving; retract afterwards. After a turn, `drive L -30 500` must be refused. `turn 0`, `turn 400` and `turn x` print the usage line.
   - `approach`, then pull the board away from one side and then the other. Each track must stop on its own side, and the console must print `result,done,...`.
2. **Floor:** `approach` with no edge in reach. The tracks must stop after 8 s with `result,timeout,...`. Check that `stop` ends a run at once. `turn 90` and `turn -90` must turn in place without a track stalling; raise `TURN_DUTY_PCT` if one stalls (D041).
3. **Table with a catch below the edge:** drive straight at the edge with `approach 50`, then 60 and 70. Measure the gap between each track front and the edge (experiment 001, [`docs/experiments/001-edge-calibration.md`](docs/experiments/001-edge-calibration.md)). Do not go faster than a duty that leaves a clear gap.
4. **Bare table:** approach runs at each duty for the optimization (experiment 002, D025, [`docs/experiments/002-brush-overshoot.md`](docs/experiments/002-brush-overshoot.md)). Measure with a ruler where the brush stops relative to the edge, and the gap in front of each track. The target is the brush 16–18 mm before the edge (D033). The cap is 100 % since D033: test 80, 90 and 100 % in that order, and stop raising the duty once a track gap falls below 30 mm.
5. **Turn calibration (D041),** in the middle of a table like the demo one: `stream on`, `turn 360` against tape marks. Measure the angle θ it turned and the time it took. Set `TURN_COUNTS_PER_REV` to its current value × 360 / θ, and `TURN_MAX_MS` to at least 1.5 times the time a full turn takes at the new count, then flash again. The runs and the chosen value (1,296 counts) are in experiment 004, [`docs/experiments/004-turn-calibration.md`](docs/experiments/004-turn-calibration.md). Pass: `turn 90`, `turn -90` and `turn 360` within about ±10°.

**Safety checks on the demo firmware** (2026-11-29, the firmware of commit `387522f`, run by Martin): the watchdog, reverse, brush interlock, USB and cut-off switch checks of step 1 all passed. The turn checks of step 1 passed too: `stop`, the USB and the cut-off switch during `turn 360`, the brush interlock (`act extend 300`, then `turn 90`), and the refused reverse after a turn. The same safety checks passed on 2026-11-28 on the firmware of `8b0b2e9`.

### Demo procedure (2026-11-30)

The robot runs the build tagged `demo-2026-11-30`, the firmware of `387522f` (D040–D042). Do not flash on demo day. If a flash is needed, connect the 12 V adapter first (D029). If the new build fails, `demo-2026-11-30-fallback` is the previous demo build (firmware of `8b0b2e9`): it has no `turn`, and it backs away only 100 counts at 60 %.

1. **Before power:** the arm servo is unplugged from J11 (D032), and the actuator is fully retracted.
2. **Power up:** laptop USB first, then the 12 V adapter (D021). A power-on starts the sketch at once, so the bootloader does not drive D13 (D029). Avoid the reset button.
3. **Console:** `uv run pio device monitor -d firmware`. The display shows "M.A.T.S". `tof` must show both sensors without `FAULT`. If one is faulted, wait about 1 s for `recovered`.
4. **Check the demo table:** `servo brush 1270`, then `tof` with the robot on the table. Both sides must show `table`, at about 70 mm or less. Then hold the robot with both sensors past the edge: both must show `NO TABLE`, above 100 mm or with a status other than 0. A catch below the edge must sit more than about 30 mm below the table top (D035).
5. **Run a cycle:** place the robot at the start mark, about 20 cm from the edge and square to it. Send `en 1`, then `start`, with a hand at the cut-off switch. The face shows Working, then Happy at `cycle,done`. The back-away brings the robot back to about the start mark (D040).
6. **Run more cycles:** `start` again from where the robot stopped, or `turn <deg>` first (positive turns left) to aim at the next line (D041). The face shows Surprised while it turns and Neutral at `cycle,done`. The turn checks no edge: before each turn, check that the farthest corner of the robot (brush bracket included) stays on the table at every angle around the robot's center. The duty of 72 % was tuned from about 20 cm before the edge (experiment 002).
7. **Show the faces by hand:** `face 0` to `face 6` (see Faces above). Angry (`face 6`) has no trigger in the firmware.
8. **If something goes wrong:**
   - `stop` or the cut-off switch stops everything, and the face shows Neutral.
   - `cycle,aborted,...` shows Sad. Check `tof`, then `start` again. A sensor that is still restarting makes the approach refuse to start, so wait about 1 s.
   - `watchdog: loop stalled, drivers off`: send `en 1` to go on.
9. **Power down:** `stop`, then unplug the 12 V adapter first and the USB second (D021).

The result line is `result,<outcome>,<duty_pct>,<first_side>,<t_first_ms>,<t_total_ms>,<enc_l>,<enc_r>`:
- **outcome:** `done`, `timeout`, `square_timeout`, `sensor` (a sensor stopped delivering readings), `interlock`, or `stopped` (`stop` or `en 0`).
- **first_side:** `L` or `R` for the track that stopped first, `B` if both stopped in the same tick, `-` if no track reached the edge (for example on a timeout).
- **Times:** from the start of the tracks, until the first track stopped and until the end.
- **Encoder counts:** for the run.

## Running experiments (Hydra)

Experiments are configured with [Hydra](https://hydra.cc/docs/1.3/intro/). The example entry point is `src/mats/experiment.py`, with its config in `configs/experiment.yaml`.

```bash
uv run mats-experiment                                      # default config
uv run mats-experiment name=stopping_distance notes="first try"
uv run mats-experiment --multirun notes=a,b                 # one run per value
```

Each run gets its own folder, `outputs/<name>/<date>_<time>/` (or `multirun/<name>/<date>_<time>/<job>/`), containing:

| File | Content |
|---|---|
| `.hydra/config.yaml` | The full config used for the run |
| `.hydra/overrides.yaml` | The command-line overrides |
| `git.yaml` | Git commit and whether there were uncommitted changes (`dirty`) |
| `experiment.log` | The run log |

`outputs/` and `multirun/` are not committed. Each experiment report in `docs/experiments/` names its run folder and copies the key results. Sweep over parameters, not over `name`: `name` is part of the folder path, so sweeping it splits the runs across folders.
