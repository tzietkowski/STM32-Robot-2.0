from unittest.mock import Mock, patch

import pytest

from desktop.measure_pwm import pulse, rpm


def test_rpm():
    assert rpm(2340, 1, 2340) == 60
    assert rpm(-1170, 1, 2340) == -30
    assert rpm(528, 0.3, 2340) == pytest.approx(45.1282, abs=0.001)


@patch("desktop.measure_pwm.time.sleep")
def test_stop_after_lost_sample(_sleep):
    port = Mock()
    port.read_until.side_effect = [
        b"OK STOP\r\n", b"OK ENC LEFT=0 RIGHT=0\r\n",
        b"OK ENC LEFT=0 RIGHT=0\r\n", b"OK LEFT 60\r\n", b"", b"OK STOP\r\n"
    ]
    with pytest.raises(RuntimeError, match="response to ENC"):
        pulse(port, "LEFT", 60)
    port.write.assert_called_with(b"STOP\n")
