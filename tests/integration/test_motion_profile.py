from desktop.motion_profile import profile


def test_last_count_change_after_rebound():
    rows = [{"seconds": i/50, "counts": 10*i, "phase": "on"} for i in range(1,51)]
    rows.extend({"seconds": 1+i/50, "counts": n, "phase": "off"}
                for i,n in enumerate([505,506]+[505]*20, 1))
    result = profile(rows, 2340)[0]
    assert round(result["coast_ms"]) == 60
    assert result["coast_counts"] == 5
    assert profile(rows[:51], 2340) is None
