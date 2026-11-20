# Mini Project 1: UART Terminal LED Controller

This mini project uses the **UART** communication protocol to control an LED through the terminal. More specifically, you can turn an LED on and off by typing 1 and 0 respectively. In case of any other input, the terminal will produce a message.

![demo](./assets/demo.gif)

## Technical Overview

The project is written in C using bare-metal programming. It includes startup code (**startup.s**) and linker script (**linker.ld**), clock configuration (**clock.c**, **clock.h**), register definitions (**registers.h**), main logic file (**main.c**) and a **Makefile** to simplify building process. 

## Package Requirements:
`arm-none-eabi-gcc`
`arm-none-eabi-gdb`
`openocd`
`picocom`

## Hardware Requirements:
- STM32F411 Black Pill
- ST-Link V2
- Breadboard
- 1x LED
- 1x Resistor (220Ω-330Ω)
- UART to USB adapter
- Jumper wires as needed

## Getting Started

1. Get a copy of the project

```bash
git clone https://github.com/iraramyan/stm32f411-mini-projects.git
cd stm32f411-mini-projects/uart-terminal-led-controller
```

2. Build the circuit

Connect the following pins:

| Pin | Component |
|----------|-----------|
| PA0 | LED |
| PA2 (USART2_TX) | RXD of the adapter |
| PA3 (USART2_RX) | TXD of the adapter |
| GND | GND of the adapter |

Connect the LED in series with the 220–330Ω resistor to limit current.
Make sure your USB-to-UART adapter uses 3.3V logic levels. Do not connect 5V UART signals directly to the STM32 pins.
Make sure the LED has the correct polarity.

![circuit](./assets/circuit.jpg)

3. Build and flash the program

  In the project directory, run:
  ```bash
  make
  ```

  Start the OpenOCD server:
  ```bash
  openocd -f interface/stlink.cfg -f target/stm32f4x.cfg```
  
  In another terminal, connect GDB
  ```bash
  arm-none-eabi-gdb firmware.elf
  ```
  
  Flash the firmware in GDB
  ```bash
  target extended-remote localhost:3333
  monitor reset halt
  load
  monitor reset run
  ```

4. Plug the UART to USB adapter into the computer and find its name
   ```bash
   ls /dev/ttyUSB*
   ```

   You should see something like `/dev/ttyUSB0`.

6. Start a picocom session, replacing the device name with yours
   ```bash
   sudo picocom -b 5000 /dev/ttyUSB0
   ```

Done, now you can play with the LED using your computer!
