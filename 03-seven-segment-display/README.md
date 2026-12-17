# Seven-Segment Display and Counter

> **Portfolio documentation: Kairos C. Jamerson | © 2026 in original contributions.** All rights reserved in my original contributions; collaborator and third-party rights are unaffected. See the [portfolio ownership notice](../README.md).

**Academic laboratory project | Cal State LA | April 14, 2025**

## Objective
The goal of this lab was to interface a single-digit seven-segment display with a TI Tiva LaunchPad and implement a hexadecimal counter.

## Implementation
- Used GPIO output bitmasks and a lookup table to display digits 0–9 and letters A–F.
- Implemented pushbutton-controlled increment (SW2) and reset (SW1) functions.
- Used edge detection to distinguish individual button presses.

## Testing and troubleshooting
During the lab, segment misalignment was corrected by checking the GPIO bitmask patterns. The code uses a nominal 20 ms polling delay; this is not a verified debounce filter. Switch-bounce rejection has not been independently measured.

## Result
The original April 2025 lab report, pages 5–9, documents all 16 hexadecimal display states (0–F) and the reset-to-zero demonstration with hardware photographs. These are historical laboratory results, not a new bench test.

**Skills:** Embedded C, GPIO, bitwise operations, lookup tables, display interfacing and debugging.

**Scope:** Educational laboratory prototype. This summary is adapted from my 2025 lab report. [Original hardware photographs](../academic-project-gallery.jpg) are available in the project gallery. Reviewed application source: [`src/main.c`](src/main.c).

## Firmware revision — December 13, 2026
Updated three comments to clarify the hexadecimal lookup table, reset and increment operations. Executable logic is preserved. Static review confirms the counter stays within the lookup table range and the decimal point remains off. I have not run a new compilation or hardware test.

Target: TM4C1294NCPDT. Course-provided starter material and external headers (TM4C1294NCPDT.h and MyDefines.h) are required; this is not a standalone build package.

## Documentation review — December 16, 2026
The two source screenshots on page 10 of the original report overlap at lines 45–57. They show the same code, not duplicate executable statements. The published `main.c` contains one switch-handling block and an explicit `count = 0` wrap assignment. The switch variables are C `bool` values; assigning a nonzero GPIO bitmask converts it to true. The active-low switches use pull-ups, so a zero input represents a press. No executable code was changed during this review. The original report's debounce wording is clarified above; no new compile or hardware validation was performed.
