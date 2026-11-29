# Changelog: M.A.T.S

*IN5590, project part 3, by Markus Yuki Nishimura (markusyn) and Martin Haugen (martin27)*

This file lists what changed in M.A.T.S (Mechanized Assistant for Tabletop Sanitation) after [Project part 1](https://github.uio.no/martin27/in5590_project1) (2026-11-18) and [Project part 2](https://github.uio.no/martin27/in5590_project2) (2026-11-23), up to the build for the demo on 2026-11-30.

- **Full record:** our development repository, [martinhaugen99/project_in5590](https://github.com/martinhaugen99/project_in5590/tree/demo-2026-11-30), at the tag `demo-2026-11-30`. Every link below points to that tag.
- **Decisions:** each change has a numbered entry (D###) in the [decision log](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md), with the context, the options and the reasons. The D### links below go to each entry.
- **Experiments:** [001 edge calibration](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/experiments/001-edge-calibration.md), [002 brush stop at the edge](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/experiments/002-brush-overshoot.md) and [004 turn calibration](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/experiments/004-turn-calibration.md), with the raw data in [`data/`](https://github.com/martinhaugen99/project_in5590/tree/demo-2026-11-30/data).

## Summary

Compared with the plan in Part 1, M.A.T.S at the demo:

- **Cleans without a bucket.** The servo could not lift the bucket, and the arm servo then began to buzz at every pulse, so the bucket and the arms were removed ([D030](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d030-bucket-arms-without-the-bucket-the-arms-move-for-the-animations), [D032](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d032-arms-removed-for-the-demo-the-arm-servo-buzzes-at-every-pulse)). The brush now pushes the debris over the table edge.
- **Runs a full dump cycle on `start`.** It lowers the brush, drives to the edge, squares up, pushes the debris over the edge, pulls the brush back and backs away ([D034](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d034-firmware-step-4-the-dump-cycle-reverse-along-the-driven-path-brush-interlocks)). The robot has no buttons, so `start` comes from the laptop console ([D031](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d031-firmware-step-3-no-buttons-start-on-the-console-arms-move-while-the-tracks-are-stopped)).
- **Cleans more than one line without being carried.** It backs away along its own path to where it started ([D040](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d040-back-away-along-the-whole-path-of-the-approach)), and `turn <deg>` turns it in place toward the next line ([D041](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d041-turn-deg-turn-in-place-without-the-edge-gate)).
- **Stops the brush 17 mm before the edge on average,** the result of the optimization task, at 72 % approach duty ([D033](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d033-optimization-target-the-brush-stops-1618-mm-before-the-edge-speed-cap-raised-to-100-), experiment 002).
- **Shows seven states as static faces,** not as animations ([D039](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d039-faces-drawn-as-large-characters-of-the-built-in-font-one-color-per-state)).

## Part 1 → Part 2 (2026-11-18 to 2026-11-23)

The Part 2 README describes most of these changes as its iterations 1–5. In short:

### Mechanical

- **Encoder couplings:** printed in PLA with 100 % infill instead of TPU ([D018](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d018-encoder-couplings-printed-in-pla-instead-of-tpu)).
- **Bucket-arm gears:** a 20-tooth servo gear and a 10-tooth rod gear instead of a 1:1 pair. A small gear did not fit on the servo, and a large 1:1 pair did not fit in the body ([D019](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d019-bucket-arm-gears-20-tooth-servo-gear-and-10-tooth-rod-gear), Part 2 iteration 1).
- **Idler axles:** M4 screws with nuts instead of printed screws (Part 2 iteration 2).
- **Rod mount:** holds the rod next to its gear, so the gears stay in mesh (Part 2 iteration 3).

### Electronics and power

- **Microcontroller:** an Arduino Leonardo replaces the Arduino Nano ESP32, which had too few pins. Both control layers now run in one loop on its single core ([D020](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d020-microcontroller-arduino-leonardo-replaces-the-arduino-nano-esp32), Part 2 iteration 5).
- **IMU dropped:** its serial input would take the pin of the left encoder ([D020](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d020-microcontroller-arduino-leonardo-replaces-the-arduino-nano-esp32)).
- **Power source:** a 12 V, 3 A wall adapter (marked LPS) replaces the bench supply ([D017](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d017-power-source-12-v-wall-adapter-replaces-the-bench-supply)), with an SCI R13-66 rocker as the cut-off switch ([D016](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d016-cut-off-switch-sci-r13-66-rocker-bench-supply-current-limit-25-a), Part 2 iteration 4).
- **Rails:** a Mateksys BEC at 5.2 V feeds the servos, the track motors and the driver logic. An LM2596 at 3.3 V feeds the edge sensors ([D014](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d014-step-down-converters-lm2596-for-the-motors-mateksys-bec12s-pro-for-the-servos), [D021](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d021-power-rails-track-motors-on-the-bec-52-v-rail-lm2596-at-33-v-for-the-edge-sensors)).
- **Wiring:** three WireViz sheets are the source of truth for pins and wires ([D015](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d015-wiring-diagrams-in-wireviz-are-the-source-of-truth-for-pins-and-wiring), [`electronics/wiring/`](https://github.com/martinhaugen99/project_in5590/tree/demo-2026-11-30/electronics/wiring)).

### Firmware

- **Toolchain:** PlatformIO, with every version pinned and run through uv ([D013](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d013-firmware-toolchain)).
- **Step 2:** the edge gate (a track drives forward only while the sensor ahead of it sees the table), a speed cap of 70 %, the actuator and bucket interlocks, and the edge approach ([D023](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d023-firmware-step-2-edge-gate-interlocks-and-the-edge-approach)). A motor watchdog in a timer interrupt turns the drivers off if the control loop stalls for about 51 ms ([D024](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d024-motor-watchdog-in-a-timer-interrupt-and-one-try-edge-sensor-reads)). This was `src/mats_firmware/` in Part 2.

### Optimization

- **Task:** the collection rate needed the full dump cycle, which was not written in time. The task changed to how far the brush stops past the table edge ([D022](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d022-optimization-task-squaring-up-to-the-table-edge-replaces-the-collection-rate), [D025](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d025-optimization-task-how-far-the-brush-stops-past-the-table-edge)).
- **Baseline:** three runs at full duty with the edge test sketch. The brush stopped 30–40 mm past the edge.

## Part 2 → demo (2026-11-23 to 2026-11-30)

### Mechanical

- **Brush arm:** a second coupling between the brush servo and the guide rail, as Part 2 asked for in its future work ([`05218da`](https://github.com/martinhaugen99/project_in5590/commit/05218daae19ea8733a3cbfb8e0cc8748e75de2b8), [`7a49424`](https://github.com/martinhaugen99/project_in5590/commit/7a4942443498e2c2077cd73661c1464b923484a4)). It did not fit exactly as planned. The two edge sensors now sit more equally far ahead of their track fronts, but the arm still tilts a little when it is raised.
- **Edge-sensor mounts:** redesigned to reach further ahead. In CAD, each sensor point is now 92.44 mm ahead of its track front, instead of 63.25 mm ([`05218da`](https://github.com/martinhaugen99/project_in5590/commit/05218daae19ea8733a3cbfb8e0cc8748e75de2b8), experiment 002).
- **Brush:** moved on the servo horn. It rests on the table at 1270 µs and is clear of it at 1450 µs ([D034](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d034-firmware-step-4-the-dump-cycle-reverse-along-the-driven-path-brush-interlocks)).
- **Bucket-arm servo:** the micro servo could not lift the bucket, so a Parallax Standard Servo took its place, with a larger mount and a new gear hub ([D028](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d028-bucket-arm-servo-parallax-standard-servo-replaces-the-ser0006)).
- **Bucket removed:** the Parallax servo could not lift it either. The debris now falls off the edge ([D030](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d030-bucket-arms-without-the-bucket-the-arms-move-for-the-animations)).
- **Arms removed for the demo:** the arm servo buzzes at every pulse, also without the arms, and the cause is not found. Its lead is unplugged ([D032](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d032-arms-removed-for-the-demo-the-arm-servo-buzzes-at-every-pulse)).

### Electronics

- **XSHUT pins:** pin D4 of the Leonardo is damaged. The left sensor's shutdown pin moved to D13, and the right sensor's to D5 ([D029](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d029-edge-sensor-xshut-pins-d4-damaged-left-sensor-on-d13-right-sensor-on-d5)).
- **Buttons removed:** `start` on the console starts a cycle, and `stop` and the cut-off switch stop it ([D031](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d031-firmware-step-3-no-buttons-start-on-the-console-arms-move-while-the-tracks-are-stopped)).
- **Sensor cables:** replaced, which ended the false "no table" readings while standing still (experiment 001, run 5).

### Firmware

- **Edge-sensor faults:** our own sensor start-up with bounded waits, a fault report on the console, and an automatic restart while nothing moves. I2C at 100 kHz instead of 400 kHz ([D026](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d026-edge-sensor-faults-diagnosis-own-sensor-start-up-and-automatic-recovery)).
- **Step 3:** no buttons, and the display rotated for the head ([D031](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d031-firmware-step-3-no-buttons-start-on-the-console-arms-move-while-the-tracks-are-stopped)).
- **Speed cap:** raised from 70 to 100 % for the optimization runs ([D033](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d033-optimization-target-the-brush-stops-1618-mm-before-the-edge-speed-cap-raised-to-100-)).
- **Step 4, the dump cycle** ([D034](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d034-firmware-step-4-the-dump-cycle-reverse-along-the-driven-path-brush-interlocks)): `start` lowers the brush, runs the edge approach at 72 %, pushes the brush over the edge with the linear actuator, holds 1 s, pulls it back, raises the brush and backs away. Three new interlocks in the low level:
  - forward only with the brush down, since with the brush up the right sensor cannot tell the table from the edge (experiment 001)
  - the tracks locked while the actuator moves, and until the brush is back
  - reverse only along the path just driven: only while the track's encoder count is above 0
- **Fixes from the cycle tests:**
  - edge threshold raised from 75 to 100 mm, for more margin on the table ([D035](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d035-edge-threshold-raised-from-75-to-100-mm))
  - the encoders count only while a track has a command, so vibration from the actuator no longer stretches the counted path ([D036](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d036-encoder-edges-count-only-while-a-track-has-a-command))
  - both tracks stop together in the back-away, so one track never has to turn the robot about the other ([D037](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d037-back-away-both-tracks-stop-together-reverse-at-60-))
  - brush-back limit raised from 60 to 100 raw, above the feedback spikes seen while driving ([D038](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d038-brush-back-limit-raised-from-60-to-100-raw))
- **Faces:** seven static faces from large characters of the built-in font, in one color per state. Faces from shapes did not fit in the 28,672 bytes of flash ([D039](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d039-faces-drawn-as-large-characters-of-the-built-in-font-one-color-per-state)).
- **Back-away along the whole path:** the robot reverses until the first track is back where the approach started, at 70 % ([D040](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d040-back-away-along-the-whole-path-of-the-approach), [D042](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d042-back-away-at-70--turn-at-90--with-1224-counts-per-turn)).
- **`turn <deg>`:** turns in place, −360 to 360°, positive to the left, at 90 %. It keeps the brush interlock, the speed cap and the watchdog, but checks no edge, so it is sent only with the robot clear of every edge ([D041](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d041-turn-deg-turn-in-place-without-the-edge-gate), [D042](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d042-back-away-at-70--turn-at-90--with-1224-counts-per-turn)).
- **Flash:** 28,638 of 28,672 bytes are used ([D041](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d041-turn-deg-turn-in-place-without-the-edge-gate)).

### Optimization

- **New target:** with the bucket gone, the brush should stop 16–18 mm before the edge, so that the 20 mm push of the actuator moves it just past the edge. Both track gaps must stay above 0 ([D033](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d033-optimization-target-the-brush-stops-1618-mm-before-the-edge-speed-cap-raised-to-100-)).
- **Experiment 001:** sensor threshold, and the track gaps at 50–70 %. Every approach ended with both gaps at 70 mm or more.
- **Experiment 002:** five runs at each duty. 72 % was chosen.

| Duty (%) | Brush before the edge, mean (range) | Smallest track gap |
|---|---|---|
| 50 | 37.0 mm (35–39) | 80 mm |
| 60 | 32.0 mm (28–35) | 78 mm |
| 70 | 23.0 mm (22–24) | 70 mm |
| **72** | **17.0 mm (13–21)** | **60 mm** |
| 80 | 13.2 mm (9–27) | 55 mm |
| 90 | 5.6 mm (2–11) | 52 mm |

- **Reality gap:**
  - **Planned:** in CAD, each sensor point is 92.44 mm ahead of its track front. If each track stopped the moment its sensor point passed the edge, both gaps would be 92.44 mm.
  - **Measured:** the mean gap was 87.7 mm at 50 % and 72.6 mm at 70 % (experiment 001), so the robot stops later the faster it drives.
  - **Causes named in experiment 002:** each sensor sees a cone, not a line; the brush-arm mount is off center, so the two sensor points are not equally far ahead; and the tracks slip when one stops first. A sensor also gives a new reading only every 50 ms, about 5 mm of travel at 72 % (an estimate).
  - **How we dealt with it:** the duty was tuned on the real robot instead of from CAD, and the edge gate stops each track on its own, so the robot squares up to the edge.

### Expression

The face alone shows the state, since the arms are removed. What triggers each state at the demo ([D039](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d039-faces-drawn-as-large-characters-of-the-built-in-font-one-color-per-state)):

| State | Shown when |
|---|---|
| Neutral | after `stop`, `en 0` or the watchdog, and at the end of a `turn` |
| Working | from the start of an approach, also inside a cycle |
| Happy | a cycle ends with `done` |
| Sad | a cycle fails |
| Surprised | during a `turn` |
| Scared | a plain `approach` ends without `done`, for example after a timeout or a sensor fault |
| Angry | only with the console command `face 6` |

Compared with Part 1 (Table 1): the faces are static, Sad no longer means a full bucket, Surprised comes from `turn` instead of a pick-up, and Angry has no trigger.

### Calibration and checks

- **Turn calibration** (experiment 004): 1,020 counts per full turn from the track geometry, then 1,224 and 1,296 from two runs. With 1,296, `turn 360` turns 360° within a couple of degrees, and `turn 90` and `turn -90` within 10° (by eye, lab table).
- **Safety checks on the demo build:** the watchdog, the refused reverse, the brush interlock, the loose USB cable and the cut-off switch, plus the same checks during a turn. All passed on 2026-11-29 ([README](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/README.md), test ladder).

## Status of the Part 1 goals at the demo

| Goal (Part 1) | Status | Evidence |
|---|---|---|
| Bucket reach, upright bucket, detachable bucket | Dropped: no bucket | [D030](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d030-bucket-arms-without-the-bucket-the-arms-move-for-the-animations) |
| No tipping in the worst pose | Met: both tracks stayed flat on the table with the brush pushed out over the edge | the dump cycles, observed by us |
| Brush contact: down on the table, clear when raised | Met: it touches the table along its full width at 1270 µs, and clears it at 1450 µs | [D034](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d034-firmware-step-4-the-dump-cycle-reverse-along-the-driven-path-brush-interlocks), observed by us |
| Stop before a track leaves the surface | Met: every measured approach ended with both track gaps at 52 mm or more | experiments 001 and 002 |
| Reverse only along the path just driven | Met: the back-away ends at most one encoder count (about 0.7 mm) past the start | [D034](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d034-firmware-step-4-the-dump-cycle-reverse-along-the-driven-path-brush-interlocks), [D040](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d040-back-away-along-the-whole-path-of-the-approach) |
| Turn in place only where the corners stay on the table | Changed: the operator places the robot, since the turn checks no edge | [D041](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d041-turn-deg-turn-in-place-without-the-edge-gate) |
| Tracks locked while the brush is pushed forward | Met | [D034](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d034-firmware-step-4-the-dump-cycle-reverse-along-the-driven-path-brush-interlocks), safety checks |
| Motors stop when the laptop cable comes loose | Met | safety checks |
| Cut-off switch for all motors, servos and the actuator | Met | safety checks |
| Drive 1 m forward and back along a taped line | Not tested: the dump cycle drives about 20 cm, from the start mark to the edge | [README](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/README.md), demo procedure |
| Turn 360° in place, brush raised and lowered | Partly: brush raised, within a couple of degrees. Not tested with the brush lowered | experiment 004 |
| Seven states as animations | Changed: static faces | [D039](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d039-faces-drawn-as-large-characters-of-the-built-in-font-one-color-per-state) |

## Status of the Part 2 future work

- **Brush arm tilts when raised:** partly fixed. With the second coupling, the distance from each track front to its sensor is more equal, but the arm still tilts a little when it is raised.
- **Approach at lower duties:** done in experiments 001 and 002.
- **Collection rate:** not measured. Without the bucket, it needs a new measure.
- **Layout:** the head with the display is mounted, and the display is rotated for it ([D031](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d031-firmware-step-3-no-buttons-start-on-the-console-arms-move-while-the-tracks-are-stopped)).

## Not done and known issues

- **No collection rate,** no animations and no arm motion ([D030](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d030-bucket-arms-without-the-bucket-the-arms-move-for-the-animations), [D032](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d032-arms-removed-for-the-demo-the-arm-servo-buzzes-at-every-pulse), [D039](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d039-faces-drawn-as-large-characters-of-the-built-in-font-one-color-per-state)).
- **The brush arm still tilts a little when raised,** since the second coupling did not fit exactly as planned.
- **No IMU,** so no pick-up detection ([D020](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d020-microcontroller-arduino-leonardo-replaces-the-arduino-nano-esp32)).
- **No reaction to being blocked:** Angry has no trigger, and there is no stall check. A stalled track makes the robot pivot about it until the run ends or the operator stops it ([D040](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d040-back-away-along-the-whole-path-of-the-approach), [D041](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d041-turn-deg-turn-in-place-without-the-edge-gate)).
- **Sensor restarts:** both edge sensors restart during the retract of the actuator and at the start of a turn, and recover within about 1 s. The cause is not confirmed: noise from the motors and the actuator, or something the sensors share, such as the supply, the ground or the wiring path. It is not fixed, since there was no time to fit the capacitors ([D034](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/docs/decisions.md#d034-firmware-step-4-the-dump-cycle-reverse-along-the-driven-path-brush-interlocks), experiment 004).
- **Future work:** the next steps, from a board with more memory to the bucket, the camera and autonomous cleaning, are in the [README](https://github.com/martinhaugen99/project_in5590/blob/demo-2026-11-30/README.md#future-work).
