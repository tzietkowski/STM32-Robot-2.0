from unittest.mock import Mock

import pytest
import serial

from desktop.motor_terminal import exchange, normalize


def test_terminal_request():
    port = Mock()
    port.read_until.return_value = b"OK LEFT 25\r\n"
    exchange(port, normalize(" left   25 "))
    port.write.assert_called_once_with(b"LEFT 25\n")


def test_terminal_limits():
    for text in ["LEFT 101", "RIGHT -1", "FORWARD", "LEFT 1\nRIGHT 2"]:
        with pytest.raises(ValueError):
            normalize(text)


def test_lost_reply():
    port = Mock()
    port.read_until.return_value = b""
    with pytest.raises(serial.SerialException):
        exchange(port, "STOP")


def test_encoder_commands():
    port = Mock()
    port.read_until.return_value = b"OK ENC LEFT=-2340 RIGHT=4294967296\r\n"
    assert exchange(port, normalize("enc"))
    port.read_until.return_value = b"OK ENC LEFT=0 RIGHT=0\r\n"
    assert exchange(port, normalize("enc reset"))
    assert normalize("enc stream") == "ENC STREAM"
    port.read_until.return_value = b"OK ENC LEFT=0\r\n"
    with pytest.raises(serial.SerialException):
        exchange(port, "ENC")


def test_speed_mode():
    assert normalize("rpm 48 250") == "RPM 48 250"
    for text in ("RPM 47 50", "RPM 100 251", "RPM 251 0", "RPM 0 263", "RPM 120", "RPM -50 100"):
        with pytest.raises(ValueError):
            normalize(text)
    port = Mock()
    port.read_until.return_value = b"OK STATUS RPM LEFT=99 RIGHT=100\r\n"
    assert exchange(port, normalize("status"))
    port.read_until.return_value = b"OK STATUS PI_OFF\r\n"
    assert exchange(port, "STATUS")


def test_hold_does_not_restart_after_button():
    from desktop.motor_terminal import hold_speed
    port, keyboard = Mock(), Mock()
    keyboard.kbhit.return_value = False
    port.read_until.side_effect = [b"ERR STOPPED\r\n", b"OK STOP\r\n"]
    hold_speed(port, keyboard)
    assert [c.args[0] for c in port.write.call_args_list] == [b"KEEP\n", b"STOP\n"]


def test_hold_poll_and_escape():
    from desktop.motor_terminal import hold_speed
    assert normalize("rpm 100 0") == "RPM 100 0"
    port, keyboard = Mock(), Mock()
    keyboard.kbhit.side_effect = [False, True]
    keyboard.getwch.return_value = "\x1b"
    port.read_until.side_effect = [b"OK KEEP\r\n", b"OK DIAG 1000 20000 4200 100 99 2780 0 0 0\r\n", b"OK STOP\r\n"]
    hold_speed(port, keyboard)
    assert [c.args[0] for c in port.write.call_args_list] == [b"KEEP\n", b"DIAG\n", b"STOP\n"]


def test_diag_pwm_and_signed_error():
    from desktop.motor_terminal import format_diag
    result = format_diag("OK DIAG 1000 20035 4200 48 54 2520 48 47 2478")
    assert "54/48 e-6 60.00%" in result
    assert "47/48 e+1 59.00%" in result


def test_bluetooth_check_never_drives():
    from desktop.motor_terminal import check_link
    port = Mock()
    port.read_until.side_effect = [
        b"OK STOP\r\n", b"OK PING\r\n", b"OK STATUS PI_OFF\r\n",
        b"OK ENC LEFT=0 RIGHT=0\r\n", b"OK DIAG 12 0 4200 0 0 0 0 0 0\r\n"]
    check_link(port)
    assert [c.args[0] for c in port.write.call_args_list] == [
        b"STOP\n", b"PING\n", b"STATUS\n", b"ENC\n", b"DIAG\n"]


def test_bluetooth_check_requires_remote_reply():
    from desktop.motor_terminal import check_link
    port = Mock()
    port.read_until.side_effect = [b"OK STOP\r\n", b"PING\r\n"]
    with pytest.raises(serial.SerialException):
        check_link(port)
