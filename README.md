# PCStats

Shows live statistics of your Windows PCs on an M5Stack CoreS3 SE, over Wi-Fi.

For each PC: load per CPU core and in total, committed and physical memory, disk and network throughput, GPU load and
video memory, and the busiest programs. The screen updates 30 times a second (the program list once a second).

<p align="center">
  <img src="docs/images/cpu_cores.png" width="260" alt="CPU cores: one bar per core">
  <img src="docs/images/network.png"   width="260" alt="Network throughput, download and upload">
  <img src="docs/images/processes.png" width="260" alt="Table of the busiest programs">
</p>

The pictures are drawn by the firmware's own screen code from real readings of a PC.

The [user guide](https://kbielude.github.io/PCStats/), with pictures of every screen, is also in `docs/` of every checkout
and release.

## What you need

- M5Stack CoreS3 SE and a USB data cable
- One or more 64-bit Windows PCs on the same network as the board (the board uses 2.4 GHz Wi-Fi)

To build it:

- Visual Studio with the C++ desktop workload
- CMake 3.21 or newer
- Arduino IDE (or `arduino-cli` on the `PATH`) with:
  - the **M5Stack** board package (tested with 3.3.10); add
    `https://static-cdn.m5stack.com/resource/arduino/package_m5stack_index.json` to the additional board manager URLs
  - the **M5Unified** and **M5GFX** libraries

## Build and install

Run these in the repository folder:

```
cmake -S . -B build
cmake --build build --config Release
```

The first run downloads GoogleTest for the tests. Add `-DPCSTATS_BUILD_TESTS=OFF` to the first command to skip them.

Collect the PC program, the runtime files it needs and this readme in the `build_final` folder:

```
cmake --install build
```

Connect the board over USB and flash it:

```
cmake --install build --component device
```

The board is expected on `COM3`. For another port, run `set PCSTATS_PORT=COM5` first.

## Release

A release is a folder and a zip with the program, the firmware image for the board, the docs and the licenses. After the
build and `cmake --install build`, run:

```
cmake --install build --component release
```

The result is in `release\PCStats-win64-<commit>`, with the zip and its checksum beside it. Commit first: the name carries
the commit, and `-dirty` marks uncommitted changes. The folder's own readme and `docs/flashing.html` describe how to write
the image to a board without building anything.

## First start

1. On the board, tap your Wi-Fi network and enter its password. The board remembers it.

   <p>
     <img src="docs/images/wifi_network_list.png" width="240" alt="List of Wi-Fi networks with padlocks and signal bars">
     <img src="docs/images/wifi_password.png"     width="240" alt="Password keyboard">
   </p>

2. On the PC, run:

   ```
   build_final\PCStatsConsole.exe
   ```

The program finds the board by itself and the PC appears on the screen. Press Ctrl+C to stop.

To monitor another PC, copy the `build_final` folder to it and run the program there. The board accepts up to four
PCs.

| Option | Effect |
|---|---|
| `--board <ip>` | Connects to the board at this address instead of searching for it |
| `--no-processes` | Does not send the list of running programs |

## Using the screen

| Action | Result |
|---|---|
| Tap a tab at the top | Switches PC |
| Tap an item on the left (drag to scroll) | Switches statistic |
| Tap a graph | Changes its time span: 10 s, 1 min or 5 min |
| Tap **Wi-Fi** | Shows the connection; from there you can change network |

- **PC disconnected:** the PC stopped sending. Its tab turns grey and comes back by itself. If you are looking at
  another PC, the grey tab disappears after 30 seconds.
- **Wi-Fi disconnected:** the board lost the network. It reconnects by itself.

## Troubleshooting

- **Flashing fails:** check the port, and close anything that may be holding it, such as a serial monitor or UPS
  software.
- **The PC program keeps searching:** check that both devices are on the same network, then try `--board <ip>`. The
  board shows its address after you tap **Wi-Fi**.
- **The board cannot find your network:** make sure the router offers it on 2.4 GHz.

## Security

Use it on a network you trust. Traffic is not encrypted and the board does not check who connects, so anyone on the
network can read what your PC sends or show up on the screen. Program names are included unless you pass
`--no-processes`.

PCs are told apart by computer name, so give each a different one.

## Development

```
cmake --build build --config Debug
ctest --test-dir build -C Debug
```

| Folder | Contents |
|---|---|
| `device` | Board firmware |
| `win64` | PC code: `agent` (library) and `console` (program) |
| `protocol` | Messages and networking shared by both |
| `tests` | Tests, which run on the PC |
| `tools` | Scripts, such as screenshots and simulated touches over USB (Python with Pillow and pyserial) |

The screen font is Inter; see `assets/fonts/LICENSE.txt`.

A spare-time project by Dominik Witczak, built with help from Claude AI models.
