# Home Control System

**Academic laboratory project | Cal State LA | March 26, 2025**

## Objective
Use a Tiva TM4C microcontroller to simulate basic home automation through switches, LEDs and a buzzer.

## Implementation
- Implemented a doorbell that sounds while its pushbutton is held.
- Programmed a room light that toggles on each button press.
- Implemented a stairwell light controlled by either of two switches.
- Organized the firmware into separate control functions called from a continuous polling loop.

## Testing and troubleshooting
Verified the doorbell response, room-light toggling and stairwell-light toggling from either switch. Addressed switch debouncing using edge detection and state tracking.

## Result
Demonstrated functional doorbell, room-light and dual-switch stairwell control. The report identifies power efficiency and switch synchronization as possible improvements.

**Skills:** Embedded C, GPIO, input polling, edge detection, state tracking and functional testing.

**Scope:** Educational low-voltage prototype, not a residential electrical installation. This summary is adapted from my 2025 lab report. [Original hardware photographs](../academic-project-gallery.jpg) are available in the project gallery. Full source code is not currently published.
