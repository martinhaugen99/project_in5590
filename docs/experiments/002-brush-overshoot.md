# 002: Brush stop at the edge (optimization task)

- **Status:** Done. 50, 60, 70, 72, 80 and 90 % measured; 100 % skipped (Martin: the brush would stop past the edge). Chosen duty: 72 % (see Result).
- **Decision:** D033 (target and duty range), D025 (the optimization task). README test ladder, step 4
- **Run by:** Martin
- **Date:** 2026-11-27 (50–70 %, from 001). The 72, 80 and 90 % runs were reported on 2026-11-28.
- **Git commit and dirty flag** (`git rev-parse --short HEAD`, `git status --short`): not recorded. The 50–70 % runs used firmware built from uncommitted changes on top of 805a667. The cap of 100 % was committed in 9015aff.
- **Firmware build:** the full build, `env:leonardo`. From 80 %, the build with `TRACK_MAX_DUTY_PCT = 100` (D033)
- **Table surface and lighting:** one lab table, the same as 001. The demo uses a similar table.

## Question

Which approach duty stops the brush 16–18 mm before the table edge, so that the full 20 mm push of the actuator moves it 2–4 mm past the edge, while both tracks keep a gap to the edge?

## Setup

- **Robot:** the same as experiment 001.
  - Arms removed, arm servo unplugged (D032).
  - The brush down, and the actuator fully retracted. The 50–70 % runs (from 001) used `servo brush 1500`, the old horn position. The brush was moved on the servo horn on 2026-11-28, so the 72, 80 and 90 % runs used `servo brush 1270` (D034, Martin).
  - The 12 V adapter connected, also when you flash (D029).
- **Firmware:** flash the build with the speed cap at 100 % (D033). The edge gate still stops each track when its sensor stops seeing the table.
- **Controller:** `approach [duty]` (D023). Each track stops for good when its sensor stops seeing the table, so the robot squares up on its own.
- **Tuned:** the approach duty.
  - 50, 60 and 70 % are done (from 001).
  - Then 80 and 90 % (100 % skipped), and 72 % as the finer step around the target (see Result).
- **Safety:** keep the catch below the edge for the faster runs, and a hand at the cut-off switch. `stop` ends a run at once.
- **Geometry:** the brush sits about 49 mm ahead of the track fronts (001, Part B: gap plus brush value). At the target, the track gaps are about 66 mm.

## Procedure

1. Tape the start mark about 20 cm from the edge, the same as in 001. Put the robot on it, square to the edge.
2. `en 1`, then `approach <duty>`. Wait for the `result` line.
3. Measure with a ruler:
   - how far the brush stands from the edge: negative before the edge, positive past it
   - the gap from the front of each track to the edge
4. Copy the `result` line, and any `tof ... fault` line, into the raw data.
5. **Coarse sweep:** five runs each at 80 %, then 90 %, then 100 %.
6. **Stop rule (D033):** if any track gap in a run is below 30 mm, do not try a higher duty.
7. **Fine steps:** find the two duties whose mean brush values lie on either side of −17 mm, for example 70 % (−23 mm) and 80 %. Test the duties between them in steps of 2 % (chosen), five runs each. Stop once a duty has all five runs inside the band.
8. After the last run, note the `tof` line (error counts).

## Measured quantities

- Brush position relative to the edge in mm: negative before the edge, positive past it.
- Gap from each track front to the edge in mm.
- `t_total_ms` from the `result` line: the time from the start of the tracks until both have stopped.

## Choosing the best duty (D033)

- **Target band:** the brush stops between −18 and −16 mm (16–18 mm before the edge).
- **Constraint:** both gaps above 0 in every run at that duty (D025).
- **Best:** the duty with the most runs inside the band.
- **Tie:** the duty whose mean is closest to −17 mm.

## Baseline (D025)

Three runs on 2026-11-22 at full duty, with the old edge test sketch:
- The brush stood 30–40 mm past the edge.
- The track gaps were 20–30 mm.

That sketch stopped both tracks together when either sensor saw the edge, and it was never committed. It also used the old sensor mounts. It is a different controller, so compare against it only with that note.

## Reality gap (D022)

The CAD model puts each sensor point 92.44 mm ahead of the front of its track, with the sensor mounts of 2026-11-27 (it was 63.25 mm with the old mounts, D023). On the real robot:
- **Sensor cone:** each sensor sees a cone, not a line, so the stop can come later than the point straight below the sensor.
- **Brush-arm mount:** it is off center, so the two sensor points are not the same distance ahead of the tracks.
- **Track slip:** the tracks slip, so the turn point moves when one track stops first.

## Raw data

Save the `result` lines and the ruler values as CSV files in `data/002-brush-overshoot/`, named `<date>_<duty>.csv`, with the same columns as `data/001-edge-calibration/2026-11-27_B-approach.csv`.

**From experiment 001 Part B** (2026-11-27): the same table, start mark and setup, with a catch below the edge. Run by run in the 001 report.

| Runs | Duty (%) | Outcomes | First side | `t_total_ms` | Brush (mm) | Gaps (mm) |
|---|---|---|---|---|---|---|
| 1–5 | 50 | 5 × done | R, R, B, L, B | 2026–2668 | −39 to −35 | 80–91 |
| 6–10 | 60 | 5 × done | R, B, L, B, R | 1337–1729 | −35 to −28 | 78–87 |
| 11–15 | 70 | 5 × done | R, R, R, R, R | 1186–1287 | −24 to −22 | 70–75 |

