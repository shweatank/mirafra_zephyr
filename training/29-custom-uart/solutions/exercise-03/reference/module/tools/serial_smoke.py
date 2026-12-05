#!/usr/bin/env python3
"""Run command/response checks against a flashed board using a 3.3V USB-TTL UART."""
import argparse
import time
import serial


def exchange(port, command, expected_prefix):
    port.reset_input_buffer()
    port.write((command + "\n").encode("ascii"))
    port.flush()
    end = time.monotonic() + 3
    while time.monotonic() < end:
        line = port.readline().decode("ascii", errors="replace").strip()
        if line.startswith(expected_prefix):
            print("PASS", command, "=>", line)
            return line
    raise RuntimeError("No expected response to " + command)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", required=True,
                        help="e.g. /dev/ttyUSB0, /dev/cu.usbserial-XXXX or COM5")
    parser.add_argument("--baud", type=int, default=115200)
    args = parser.parse_args()
    with serial.Serial(args.port, args.baud, timeout=0.3,
                       write_timeout=2, rtscts=False, dsrdtr=False) as port:
        time.sleep(0.2)
        exchange(port, "PING", "PONG")
        info = exchange(port, "INFO", "INFO ")
        if "requested=" + str(args.baud) not in info:
            raise RuntimeError("Board baud metadata differs from host settings")
        exchange(port, "ECHO TechDhaba", "ECHO TechDhaba")
        exchange(port, "STATS", "STATS ")
        exchange(port, "x" * 100, "ERR line too long")
        exchange(port, "PING", "PONG")


if __name__ == "__main__":
    main()
