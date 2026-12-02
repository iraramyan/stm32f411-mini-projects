# STM32F411 Musical Buzzer

A bare-metal musical buzzer for the STM32F411 Black Pill. It plays a melody on a passive buzzer using PWM, while three LEDs light up in rotation, one per note.

<img src="./demo.png" width="350">

## How it works

- **Sound:** TIM2 channel 1 generates a 50% duty-cycle PWM on **PA0** (alternate function 1). For each note, the auto-reload register (ARR) is set so the PWM frequency matches the note's pitch.
- **Timing:** TIM5 is a free-running 32-bit counter at 1 MHz and drives a blocking `delay_ms()`.
- **Notes:** the melody is stored in `include/melody.h` as two arrays: note letters (`C D E F G A B`) and durations in milliseconds.
- **Articulation:** each note sounds for 90% of its duration, then the output is silenced for the remaining 10% so repeated notes stay distinct.
- **LEDs:** **PA1, PA2, PA3** are toggled in a rotating pattern, one LED per note.

### Frequency math

Both timers run from the 16 MHz internal oscillator (HSI) with a prescaler of 15, giving a 1 MHz timer clock:

```
ARR = 1,000,000 / note_frequency - 1
CCR1 = ARR / 2
```

| Note | C | D | E | F | G | A | B |
|------|-----|-----|-----|-----|-----|-----|-----|
| Hz | 262 | 294 | 330 | 349 | 392 | 440 | 494 |

Only the 7 natural notes of one octave are used. The melody was extracted from a solo vocal line.

## Hardware

| Part | Connection |
|------|------------|
| STM32F411 Black Pill | |
| Passive buzzer | PA0 to buzzer +, buzzer - to GND |
| LED 1 | PA1 (through a resistor) to GND |
| LED 2 | PA2 (through a resistor) to GND |
| LED 3 | PA3 (through a resistor) to GND |
| ST-Link V2 | SWD for flashing |

Use a **passive** buzzer. An active buzzer has its own oscillator and will only produce a single fixed tone.

## Project structure

```
.
├── main.c            # melody playback loop, note-to-ARR conversion
├── timer.c           # TIM2 (PWM) and TIM5 (delay) setup, delay_ms()
├── gpio.c            # pin setup and rotating LED helpers
├── startup.s         # vector table and reset handler
├── linker.ld         # memory layout (512K flash, 128K RAM)
├── Makefile
└── include/
    ├── registers.h   # raw register addresses
    ├── timer.h
    ├── gpio.h
    └── melody.h      # notes[] and durations[] arrays
```

## Build and flash

Requirements: `arm-none-eabi-gcc` toolchain, `make`, and `stlink` (for `st-flash`).

On Arch Linux:

```sh
sudo pacman -S arm-none-eabi-gcc arm-none-eabi-newlib stlink
```

Then:

```sh
make          # builds firmware.elf and firmware.bin
make flash    # writes firmware.bin to 0x08000000 via ST-Link
make clean    # removes build artifacts
```

The melody plays once after reset (or power-up). Press the reset button to hear it again.

## Changing the melody

Edit `include/melody.h`:

1. Set `MELODY_LEN` to the number of notes.
2. Fill `notes[]` with letters from `C D E F G A B`.
3. Fill `durations[]` with each note's length in milliseconds.

## Limitations

- Single octave, natural notes only.
- No rests: every entry in the arrays is a note.
- Playback is blocking and runs once, with no interrupts.
- Assumes the default 16 MHz HSI clock; if you change the system clock, adjust the prescalers.

## Upcoming improvements

- Function to convert any MIDI file to the right format of notes