**New runs (D033):** in the order Martin ran them. Files: `data/002-brush-overshoot/2026-11-28_80.csv`, `..._90.csv` and `..._72.csv`.

| Run | Duty (%) | Outcome | First side | `t_total_ms` | Gap left (mm) | Gap right (mm) | Brush (mm) | Fault lines |
|---|---|---|---|---|---|---|---|---|
| 1 | 80 | done | R | 1092 | 74 | 88 | −27 | not watched |
| 2 | 80 | done | B | 1042 | 62 | 58 | −12 | not watched |
| 3 | 80 | done | L | 1038 | 60 | 57 | −9 | not watched |
| 4 | 80 | done | B | 1041 | 62 | 55 | −9 | not watched |
| 5 | 80 | done | B | 1041 | 59 | 58 | −9 | not watched |
| 1 | 90 | done | B | 845 | 57 | 52 | −3 | not watched |
| 2 | 90 | done | B | 795 | 54 | 52 | −2 | not watched |
| 3 | 90 | done | B | 842 | 57 | 53 | −6 | not watched |
| 4 | 90 | done | B | 842 | 57 | 57 | −6 | not watched |
| 5 | 90 | done | B | 796 | 63 | 58 | −11 | not watched |
| 1 | 72 | done | R | 1187 | 67 | 64 | −16 | not watched |
| 2 | 72 | done | B | 1338 | 66 | 60 | −13 | not watched |
| 3 | 72 | done | B | 1289 | 65 | 65 | −15 | not watched |
| 4 | 72 | done | R | 1285 | 75 | 65 | −21 | not watched |
| 5 | 72 | done | B | 1141 | 73 | 66 | −20 | not watched |

## Result

| Duty (%) | Runs | Brush min / mean / max (mm) | Runs in −18 to −16 | Smallest gap (mm) | Mean `t_total_ms` | Passes the constraint |
|---|---|---|---|---|---|---|
| 50 | 5 | −39 / −37.0 / −35 | 0 | 80 | 2353 | yes |
| 60 | 5 | −35 / −32.0 / −28 | 0 | 78 | 1473 | yes |
| 70 | 5 | −24 / −23.0 / −22 | 0 | 70 | 1227 | yes |
| 72 | 5 | −21 / −17.0 / −13 | 1 | 60 | 1248 | yes |
| 80 | 5 | −27 / −13.2 / −9 | 0 | 55 | 1051 | yes |
| 90 | 5 | −11 / −5.6 / −2 | 0 | 52 | 824 | yes |
| 100 | – | skipped | – | – | – | – |

**Findings**
- **Every run ended with `done`, and every gap stayed at 52 mm or more.** The stop rule (a gap below 30 mm) never triggered.
- **The brush moves closer to the edge as the duty rises:** −23 mm at 70 %, −17 at 72 %, −13 at 80 % and −6 at 90 % (means). The brush stays 44–51 mm ahead of the nearer track front in every run.
- **72 % is centered on the target, but the runs spread too much for the 2 mm band.**
  - The mean is −17.0 mm, but the runs range from −21 to −13 mm (sd 3.4 mm), so only one of five falls inside −18 to −16.
  - After a full 20 mm push, the brush would end at −1, 0, 4, 5 and 7 mm. In four of five runs it reaches the edge or goes past it.
- **Where the spread may come from:**
  - **Start angle:** at 72 % the two gaps of a run differ by up to 10 mm, against at most 3 mm at 70 %. This suggests less square starts.
  - **80 % run 1** (−27 mm) has a 14 mm difference between the gaps and a 246 ms square-up. It looks like an angled start; without it, 80 % gives −12 to −9 mm.
  - **Reading interval:** each sensor gives a new reading every 50 ms (`TOF_TIMING_BUDGET_MS`). At roughly 0.1 m/s (about 13 cm in about 1.25 s at 72 %, from the start mark of about 20 cm), the robot moves roughly 5 mm between two readings. This is an estimate, since the start distance is approximate.

**Chosen duty: 72 %.** It has the most runs in the band (1 of 5), as the D033 rule asks, and its mean is closest to −17 mm. It hits the band only now and then, so expect the brush to end between about 1 mm short of the edge and 7 mm past it after the push.

**Re-check after D035 (2026-11-28, threshold 100 mm):** five `start` cycles at 72 %, all ending with `cycle,done`. Martin: the brush stopped at the correct distance, 16–18 mm before the edge, in each run. The brush and gap distances were not written down per run. Raw console log: `data/002-brush-overshoot/2026-11-28_72-start-cycles-d035.log`.

| Run | First side | `t_first_ms` | `t_total_ms` | `enc_l` | `enc_r` |
|---|---|---|---|---|---|
| 1 | L | 993 | 1040 | 226 | 222 |
| 2 | L | 1041 | 1092 | 233 | 233 |
| 3 | L | 1138 | 1240 | 273 | 277 |
| 4 | L | 1087 | 1139 | 258 | 257 |
| 5 | B | 1191 | 1191 | 262 | 262 |
