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
