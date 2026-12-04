"""Drives the firmware over USB: screenshots, simulated touches and a dropped Wi-Fi link.

Usage: python tools/remote_control.py OUTPUT_DIR [--port COM3] [--screens 0 1 2 3 4] [--panel]   (needs Pillow, pyserial)
Saves the listed screens as PNG files; --panel shows each one and reads it back from the display.
"""
import argparse
import pathlib
import time

import serial
from PIL import Image

FRAME_TAG  = b"PCSHOT "
SCREEN_TAG = b"PCSCREEN "
TIME_TAG   = b"PCTIME "
TIMEOUT_S  = 15


class Board:
    def __init__(self, port_name):
        self.port         = serial.Serial()
        self.port.port    = port_name
        self.port.timeout = 1
        self.port.dtr     = False
        self.port.rts     = False
        self.port.open()

        # The board may restart when the port opens, so ask until it answers.
        self.query_screen()

    def __enter__(self):
        return self

    def __exit__(self, *_):
        self.port.close()

    def capture_frame(self, screen_index):
        return self._read_image(f"F {screen_index}")

    def capture_panel(self):
        return self._read_image("C")

    def drop_wifi(self):
        self._send("W")

    def query_render_time_us(self):
        return int(self._request("T", TIME_TAG)[0])

    def query_screen(self):
        return int(self._request("Q", SCREEN_TAG)[0])

    def show_screen(self, screen_index):
        self._send(f"G {screen_index}")

    def touch_down(self, x, y):
        self._send(f"D {x} {y}")

    def touch_up(self):
        self._send("U")

    def _read_image(self, command):
        width, height = (int(value) for value in self._request(command, FRAME_TAG))
        n_bytes       = width * height * 2
        data          = bytearray()
        deadline      = time.monotonic() + TIMEOUT_S

        while len(data) < n_bytes and time.monotonic() < deadline:
            data += self.port.read(n_bytes - len(data))

        if len(data) != n_bytes:
            raise RuntimeError(f"{command}: got {len(data)} of {n_bytes} bytes")

        pixels = []

        for offset in range(0, n_bytes, 2):
            value = (data[offset] << 8) | data[offset + 1]

            pixels.append((((value >> 11) & 0x1F) * 255 // 31,
                           ((value >> 5)  & 0x3F) * 255 // 63,
                           (value         & 0x1F) * 255 // 31))

        image = Image.new("RGB", (width, height))
        image.putdata(pixels)

        return image

    def _request(self, command, tag):
        deadline = time.monotonic() + TIMEOUT_S

        while time.monotonic() < deadline:
            self.port.reset_input_buffer()
            self._send(command)

            line  = self.port.readline()
            start = line.find(tag)

            if start >= 0:
                return line[start + len(tag):].split()

        raise RuntimeError(f"no answer to {command!r}")

    def _send(self, command):
        self.port.write((command + "\n").encode())


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("output_dir", type=pathlib.Path)
    parser.add_argument("--port", default="COM3")
    parser.add_argument("--screens", type=int, nargs="+", default=[0, 1, 2, 3, 4])
    parser.add_argument("--panel", action="store_true")
    arguments = parser.parse_args()

    arguments.output_dir.mkdir(parents=True, exist_ok=True)

    with Board(arguments.port) as board:
        for screen_index in arguments.screens:
            path = arguments.output_dir / f"screen_{screen_index}.png"

            if arguments.panel:
                board.show_screen(screen_index)

                image = board.capture_panel()
            else:
                image = board.capture_frame(screen_index)

            image.save(path)
            print(path)


if __name__ == "__main__":
    main()
