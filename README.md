# Smart Greenhouse

An embedded climate-control system for a greenhouse, built on the **SAM3X8E
ARM Cortex-M3** microcontroller (the core of the Arduino Due) and written in
**bare-metal C**. The system autonomously manages light and shade, monitors and
logs temperature, and exposes a keypad + LCD menu for real-time configuration.

> Course project — Computer System Engineering I (DT4012), Halmstad University
> Authors: Mahmod Mohammad & Theodor Johansson · Group 34 · 2025

---

## Overview

The greenhouse runs as a continuous control loop driven by a 1 ms **SysTick**
interrupt that acts as the system's real-time clock. On startup it initialises
the ADC, timers, PWM, and LCD, then loops between refreshing the display and
running the environmental-control routine.

Core behaviour:

- **Automatic lighting & shading** — a photosensor (read through the ADC)
  measures light intensity. During daytime hours (06:00–22:00) the system turns
  on a supplemental **LED** when light is low and opens shading via a **servo
  motor**; outside those hours it closes the shade. This is aimed at regions
  with long dark periods (e.g. Sweden).
- **Temperature monitoring & logging** — ambient temperature is measured via a
  sensor on **PB25** using a Timer Counter capture, converted to Celsius, and
  recorded into a **linked list**. For each day the system tracks the **maximum,
  minimum, and average** temperature, keeping a rolling history of the **last 7
  days** (older entries are overwritten).
- **Configurable limits & alarm** — the user sets min/max temperature bounds. If
  a reading falls outside the range, a **visual alarm** is shown on the LCD and
  stays active until the user manually acknowledges it.
- **Real-time clock** — date and time are maintained in software (with correct
  month-length and leap-year handling) and can be set through the UI.
- **Fast mode** — a simulation mode that accelerates the internal clock so long
  time-based behaviour (daily records, day/night cycles) can be tested quickly.

---

## Hardware

| Component            | Interface | Notes                                         |
| -------------------- | --------- | --------------------------------------------- |
| SAM3X8E (Arduino Due)| —         | ARM Cortex-M3, up to 84 MHz                    |
| Photosensor          | ADC (PA)  | Light-intensity reading, 12-bit, 0–3.3 V       |
| Servo motor          | PWM CH1   | Controls shading position                     |
| LED                  | PIOD      | Supplemental grow light                       |
| Temperature sensor   | PB25      | Read via Timer Counter (TC0) capture          |
| LCD display          | PIOC      | Menu and status output                        |
| Keypad               | PIO       | User input / menu navigation                  |

---

## Keypad controls

| Key | Action                                                        |
| --- | ------------------------------------------------------------- |
| `4` | Configure date and time (move between fields with `*` and `#`) |
| `5` | View the last seven days' temperature records                 |
| `6` | Set maximum / minimum temperature limits                      |
| `7` | Toggle Fast Mode                                              |
| `8` | Display the current temperature limits                        |
| `9` | Show the timestamps of the max / min temperatures             |
| `0` | Return to the main menu                                       |

---

## Project structure

```
Smart Green House_submission/
├── main.c / main.h            # System init, main loop, SysTick RTC,
│                              #   greenhouse control logic, LED/servo/PWM, ADC
├── Temp.c / Temp.h            # Temperature sensor: timer setup, measurement,
│                              #   TC0 interrupt handler
├── Records.c / Records.h      # DateTime (bit-field struct), temperature
│                              #   records, daily max/min/average computation
├── linkedlist.c / linkedlist.h# Linked-list operations for the record buffer
├── Keypad.c / Keypad.h        # Keypad scanning / input
├── Disp.c / Disp.h            # LCD display driver
├── PrintFunction.c / .h       # String/number formatting for the display
├── exceptions.c / exceptions.h# Exception & interrupt handling
├── startup_sam3x.c            # MCU startup (CMSIS)
├── system_sam3x.c / .h        # Clock/system initialisation (CMSIS)
├── cstartup.s                 # Assembly startup
├── at91sam3x8.h, core_cm3.h…  # CMSIS / device headers
└── SmartGreenHouse2.eww       # IAR Embedded Workbench workspace
```

---

## Build & run

This project is built with **IAR Embedded Workbench for ARM (EWARM)** and flashed
to the Arduino Due (SAM3X8E), typically over a J-Link probe.

1. Open `SmartGreenHouse2.eww` in IAR Embedded Workbench.
2. Select the `Debug` configuration and build the project (**Project → Make**).
3. Connect the board and download/flash (**Project → Download and Debug**).
4. The system starts automatically: the LCD shows the main menu, and automatic
   light/temperature control begins running in the background.

> Tip: enable **Fast Mode** (key `7`) to quickly verify the daily records and
> day/night light logic without waiting for real time to pass.

---

## How it works (brief)

- **`SysTick_Handler`** increments the clock every millisecond and raises
  second/minute/hour/day flags, which downstream routines use to schedule
  measurements, logging, and the average-temperature calculation.
- **`GreenHouse()`** is the main state machine: it reads the keypad, switches
  between menu modes (time setup, records, limits, etc.), and otherwise runs the
  automatic control logic.
- **`checkLightAndControlLED()`** reads the photosensor and drives the LED and
  servo based on the time of day and a light threshold.
- **`Measure_Temp()` / `TC0_Handler`** capture the sensor signal timing, which is
  converted to a temperature and stored via the records module.

---

## Notes & limitations

- Timing-critical peripheral access is done through direct register writes, so
  pin assignments are specific to this hardware setup.
- The temperature history is intentionally capped at 7 days to fit the embedded
  memory budget; older records are overwritten in a rolling fashion.
- This is an academic project and is provided as-is for educational reference.
