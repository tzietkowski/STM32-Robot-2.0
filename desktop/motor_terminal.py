"""Robot terminal for ST-LINK USB or Bluetooth Classic SPP."""
import argparse
import re
import time

import serial
from serial.tools import list_ports

MIN_RPM = 48
MAX_RPM = 250


def normalize(text):
    command = " ".join(text.upper().split())
    if command in ("PING", "STOP", "ENC", "ENC RESET", "ENC STREAM", "STATUS", "DIAG"):
        return command
    if re.fullmatch(r"RPM [0-9]{1,3} [0-9]{1,3}", command):
        if all(int(v) == 0 or MIN_RPM <= int(v) <= MAX_RPM for v in command.split()[1:]):
            return command
        raise ValueError(f"Each RPM target must be 0 or {MIN_RPM}..{MAX_RPM}.")
    if not re.fullmatch(r"(LEFT|RIGHT|FORWARD) ([0-9]{1,3})", command):
        raise ValueError("Use LEFT, RIGHT or FORWARD with 0..100, or STOP.")
    if int(command.split()[1]) > 100:
        raise ValueError("PWM must be 0..100.")
    return command


def transact(port, command):
    port.write((command + "\n").encode("ascii"))
    reply = port.read_until(b"\n", 128)
    if not reply.endswith(b"\n"):
        raise serial.SerialException("Missing or incomplete reply.")
    result = reply.decode("ascii", errors="replace").strip()
    if command in ("ENC", "ENC RESET"):
        valid = re.fullmatch(r"OK ENC LEFT=-?[0-9]+ RIGHT=-?[0-9]+", result)
    elif command == "DIAG":
        valid = re.fullmatch(r"OK DIAG(?: -?[0-9]+){9}", result)
    elif command == "STATUS":
        valid = re.fullmatch(r"OK STATUS (PI_OFF|RPM LEFT=-?[0-9]+ RIGHT=-?[0-9]+)", result)
    else:
        valid = result == "OK " + command
    if not valid and result != "ERR STOPPED":
        raise serial.SerialException(f"Unexpected reply: {result}")
    return result


def format_diag(reply):
    tick, us, period, lt, left, lc, rt, right, rc = map(int, reply.split()[2:])
    if period <= 0:
        raise serial.SerialException("Invalid PWM period")
    def wheel(target, actual, compare):
        return f"{actual}/{target} e{target-actual:+d} {100*compare/period:.2f}%"
    return f"L {wheel(lt,left,lc)} | R {wheel(rt,right,rc)} | {us/1000:.2f}ms"


def exchange(port, command):
    result = transact(port, command)
    print(format_diag(result) if result.startswith("OK DIAG ") else result)
    return result != "ERR STOPPED"


def hold_speed(port, keyboard):
    """Keep only an already armed controller alive. Never replay a start."""
    print("ESC or Enter stops. To change speed type RPM left right and press Enter.")
    pending = ""
    next_poll = 0
    try:
        while True:
            if keyboard.kbhit():
                key = keyboard.getwch()
                if key in ("\x1b", "\x03"):
                    break
                if key == "\r":
                    if not pending.strip():
                        break
                    try:
                        command = normalize(pending)
                    except ValueError:
                        break
                    if not command.startswith("RPM ") or not exchange(port, "SET " + command[4:]):
                        break
                    if not any(map(int, command.split()[1:])):
                        break
                    pending = ""
                elif key == "\b":
                    pending = pending[:-1]
                elif key.isprintable():
                    pending += key
            if time.monotonic() >= next_poll:
                if transact(port, "KEEP") != "OK KEEP":
                    break
                status = transact(port, "DIAG")
                if not status.startswith("OK DIAG "):
                    break
                status = format_diag(status)
                print(f"\r{status}  > {pending:<24}", end="", flush=True)
                next_poll = time.monotonic() + (.08 if port.baudrate == 9600 else .25)
            time.sleep(.01)
    finally:
        print()
        exchange(port, "STOP")


def stream(port):
    import msvcrt
    print("10 Hz encoder polling. Press any key to stop both motors and return.")
    while not msvcrt.kbhit():
        if not exchange(port, "ENC"):
            break
        time.sleep(0.1)
    if msvcrt.kbhit():
        msvcrt.getwch()
    exchange(port, "STOP")


def check_link(port):
    """Confirm both directions without commanding motion."""
    for command in ("STOP", "PING", "STATUS", "ENC", "DIAG"):
        reply = transact(port, command)
        if reply == "ERR STOPPED":
            raise serial.SerialException(f"Rejected {command}")
        print(reply)
        if command == "STATUS" and reply != "OK STATUS PI_OFF":
            raise serial.SerialException("Controller still active")
        if command == "DIAG":
            _, _, period, lt, _, lc, rt, _, rc = map(int, reply.split()[2:])
            if period <= 0 or any((lt, lc, rt, rc)):
                raise serial.SerialException("Outputs not idle")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("port", nargs="?", help="COM port, omit to list ports")
    parser.add_argument("--bt", action="store_true", help="Bluetooth outgoing COM, 9600 baud")
    parser.add_argument("--check", action="store_true", help="Check the link and exit with motors off")
    args = parser.parse_args()
    if not args.port:
        for port in list_ports.comports():
            print(port.device, port.description)
        return
    baud = 9600 if args.bt else 115200
    with serial.Serial(args.port, baud, timeout=0.4 if args.bt else 1, write_timeout=0.3) as port:
        try:
            port.reset_input_buffer()
            if args.bt or args.check:
                check_link(port)
            else:
                exchange(port, "STOP")
            if args.check:
                return
            print("PING | ENC | ENC RESET | ENC STREAM")
            print(f"RPM left right (0 or {MIN_RPM}..{MAX_RPM}, continuous) | STATUS | DIAG: actual/target, error, PWM")
            timeout = "500 ms" if args.bt else "2 s"
            print(f"LEFT n | RIGHT n | FORWARD n | STOP | QUIT   (0..100%, {timeout} timeout per wheel)")
            while True:
                text = input("> ")
                if text.strip().upper() in ("QUIT", "EXIT"):
                    break
                try:
                    command = normalize(text)
                except ValueError as error:
                    print(error)
                    command = "STOP"
                if command == "ENC STREAM":
                    stream(port)
                elif command.startswith("RPM "):
                    import msvcrt
                    if exchange(port, command) and any(map(int, command.split()[1:])):
                        hold_speed(port, msvcrt)
                else:
                    exchange(port, command)
        except (KeyboardInterrupt, EOFError):
            pass
        finally:
            port.write(b"STOP\n")


if __name__ == "__main__":
    try:
        main()
    except serial.SerialException as error:
        raise SystemExit(str(error))
