# Matrix Keypad and LCD Interface

> **Portfolio documentation: Kairos C. Jamerson | © 2026 in original contributions.** All rights reserved in my original contributions; collaborator and third-party rights are unaffected. See the [portfolio ownership notice](../README.md).

**Academic laboratory project | Cal State LA | April 21, 2025**

## Objective
In this lab, I worked with a 4×4 matrix keypad and a 16×2 character LCD connected to a TI Tiva LaunchPad.

## Implementation
- Scanned keypad rows and columns through GPIO.
- Used a character lookup table to decode keypresses.
- Updated the LCD with numeric input and implemented special-key functions: `*` multiplies the value by 100 and `#` resets it to zero.
- Used input state tracking to avoid unintended repeated keypresses.

## Testing and troubleshooting
Resolved initial keypad debouncing problems through state tracking and addressed LCD timing synchronization with delays.

## Result
The lab demonstration showed keypad decoding, real-time numeric display and the special-key responses.

**Skills:** Embedded C, GPIO, matrix scanning, LCD interfacing, lookup tables, input handling and hardware/software debugging.

**Scope:** Educational laboratory prototype. This summary is adapted from my 2025 lab report. [Original hardware photographs](../academic-project-gallery.jpg) are available in the project gallery. Full source code is not currently published.

## Firmware review — December 13, 2026
Reviewed the application source and corrected the pin assignment documentation. The four keypad columns use active-low inputs with internal pull-ups; rows are driven low individually during scanning. The application suppresses repeated held keys and uses a uint16_t numerical accumulator, which can wrap when input exceeds 65,535. Multi-key behavior and timing remain unverified. The review did not change the executable code. I have not run new hardware tests. Source depends on course-provided MyDefines.h and ez1294.h and the device header.
