# MotivatR desk pet

For the STM32F072CBT6 on [MotivatR](https://github.com/willybilly31/MotivatR).
Use MotivatR-128x32.bin for 128×32 or MotivatR-128x64.bin for 128×64 (centered graphics). Both require an I2C SSD1306 at 0x3C or 0x3D.
Check your module before flashing. The README says 0.96 inch and the PCB footprint says 0.91 inch.

| Button | Action |
|---|---|
| SW1 (PB0) | Show the next message |
| SW2 (PB1) | Start, pause or resume a 25-minute session. Start again after completion. |
| SW3 (PB2) | Stop and reset the timer |
| SW4 (NRST) | Restart the board |
| SW5 (BOOT0) | Hold during reset to enter the bootloader |

The ghost blinks every four seconds. The piezo on PA6 chirps on SW2 and sounds longer at zero.
The timer uses the internal clock and may drift. Pausing drops the current partial second.
Power loss clears the session.

## Flash over USB

1. Connect the board with a USB data cable. Hold SW5, press and release SW4, then release SW5.
2. Open STM32CubeProgrammer, select USB, refresh and connect to the DFU device.
3. In Erasing & Programming, choose the .bin matching your display. Set the start address to 0x08000000 and enable verification. Programming replaces the existing application.
4. Start programming. After verification, disconnect in the app and tap SW4 with SW5 released.
5. Check for READY and 25:00. Press SW2, wait a few seconds, pause and try SW1 and SW3.

If the screen stays blank, check U4 in order from pin 1 (GND, 3.3 V, SCL on PB8, SDA on PB7). Check that the module has I2C pull-ups to 3.3 V. The firmware enables weak internal pull-ups.

## C++17 source

This is bare-metal C++ for the custom STM32F072CBT6 board. It includes its own startup code and drivers. No Arduino libraries are required.
Edit FOCUS_SECONDS and messages near the top of main.cpp. Keep each message to 15 uppercase letters or spaces.
The board uses PB7 for SDA and PB8 for SCL. The three buttons pull low. SysTick samples them every millisecond and drives the 2 kHz piezo signal.

Run `make -B all` with GNU Make and the Arm GNU Toolchain to rebuild both images. Run `make test` with a desktop C++17 compiler for the logic tests.
The supplied images were compiled with Clang for Cortex-M0. The GNU rebuild and the physical board have not been tested.
