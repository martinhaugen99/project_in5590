"""Result figures for the README, made from the experiment data.

Run with ``uv run python -m mats.figures`` from the repository root. It reads the
approach runs of experiments 001 and 002, prints a summary per duty, and writes the
brush-stop plot to ``docs/figures/``.
"""

import csv
from collections import defaultdict
from collections.abc import Iterable, Sequence
from dataclasses import dataclass
from pathlib import Path
from statistics import fmean
from typing import Any

from matplotlib import rc_context
from matplotlib.figure import Figure
from matplotlib.typing import RcKeyType

# Chart colors and sizes, from the dataviz skill's reference palette and mark specs:
# one accent hue for the mean, a recessive gray for the single runs, hairline grid.
SURFACE = "#ffffff"
INK_PRIMARY = "#191919"
INK_SECONDARY = "#666666"
GRIDLINE = "#e7e7e7"
BASELINE = "#c2c2c2"
BAND_FILL = "#efefef"
ACCENT = "#257de0"
RUN_GRAY = "#8c8c8c"  # darker than the palette's #9c9c9c, to clear 3:1 on white
LINE_WIDTH_PT = 1.44  # 2 px at 100 dpi
MARKER_AREA_PT2 = 34.0  # about 8 px across at 100 dpi
RING_WIDTH_PT = 1.44  # 2 px surface ring around each dot
# Horizontal offsets of the runs at one duty, in duty percent, so dots do not hide
# each other. Five runs per duty in experiments 001 and 002.
RUN_OFFSETS_PCT = (-0.6, -0.3, 0.0, 0.3, 0.6)


@dataclass(frozen=True)
class ApproachRun:
    """One edge approach and the ruler values after the stop.

    Attributes:
        duty_pct: Approach duty of both tracks, in percent.
        brush_mm: Brush position relative to the table edge, in mm. Negative is
            before the edge.
        gap_left_mm: Gap from the front of the left track to the edge, in mm.
        gap_right_mm: Gap from the front of the right track to the edge, in mm.
    """

    duty_pct: int
    brush_mm: float
    gap_left_mm: float
    gap_right_mm: float

    @property
    def min_gap_mm(self) -> float:
        """The smaller of the two track gaps, in mm."""
        return min(self.gap_left_mm, self.gap_right_mm)


@dataclass(frozen=True)
class DutySummary:
    """The runs at one duty, summarized as in the Result table of experiment 002."""

    duty_pct: int
    runs: int
    brush_mean_mm: float
    brush_min_mm: float
    brush_max_mm: float
    min_gap_mm: float


def load_runs(path: Path) -> list[ApproachRun]:
    """Read the approach runs from one CSV file of experiment 001 or 002.

    Args:
        path: CSV file with the columns ``duty_pct``, ``brush_past_edge_mm``,
            ``gap_left_mm`` and ``gap_right_mm``.

    Returns:
        The runs, in file order.
    """
    with path.open(newline="") as file:
        return [
            ApproachRun(
                duty_pct=int(row["duty_pct"]),
                brush_mm=float(row["brush_past_edge_mm"]),
                gap_left_mm=float(row["gap_left_mm"]),
                gap_right_mm=float(row["gap_right_mm"]),
            )
            for row in csv.DictReader(file)
        ]


def summarize(runs: Iterable[ApproachRun]) -> list[DutySummary]:
    """Summarize the runs per duty.

    Args:
        runs: Approach runs at one or more duties.

    Returns:
        One summary per duty, sorted by duty.
    """
    by_duty: dict[int, list[ApproachRun]] = defaultdict(list)
    for run in runs:
        by_duty[run.duty_pct].append(run)
    return [
        DutySummary(
            duty_pct=duty,
            runs=len(group),
            brush_mean_mm=fmean(run.brush_mm for run in group),
            brush_min_mm=min(run.brush_mm for run in group),
            brush_max_mm=max(run.brush_mm for run in group),
            min_gap_mm=min(run.min_gap_mm for run in group),
        )
        for duty, group in sorted(by_duty.items())
    ]


def _run_positions(runs: Sequence[ApproachRun]) -> list[float]:
    """Return the x position of each run: its duty plus an offset within the duty."""
    seen: dict[int, int] = defaultdict(int)
    positions = []
    for run in runs:
        index = seen[run.duty_pct]
        seen[run.duty_pct] += 1
        positions.append(run.duty_pct + RUN_OFFSETS_PCT[index % len(RUN_OFFSETS_PCT)])
    return positions


