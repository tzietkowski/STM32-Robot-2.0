"""Bench check for two serial ports. Disconnect motor power first."""
import argparse
import time
from concurrent.futures import ThreadPoolExecutor

import serial

from motor_terminal import check_link, transact


def expect(port, expected):
    reply = port.read_until(b"\n", 128)
    if reply != expected:
        raise RuntimeError(f"{port.port} expected {expected!r}, received {reply!r}")


def check_frames(port):
    port.write(b"PING\r\n" * 8)
    for _ in range(8):
        expect(port, b"OK PING\r\n")
    port.write(b"X" * 24 + b"\nPING\n")
    expect(port, b"ERR STOPPED\r\n")
    expect(port, b"OK PING\r\n")
    print(port.port, "burst and malformed frame recovery passed")


def check_traffic(port, count):
    for i in range(count):
        command = ("PING", "ENC", "STATUS", "DIAG")[i % 4]
        result = transact(port, command)
        if result == "ERR STOPPED":
            raise RuntimeError(f"{port.port} rejected {command}")
    print(port.port, count, "replies passed")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("usb")
    parser.add_argument("bluetooth")
    args = parser.parse_args()
    with serial.Serial(args.usb, 115200, timeout=1, write_timeout=1) as usb, \
            serial.Serial(args.bluetooth, 9600, timeout=1, write_timeout=1) as bt:
        time.sleep(0.7)
        try:
            for port in (usb, bt):
                port.reset_input_buffer()
                check_link(port)
            usb.write(b"PI")
            bt.write(b"STA")
            time.sleep(0.08)
            usb.write(b"NG\n")
            bt.write(b"TUS\n")
            expect(usb, b"OK PING\r\n")
            expect(bt, b"OK STATUS PI_OFF\r\n")
            print("Interleaved inputs passed")
            for port in (usb, bt):
                check_frames(port)
            with ThreadPoolExecutor(max_workers=2) as pool:
                wired = pool.submit(check_traffic, usb, 500)
                wireless = pool.submit(check_traffic, bt, 60)
                wired.result()
                wireless.result()
            for port in (usb, bt):
                check_link(port)
        finally:
            usb.write(b"STOP\n")
            bt.write(b"STOP\n")


if __name__ == "__main__":
    main()
