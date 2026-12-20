from desktop.pi_schedule import schedule, reverse_check


def test_no_extrapolation():
    rows = [("LEFT", 59, 1500, .2, 0, 0), ("LEFT", 60, 1800, .16, 0, 0)]
    assert all(r[3] == "missing" for r in schedule(rows))


def test_full_synthetic_sweep():
    rows = [(wheel, pwm, 20*pwm, .25, 0, 0)
            for wheel in ("LEFT","RIGHT") for pwm in range(60,101,5)]
    result = list(schedule(rows))
    assert len(result) == 16
    assert all(r[3] == "candidate" and r[-2:] == [.025,.1] for r in result)


def test_quiet_after_last_edge_on_either_wheel():
    samples = [(t, min(t,280), min(t,220)) for t in range(0,601,20)]
    assert reverse_check(samples) == ("quiet encoders",480)
    assert reverse_check(samples[:20])[1] is None
    assert reverse_check(samples[:4]+samples[9:])[0] == "invalid sampling"
    assert reverse_check([(t,t,0) for t in range(0,2100,20)])[0] == "timeout"
