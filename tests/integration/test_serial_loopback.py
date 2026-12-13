import serial


def test_serial_loopback():
    payload = b"ping\n"
    with serial.serial_for_url("loop://", timeout=1) as port:
        assert port.write(payload) == len(payload)
        assert port.read(len(payload)) == payload
