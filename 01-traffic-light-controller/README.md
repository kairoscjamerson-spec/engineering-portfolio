# Street Traffic Light Controller

> **Portfolio documentation: Kairos C. Jamerson | © 2026 in original contributions.** All rights reserved in my original contributions; collaborator and third-party rights are unaffected. See the [portfolio ownership notice](../README.md).

**Academic laboratory project | Cal State LA | March 5, 2025**

## Objective
The goal of this lab was to build a microcontroller-controlled LED prototype for a two-direction intersection.

## Implementation
- Programmed North–South and East–West signal sequences in embedded C.
- Used GPIO outputs to control red, yellow and green LEDs.
- Implemented timed transitions, including a blinking yellow phase.

## Testing and troubleshooting
My original lab report documents both directional cycles, including testing and adjustments for timing accuracy and LED wiring.

## Result
The lab demonstration showed the programmed traffic signal sequences working on the prototype. Each direction used a documented 10-second green interval and 3-second steady yellow interval followed by two blinks.

**Skills:** Embedded C, GPIO, circuit assembly, timing control, functional testing and debugging.

**Scope:** Educational prototype; not a field-deployed traffic controller. This summary is adapted from my 2025 lab report. [Original hardware photographs](../academic-project-gallery.jpg) are available in the project gallery. The reviewed application source is available in [`src/main.c`](src/main.c).

## Firmware revision — December 13, 2026
- Corrected four comments describing active-low red LED polarity.
- Preserved executable logic, GPIO configuration and software delays.
- The hardware demonstration took place in the 2025 lab. I have not run a new compilation or bench test.

The application targets the TM4C1294NCPDT and uses course-provided starter material. This is a partial source release: the device header, MyDefines.h, TrafficLED.h and associated function implementations are required to build it and are not included in this release.

Next, I'd like to replace the software delays with hardware-timer-based timing and verify the intervals on the bench.

### Supporting source review
The December source review compared the original `TrafficLED.c` and `TrafficLED.h` with the application sequence. Each direction has a nominal 10-second green, 3-second steady yellow, two 500 ms on/off yellow blinks, and a 1-second all-red interval. The nominal complete cycle is 32 seconds. No functional changes were identified as necessary in the supporting functions during static review. Supporting files remain unpublished pending confirmation of redistribution permissions.
