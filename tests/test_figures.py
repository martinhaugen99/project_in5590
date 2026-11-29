from pathlib import Path

import pytest

from mats.figures import ApproachRun, load_runs, plot_brush_stop, summarize

CSV_HEADER = (
    "run,duty_pct,outcome,first_side,t_first_ms,t_total_ms,enc_l,enc_r,"
    "gap_left_mm,gap_right_mm,brush_past_edge_mm"
)


def test_load_runs_reads_duty_brush_and_gaps(tmp_path: Path) -> None:
    # Arrange
    path = tmp_path / "runs.csv"
    path.write_text(
        f"{CSV_HEADER}\n"
        "1,72,done,R,1142,1187,221,226,67,64,-16\n"
        "2,90,done,B,845,845,232,233,57,52,-3\n"
    )

    # Act
    runs = load_runs(path)

    # Assert
    assert runs == [
        ApproachRun(duty_pct=72, brush_mm=-16.0, gap_left_mm=67.0, gap_right_mm=64.0),
        ApproachRun(duty_pct=90, brush_mm=-3.0, gap_left_mm=57.0, gap_right_mm=52.0),
    ]


@pytest.mark.parametrize(
    ("left", "right", "expected"),
    [(67.0, 64.0, 64.0), (52.0, 57.0, 52.0), (60.0, 60.0, 60.0)],
)
def test_min_gap_is_the_smaller_track_gap(
    left: float, right: float, expected: float
) -> None:
    # Arrange
    run = ApproachRun(duty_pct=72, brush_mm=-17.0, gap_left_mm=left, gap_right_mm=right)

    # Act
    min_gap = run.min_gap_mm

    # Assert
    assert min_gap == expected


def test_summarize_groups_by_duty_in_order() -> None:
    # Arrange
    runs = [
        ApproachRun(duty_pct=90, brush_mm=-3.0, gap_left_mm=57.0, gap_right_mm=52.0),
        ApproachRun(duty_pct=72, brush_mm=-21.0, gap_left_mm=75.0, gap_right_mm=65.0),
        ApproachRun(duty_pct=72, brush_mm=-13.0, gap_left_mm=66.0, gap_right_mm=60.0),
    ]

    # Act
    summaries = summarize(runs)

    # Assert
    assert [s.duty_pct for s in summaries] == [72, 90]
    first = summaries[0]
    assert first.runs == 2
    assert first.brush_mean_mm == pytest.approx(-17.0)
    assert (first.brush_min_mm, first.brush_max_mm) == (-21.0, -13.0)
    assert first.min_gap_mm == 60.0


def test_plot_brush_stop_writes_a_png(tmp_path: Path) -> None:
    # Arrange
    runs = [
        ApproachRun(duty_pct=70, brush_mm=-23.0, gap_left_mm=72.0, gap_right_mm=72.0),
        ApproachRun(duty_pct=72, brush_mm=-17.0, gap_left_mm=66.0, gap_right_mm=60.0),
        ApproachRun(duty_pct=80, brush_mm=-12.0, gap_left_mm=62.0, gap_right_mm=58.0),
    ]
    out_path = tmp_path / "brush_stop.png"

    # Act
    plot_brush_stop(runs, out_path, target_band_mm=(-18.0, -16.0), chosen_duty_pct=72)

    # Assert
    assert out_path.read_bytes().startswith(b"\x89PNG")