def plot_brush_stop(
    runs: Sequence[ApproachRun],
    out_path: Path,
    target_band_mm: tuple[float, float],
    chosen_duty_pct: int,
) -> None:
    """Plot the brush stop and the smaller track gap of each run against the duty.

    Two panels share the duty axis: the brush position relative to the edge, with
    the target band, and the smaller of the two track gaps. Gray dots are the
    single runs, and the blue line is the mean per duty.

    Args:
        runs: Approach runs at several duties.
        out_path: PNG file to write.
        target_band_mm: Lower and upper end of the target band for the brush, in mm
            relative to the edge (negative is before it).
        chosen_duty_pct: The duty that was chosen, labeled in the top panel.
    """
    summaries = summarize(runs)
    duties = [s.duty_pct for s in summaries]
    x_runs = _run_positions(runs)
    style: dict[RcKeyType, Any] = {
        "font.family": "sans-serif",
        "font.sans-serif": ["Helvetica Neue", "Helvetica", "Arial", "DejaVu Sans"],
        "font.size": 10,
        "axes.edgecolor": BASELINE,
        "axes.labelcolor": INK_SECONDARY,
        "xtick.color": INK_SECONDARY,
        "ytick.color": INK_SECONDARY,
        "axes.spines.top": False,
        "axes.spines.right": False,
    }
    with rc_context(style):
        fig = Figure(figsize=(8.0, 7.0), dpi=100, facecolor=SURFACE)
        brush_ax, gap_ax = fig.subplots(2, 1, sharex=True, height_ratios=[3, 2])
        for ax in (brush_ax, gap_ax):
            ax.set_facecolor(SURFACE)
            ax.grid(axis="y", color=GRIDLINE, linewidth=0.72)
            ax.set_axisbelow(True)

        # Top panel: brush position relative to the edge.
        low, high = target_band_mm
        brush_ax.axhspan(low, high, color=BAND_FILL, zorder=0)
        brush_ax.axhline(0.0, color=BASELINE, linewidth=0.72)
        brush_ax.scatter(
            x_runs,
            [run.brush_mm for run in runs],
            s=MARKER_AREA_PT2,
            color=RUN_GRAY,
            edgecolors=SURFACE,
            linewidths=RING_WIDTH_PT,
            zorder=3,
        )
        brush_ax.plot(
            duties,
            [s.brush_mean_mm for s in summaries],
            color=ACCENT,
            linewidth=LINE_WIDTH_PT,
            solid_capstyle="round",
            solid_joinstyle="round",
            zorder=2,
        )
        brush_ax.text(
            duties[0] - 1.5,
            high + 1.0,
            f"target: {-high:g}–{-low:g} mm before the edge",
            color=INK_SECONDARY,
            va="bottom",
        )
        brush_ax.text(duties[0] - 1.5, 1.0, "table edge", color=INK_SECONDARY)
        chosen = next(s for s in summaries if s.duty_pct == chosen_duty_pct)
        brush_ax.annotate(
            f"{chosen_duty_pct} %, chosen:\nmean {-chosen.brush_mean_mm:.1f} mm before the edge",
            xy=(chosen.duty_pct, chosen.brush_mean_mm),
            # Left of the data, below the band label: the area above the lowest
            # duties is empty.
            xytext=(duties[0] - 1.5, chosen.brush_mean_mm - 8.0),
            color=INK_PRIMARY,
            arrowprops={"arrowstyle": "-", "color": INK_SECONDARY, "linewidth": 0.72},
        )
        brush_ax.set_ylim(-45.0, 8.0)
        brush_ax.set_ylabel("Brush relative to the edge (mm)")

        # Bottom panel: the smaller of the two track gaps.
        gap_ax.scatter(
            x_runs,
            [run.min_gap_mm for run in runs],
            s=MARKER_AREA_PT2,
            color=RUN_GRAY,
            edgecolors=SURFACE,
            linewidths=RING_WIDTH_PT,
            zorder=3,
        )
        gap_ax.plot(
            duties,
            [fmean(r.min_gap_mm for r in runs if r.duty_pct == d) for d in duties],
            color=ACCENT,
            linewidth=LINE_WIDTH_PT,
            solid_capstyle="round",
            solid_joinstyle="round",
            zorder=2,
        )
        gap_ax.set_ylim(0.0, 100.0)
        gap_ax.set_ylabel("Smaller track gap (mm)")
        gap_ax.set_xlabel("Approach duty (%)")
        gap_ax.set_xticks(range(50, 91, 10))
        gap_ax.set_xlim(duties[0] - 3.0, duties[-1] + 3.0)

        fig.suptitle(
            "Where the brush and the tracks stop at the table edge",
            x=0.07,
            ha="left",
            color=INK_PRIMARY,
            fontsize=13,
        )
        fig.text(
            0.07,
            0.925,
            "Dots: single runs, 5 per duty. Line: mean per duty. "
            "Experiments 001 and 002.",
            color=INK_SECONDARY,
        )
        fig.subplots_adjust(left=0.09, right=0.97, top=0.89, bottom=0.08, hspace=0.12)
        fig.savefig(out_path, dpi=200, facecolor=SURFACE)


def main() -> None:
    """Make the README figures from the experiment data."""
    repo = Path(__file__).resolve().parents[2]
    # 50-70 % come from experiment 001 Part B, 72-90 % from experiment 002.
    data_files = [
        repo / "data/001-edge-calibration/2026-11-27_B-approach.csv",
        repo / "data/002-brush-overshoot/2026-11-28_72.csv",
        repo / "data/002-brush-overshoot/2026-11-28_80.csv",
        repo / "data/002-brush-overshoot/2026-11-28_90.csv",
    ]
    out_path = repo / "docs/figures/002_brush_stop.png"
    target_band_mm = (-18.0, -16.0)  # D033
    chosen_duty_pct = 72  # experiment 002

    runs = [run for path in data_files for run in load_runs(path)]
    print("duty_pct,runs,brush_mean_mm,brush_min_mm,brush_max_mm,min_gap_mm")
    for s in summarize(runs):
        print(
            f"{s.duty_pct},{s.runs},{s.brush_mean_mm:.1f},{s.brush_min_mm:g},"
            f"{s.brush_max_mm:g},{s.min_gap_mm:g}"
        )
    plot_brush_stop(runs, out_path, target_band_mm, chosen_duty_pct)
    print(f"wrote {out_path.relative_to(repo)}")


if __name__ == "__main__":
    main()
