import csv
from unittest.mock import Mock, patch

import pytest

from desktop.sweep_pwm import LEVELS, capture, summarize


def test_sweep_levels():
    assert LEVELS == (60, 65, 70, 75, 80, 85, 90, 95, 100)


@patch("desktop.sweep_pwm.time")
@patch("desktop.sweep_pwm.request")
def test_stall_stops(request, clock):
    clock.monotonic.return_value = 0
    request.return_value = (0, 0)
    with pytest.raises(RuntimeError, match="No motion"):
        capture(None, "LEFT", 60, Mock())
    request.assert_called_with(None, "STOP")


def test_slope(tmp_path):
    path = tmp_path / "fake.csv"
    with path.open("w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow("wheel duty trial seconds counts phase".split())
        for duty in (60, 65):
            for i in range(1, 51):
                writer.writerow(["LEFT", duty, 1, i*.02, duty*i, "on"])
    summarize(path)
    with path.with_suffix(".summary.csv").open() as f:
        assert float(list(csv.DictReader(f))[1]["local_gain_cps_per_pp"]) == pytest.approx(50)
