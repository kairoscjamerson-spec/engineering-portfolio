# Home Control System

> **Portfolio documentation: Kairos C. Jamerson | © 2026 in original contributions.** All rights reserved in my original contributions; collaborator and third-party rights are unaffected. See the [portfolio ownership notice](../README.md).

**Academic laboratory project | Cal State LA | March 26, 2025**

## Objective
In this lab, I worked with a Tiva TM4C microcontroller to simulate basic home automation using switches, LEDs and a buzzer.

## Implementation
- Implemented a doorbell that sounds while its pushbutton is held.
- Programmed a room light that toggles on each button press.
- Implemented a stairwell light controlled by either of two switches.
- Organized the firmware into separate control functions called from a continuous polling loop.

## Testing and troubleshooting
The lab results document the doorbell response, room-light toggling and stairwell-light toggling from either switch. The firmware uses edge detection and state tracking with a nominal 20 ms polling interval. I still need to verify how effectively this handles switch bounce.

## Result
The prototype demonstrated doorbell, room-light and dual-switch stairwell control. My original report identifies power efficiency and switch synchronization as possible improvements.

**Skills:** Embedded C, GPIO, input polling, edge detection, state tracking and functional testing.

**Scope:** Educational low-voltage prototype, not a residential electrical installation. This summary is adapted from my 2025 lab report. [Original hardware photographs](../academic-project-gallery.jpg) are available in the project gallery. Reviewed application source: [`src/main.c`](src/main.c).

## Firmware revision — December 13, 2026
Corrected the LED1 pin comment to PD1. Executable logic is preserved. Static review identified a discrepancy between the documented active-high buzzer and the output level in the pressed branch, and between the room-light falling-edge comment and the raw GPIO transition (low to high). I need to check both against the original wiring before changing the logic. I have not run a new compilation or hardware test.

Target: TM4C1294NCPDT. Course-provided starter material and external headers (TM4C1294NCPDT.h and MyDefines.h) are required; this is not a standalone build package.
