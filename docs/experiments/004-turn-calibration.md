# 004: Turn calibration

- **Status:** Done. Three `turn 360` runs. Chosen: `TURN_COUNTS_PER_REV = 1296` at 90 %, which turned 360° within a couple of degrees in run 3 (see Result).
- **Decision:** D041 (`turn <deg>`), D042 (turn at 90 %, first calibration). README test ladder, step 5
- **Run by:** Martin
- **Date:** 2026-11-29
- **Git commit and dirty flag** (`git rev-parse --short HEAD`, `git status --short`): not recorded. All three runs used firmware built from uncommitted changes on top of 5cf4ce5: run 1 with the D041 values, run 2 with the D042 values, run 3 with the D042 values and 1,296 counts.
- **Firmware build:** the full build, `env:leonardo`
- **Table surface:** the lab table (Martin)

## Question

How many encoder counts per track (the mean of both) does a full turn in place take, so that `turn <deg>` turns within about ±10° of the angle asked for?

## Setup

- **Robot:** arms removed, arm servo unplugged (D032), actuator retracted, brush up at 1450 µs (after a cycle). The 12 V adapter connected, also when you flash (D029).
- **Controller:** `turn <deg>` (D041). Both tracks run at `TURN_DUTY_PCT` in opposite directions until the mean of both counts reaches |deg| × `TURN_COUNTS_PER_REV` / 360. The turn checks no edge, so the robot stands in the middle of the table.
- **Tuned:** `TURN_COUNTS_PER_REV`, and `TURN_DUTY_PCT` if a track stalls.
- **First estimate:** 1,020 counts, from π × 220 mm (track center distance, Martin, ruler) / about 0.68 mm per count (D034).
- **Safety:** a hand at the cut-off switch. `stop` ends a turn at once.

## Procedure

1. Put the robot in the middle of the table and mark its heading, for example with tape along one track.
2. `en 1`, `stream on`, then `turn 360`. Wait for `cycle,done`.
3. Estimate the angle θ the robot turned against the mark, by eye.
4. Copy the console log, fault lines included, into the raw data.
5. If θ is more than about 10° from 360°, set `TURN_COUNTS_PER_REV` to its current value × 360 / θ, flash again and repeat from step 1.
6. Check `turn 90` and `turn -90`: each within about ±10°.

## Measured quantities

- The angle θ turned, estimated by eye by Martin against the start heading.
- The counts of both tracks at the end, and the time from the first stream line with a nonzero duty to the last.
- Track rates and stalls: the smallest count change of each track between two stream lines (100 ms).

## Pass criterion

`turn 360`, `turn 90` and `turn -90` each within about ±10° (proposed in D041).

## Raw data

Console logs in `data/004-turn-calibration/`, named `<date>_<duty>-turn-360-<firmware>.log`. The last part is the decision the firmware was flashed with, or the count per turn when only the count changed:
- `2026-11-29_80-turn-360-d041.log`
- `2026-11-29_90-turn-360-d042.log`
- `2026-11-29_90-turn-360-1296.log`

| Run | Duty (%) | Counts per turn | Target mean | End counts L / R | Mean | Time (ms) | Rate L / R (counts/s) | Smallest step L / R (per 100 ms) | θ (Martin) | Fault lines |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 80 | 1,020 | 1,020 | −1280 / 745 | 1,012.5 | 9,000 | 142 / 83 | 8 / 0 | about 300° | both code 3 at the start |
| 2 | 90 | 1,224 | 1,224 | −1290 / 1147 | 1,218.5 | 6,204 | 208 / 185 | 14 / 9 | about 340° (20° short) | left code 2 at the start, right code 4 after 0.7 s |
| 3 | 90 | 1,296 | 1,296 | −1437 / 1133 | 1,285.0 | 6,702 | 214 / 169 | 15 / 8 | 360° ± a couple of degrees | both code 2 at the start |

- **The end counts** are from the last stream line before `cycle,done`. The turn ends at the next tick that reaches the target, so the mean is a few counts below it.
- **Run 1, near-stall:** the right count went from 443 to 447 in 0.8 s (343,780–344,580 ms) while the left went on, then the right recovered.
- **Run 2:** no stall. Before the turn, the counts were 5 (left) and 0 (right).
- **Run 3:** no stall. Before the turn, the counts were 2 (left) and −1 (right), from the back-away of a `start` cycle (Martin). The right went one count past 0 (D040).
- **Sensor faults:** they came at the start of both turns, and both sensors recovered after the turn. Codes: 2, no device answered at the address; 3, a data byte was not acknowledged; 4, other bus error (`README.md`). The turn does not use the sensors.

**Check of `turn 90` and `turn -90`** (2026-11-29, run 2 values, Martin, no log): `turn 90` stopped a few degrees short, less than 10°. `turn -90` after it brought the robot back to the start heading. Passes.

## Result

- **Run 1:** 1,020 counts gave about 300°, so 1020 × 360 / 300 = 1,224 counts. The duty went from 80 to 90 % for the near-stall (D042).
- **Run 2:** 1,224 counts gave about 340°, so 1224 × 360 / 340 = 1,296 counts. That is 27 % more than the first estimate, so the tracks slip more than the ideal model of 220 mm assumes.
- **Run 3:** 1,296 counts gave 360° within a couple of degrees (by eye). Passes.
- **Chosen:** `TURN_COUNTS_PER_REV = 1296`, at 90 %. Run 3 took 6.7 s, well inside `TURN_MAX_MS` (17 s).
- **The tracks turn at different rates:** the left (reverse) counted 1.7 times as much as the right (forward) at 80 %, and 1.1–1.3 times at 90 %. The robot then also moves a little while it turns.
- **`turn 90` and `turn -90`:** within ±10° with 1,224 counts (a few degrees short), and within ±10° with 1,296 counts (Martin, by eye). Passes.
- **In use:** `start`, `turn 90`, `start` cleaned both parts of the lab table without moving the robot by hand (D041).
- **Accuracy:** the angles are judged by eye, and the skid differs between surfaces, so expect a few degrees on the demo table.
