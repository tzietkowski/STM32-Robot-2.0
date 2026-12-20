from desktop.tune_pi import pi, simulate


def test_pi_anti_windup():
    for sign in (-1, 1):
        duty, integral = pi(sign*1000, 0, .003, .03, 42)
        assert duty == (60 if sign > 0 else 59)
        assert integral == 0


def test_pi_tick_quantization():
    duty, integral = pi(10, 0, .003, .03, 42)
    assert round(integral, 5) == .006
    assert duty == 2501/42


def test_pi_validation():
    trace = simulate((300,.17,1730,1),(.003,.027),validation=True)
    assert all(59 <= r[-1] <= 60 for r in trace)
    assert abs(trace[-1][2]-1740) < 10
