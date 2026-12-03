"""Saves screens of the firmware as PNG files, pulled over USB.

Usage: python tools/capture_screen.py OUTPUT_DIR [--port COM3] [--screens 0 1 2] [--panel]   (needs Pillow, pyserial)
--panel shows each screen and reads it back from the display, instead of taking the drawn frame.
"""
import argparse
import pathlib
import time

import serial
from PIL import Image

HEADER_TAG = b"PCSHOT "


def open_port(name):
    port         = serial.Serial()
    port.port    = name
    port.timeout = 1
    port.dtr     = False
    port.rts     = False
    port.open()

    return port


def read_header(port, screen_index, from_panel):
    deadline = time.monotonic() + 15
    request  = chr(ord("a") + screen_index) if from_panel else str(screen_index)

    # The board may restart when the port opens, so repeat the request until it answers.
    while time.monotonic() < deadline:
        port.reset_input_buffer()
        port.write(request.encode())

        line  = port.readline()
        start = line.find(HEADER_TAG)

        if start >= 0:
            width, height = line[start + len(HEADER_TAG):].split()

            return int(width), int(height)

    raise RuntimeError(f"no answer for screen {screen_index}")


def capture(port, screen_index, from_panel):
    width, height = read_header(port, screen_index, from_panel)
    n_bytes       = width * height * 2
    data          = bytearray()
    deadline      = time.monotonic() + 15

    while len(data) < n_bytes and time.monotonic() < deadline:
        data += port.read(n_bytes - len(data))

    if len(data) != n_bytes:
        raise RuntimeError(f"screen {screen_index}: got {len(data)} of {n_bytes} bytes")

    image  = Image.new("RGB", (width, height))
    pixels = []

    for offset in range(0, n_bytes, 2):
        value = (data[offset] << 8) | data[offset + 1]

        pixels.append((((value >> 11) & 0x1F) * 255 // 31,
                       ((value >> 5)  & 0x3F) * 255 // 63,
                       (value         & 0x1F) * 255 // 31))

    image.putdata(pixels)

    return image


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("output_dir", type=pathlib.Path)
    parser.add_argument("--port", default="COM3")
    parser.add_argument("--screens", type=int, nargs="+", default=[0, 1, 2, 3, 4])
    parser.add_argument("--panel", action="store_true")
    arguments = parser.parse_args()

    arguments.output_dir.mkdir(parents=True, exist_ok=True)

    with open_port(arguments.port) as port:
        for screen_index in arguments.screens:
            path = arguments.output_dir / f"screen_{screen_index}.png"

            capture(port, screen_index, arguments.panel).save(path)
            print(path)


if __name__ == "__main__":
    main()
