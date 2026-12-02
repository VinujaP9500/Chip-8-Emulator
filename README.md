# CHIP-8 Emulator in C

A fully functional CHIP-8 virtual machine and emulator built from scratch in C using SDL2 for graphics rendering and keyboard input.

<img width="964" height="522" alt="image" src="https://github.com/user-attachments/assets/cd3aa5b9-91d2-4a1f-920e-024acff904b8" />

## Features

* **Complete Instruction Set:** Implements all 35 standard CHIP-8 opcodes using bitwise decoding.
* **Virtual Hardware Architecture:**
  * 4KB (4,096 bytes) of virtual RAM with built-in hexadecimal fontset (`0`–`F`) loaded at `0x50`.
  * 16 8-bit general-purpose registers (`V0`–`VF`), a 16-bit Index register (`I`), and a Program Counter (`PC`) starting at `0x200`.
  * 16-level call stack with Stack Pointer (`SP`) for nested subroutines.
  * 60Hz `delay_timer` and `sound_timer` decremented independently of CPU execution speed.
* **Graphics & Input:**
  * `64x32` monochrome display scaled to `640x320` via SDL2 texture rendering.
  * XOR-based sprite drawing with hardware pixel collision detection (`VF` flag).
  * Full 16-key hexadecimal keypad mapped to a standard QWERTY keyboard.

## Prerequisites

You need `gcc` and the **SDL2 development library** installed.

**Ubuntu / Debian:**
```bash
sudo apt update
sudo apt install build-essential libsdl2-dev
```

## Build & Run

**Clone the repository:**
```bash
    git clone [https://github.com/VinujaP9500/Chip-8-Emulator.git](https://github.com/Vinujap9500/Chip-8-Emulator.git)
    cd Chip-8-Emulator
```
**Compile the source code:**
```bash
    gcc main.c chip8.c -lSDL2 -o chip8
```
**Run a .ch8 ROM:**
```bash    
    ./chip8 Games/dinorun.ch8
```
    * (Note: ROM files are not included in this repository. Public domain and homebrew CHIP-8 ROMs can be found in the CHIP-8 Archive.)

## Controls

The original 16-key CHIP-8 hexadecimal keypad is mapped to the left side of a QWERTY keyboard:

    
    CHIP-8 Keypad	   Keyboard Key
    1 2 3 C	         1 2 3 4
    4 5 6 D	         Q W E R
    7 8 9 E	         A S D F
    A 0 B F	         Z X C V

## Project Structure

* `main.c` — SDL2 window/renderer setup, 60Hz main loop, and input polling
* `chip8.h` — CPU struct definition and function prototypes
* `chip8.c` — Memory initialization, ROM loader, and fetch-decode-execute cycle
* `README.md` — Project documentation

## Future Improvements

Add SDL2 audio callback to generate a square-wave beep when sound_timer > 0.
Add a CLI flag to dynamically adjust CPU cycles-per-frame for older 1970s ROMs vs. modern Octo ROMs.
