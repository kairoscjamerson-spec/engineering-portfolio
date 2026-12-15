# Project 001 — Dual-Axis Solar Tracking System: Development Log

> **Portfolio documentation: Kairos C. Jamerson | © 2026 in original contributions.** All rights reserved in original contributions; manufacturer documentation, course examples, commercial kit designs and other third-party material retain their respective rights. See the [portfolio ownership notice](../README.md).

**Notebook started:** December 14, 2026  
**Log revision:** 01 — December 15, 2026  
**Platform:** KEYESTUDIO KS0530 Arduino solar tracking kit  
**Status:** Foundational lesson review and independent control-design exercises in progress

## Purpose and evidence

This log consolidates handwritten notebook entries dated December 14, the subsequent tutoring/design session, and a technical review of those entries. The notebook records predictions, explanations, questions, calculations and a conceptual power-system sketch. It is evidence of study and developing design reasoning, not a verified bench-test report. The kit lessons are manufacturer-provided examples; the independent project concerns developing and validating original tracking logic rather than reproducing the supplied final program. No completed firmware, confirmed hardware measurements, or successful integrated tracking demonstration is claimed.

## December 14 — Foundational experiments and lesson review

| Lesson / notebook entry | Work documented | Relevance to the tracker |
| --- | --- | --- |
| 1.1–1.2 — Digital output and blinking | LED on/off states, slow and fast blinking, nominal period, frequency and duty cycle | Output control and timing |
| 2.1–2.2 — LED brightness | Increasing/decreasing PWM values, fast and slow fading, interpretation of a for loop; flagged as important for later study | Incremental control, PWM and timing |
| 3.1–3.2 — Button input and LED control | Predicted that a pressed button would read low; related input state to an LED output | Reading sensors and making conditional decisions |
| 4.1–4.2 — Passive buzzer | Named pin D6, output configuration, tone frequency, millisecond delays and musical note sequences | Pin mapping, control signals and timing |
| 5 — LCD1602 | Studied I2C LCD library, text output and cursor position; noted two lines of example text | Displaying sensor readings and diagnostics |
| 6 — Photosensitive sensor | Described a darkness-activated LED example and its response to light | Relative light sensing for tracking |
| 7 — Temperature and humidity | Recognized environmental sensing and proposed temperature-based control as another application | Environmental monitoring and possible additional system functionality |
| 8 — Digital light intensity | Recorded uncertainty about the sensor's role and relationship to LCD brightness; hypothesized it measures light values | Quantitative ambient-light monitoring |
| 9 — Servo positioning | Sketched five angles and corresponding pulse widths; annotated a servo-control function call | Actuator positioning and control signals |
| 10 — Solar charging | Identified need for battery storage and sketched the panel, charge module, battery and phone-output path | Understanding power generation, storage and conversion |

### 1 — Timing calculations

The notebook lists a nominal blink cycle of two seconds, a frequency of 0.5 Hz and a duty cycle of 50%. These values are internally consistent for a one-second on interval and a one-second off interval:

- Period: T = t_on + t_off = 2 s
- Frequency: f = 1 / T = 0.5 Hz
- Duty cycle: D = (t_on / T) × 100 = 50%

These are calculated values, not instrument readings. The notebook's HIGH = on and LOW = off description is appropriate for an active-high LED circuit, but output polarity depends on wiring.

### 2 — Incremental PWM and loop reasoning

The notebook analyzes a for-loop beginning at zero, testing whether the value is less than 255, and incrementing by one each iteration. Its intended use is an LED brightness ramp. The original notes reverse the inequality in their written explanation; the correction is recorded below.

On a typical Arduino Uno PWM-capable pin, analogWrite accepts an 8-bit duty-cycle command (0–255). A gradual change in that command changes the average delivered output; the pin is still switching digitally rather than generating a continuously variable DC voltage. A delay between updates changes the ramp's speed, not necessarily the PWM carrier frequency.

### 3 — Button logic

The notebook predicts a pressed button producing a zero and then controlling an LED. This introduces the distinction between an input's electrical logic level and the output action chosen in firmware. An active-low button can be read as LOW when pressed, while the program may turn an active-high LED on by writing HIGH to its separate output pin. Actual polarity must be checked against the module and circuit.

### 4 — Buzzer and software timing

The notebook explains a named buzzer pin, using a preprocessor definition to associate it with D6, and configuring that pin as an output. It includes the example calls tone(buzzer, 262) and delay(250), then a handwritten correction recognizing that the tone parameter changes pitch rather than volume. The 262 Hz command is a frequency; 250 ms is 0.25 s. Musical note sequences illustrate the relationship between frequency, duration and output control.

### 5 — LCD interface

The notebook records LiquidCrystal_I2C.h, lcd.print(), and lcd.setCursor(0,0) / lcd.setCursor(0,1). In the referenced 1602 display example, the first cursor coordinate is the column and the second is the row; the two commands target the first column of the first and second rows. I2C provides a serial communication interface to the display module. The specific library is used by this example; not every LCD requires it.

### 6–8 — Light and environmental sensors

Lesson 6 introduces a photosensitive input and a programmed LED response to darkness. Lesson 7 introduces temperature and relative humidity (DHT11). Lesson 8 is the BH1750 digital light-intensity module, identified by checking the kit documentation; the notebook initially expressed uncertainty about this part. The BH1750 reports ambient light intensity in lux over I2C. It does not dim an LCD by itself; firmware could use its readings to control a separate brightness output if supported. The four directional light sensors and the ambient-light intensity module should not be treated as interchangeable without checking the hardware interfaces.

### 9 — Servo control

The notebook sketches the following nominal angle/pulse-width relationship from the kit lesson:

| Commanded angle | Illustrative pulse width |
| --- | ---: |
| 0° | 0.5 ms |
| 45° | 1.0 ms |
| 90° | 1.5 ms |
| 135° | 2.0 ms |
| 180° | 2.5 ms |

The notebook also annotates servopulse(servoPin, 0) as a zero-degree command: the first argument identifies the signal pin, and the second requests the target angle in the kit's helper-function example. This is a lesson-specific function, not a universal Arduino built-in. The nominal pulse repetition period in the kit lesson is approximately 20 ms. Neither the physical angle nor the safe endpoint pulse widths have been measured; the installed mechanism may have a narrower safe operating range.

### 10 — Power-system concept

The notebook correctly distinguishes a solar panel from energy storage and sketches an energy path involving the panel, charge module, rechargeable cell and separate phone charging module. The following conceptual diagram restates the sketch, not an as-built wiring schematic:

```mermaid
flowchart LR
    A[Sunlight] --> B[Solar panel]
    B --> C[Compatible solar / USB charging module]
    D[Micro USB input] --> C
    C --> E[Rechargeable 18650 cell]
    E --> F[Separate regulated 5 V boost module]
    F --> G[Compatible demonstration load]
    C --> H[Tracker power output]
```

The kit describes a nominal 3.7 V rechargeable 18650 cell, a charging module with solar or Micro USB input, and a separate regulated phone-output boost module. Its phone-charging demonstration is specified for compatible Android devices, not iOS, and is not intended as a regular phone power supply. The notebook's general claim that battery voltage must exceed device voltage is incomplete: a boost converter can raise voltage and a charging circuit must regulate voltage and current to the battery's requirements. No battery charging, solar output, phone charging or load measurements have been verified. A compatible cell, correct polarity, suitable protection and adherence to the manufacturer instructions are required before energizing the system.

## December 15 — Independent control design

### Sensor comparison and axis separation

- Initially reasoned about four corner sensors by combining readings on opposing sides.
- Identified that horizontal and vertical decisions should be independent: each axis compares the relevant opposing inputs and can hold or move without requiring the other axis to move.
- Revised the model to reflect the recorded hardware's left/right/front/back sensor arrangement rather than assuming four diagonal corner sensors.
- Explored increasing or decreasing the servo's stored position in small steps, based on the sign of the light imbalance.
- Worked on a conceptual lower position limit and considered 0–180° as provisional horizontal bounds. These are mathematical design limits, not confirmed mechanical travel limits.
- Began reasoning about a deadband around the balance point so small sensor differences do not cause constant movement.

Recorded (not bench-verified) interface:

| Input or output | Pin | Candidate startup angle |
| --- | --- | --- |
| Left light sensor | A0 | — |
| Right light sensor | A1 | — |
| Back light sensor | A2 | — |
| Front light sensor | A3 | — |
| Lower servo | D9 | 90° |
| Upper servo | D10 | 10° |

Direction convention, sensor polarity, actual wiring and safe mechanical bounds remain open verification items. No final sensor-reading code or integrated controller is claimed.

### Current stopping point — deadband exercise

A preliminary tolerance of 20 ADC counts has been proposed. Starting from a conceptual horizontal servo position of 90°, determine whether each pair calls for increasing the position, decreasing it, or holding it. Movement is considered only when the absolute difference exceeds 20; the correct physical movement sign must be verified independently.

| Case | East reading | West reading | Learner decision |
| --- | ---: | ---: | --- |
| A | 510 | 500 | Pending |
| B | 540 | 500 | Pending |
| C | 480 | 520 | Pending |
| D | 520 | 500 | Pending |

This exercise is deliberately left unsolved so that the learner can continue reasoning independently. The numbers are hypothetical inputs, not measured ADC values.

## Technical review — corrections to the original notebook

These are retrospective clarifications, not claims that the learner has already demonstrated mastery of the corrected concepts.

| Original idea or uncertainty | Technical clarification |
| --- | --- |
| Loop condition described as zero being greater than 255 | The written condition value < 255 means the loop continues while the value is below 255; with an integer starting at zero and incrementing by one, the body executes for 0–254, not 255. |
| All written code goes through pin D6 | Only operations targeting D6 affect that pin; the CPU executes the program separately from the GPIO peripheral. |
| Tone parameter controls volume | tone's frequency parameter specifies pitch in hertz, not volume; the notebook later recognizes this distinction. |
| delay keeps executing the previous line | delay blocks normal foreground progression for the specified time; an already configured output or hardware/interrupt-driven tone can continue without re-executing the previous instruction. |
| A photosensitive sensor is like a miniature solar panel | A photosensor detects incident light through an electrical response; a photovoltaic panel is designed to deliver electrical power. The LED behavior is determined by the sensing circuit and firmware. |
| Lesson 8 possibly controls LCD brightness | The BH1750 measures ambient light; an LCD displays data and requires a separate control mechanism to change its brightness. |
| Servo angle equals measured position | Commanded angle and actual shaft/mechanism position can differ; calibration and safe travel tests are required. |
| Battery must always exceed device voltage | Voltage conversion and regulated charging determine compatibility; a higher battery voltage is not universally required. |

## Validation plan and evidence status

- [ ] Complete the deadband reasoning exercise and explain decisions independently.
- [ ] Write and review sensor acquisition and axis-control logic.
- [ ] Confirm actual sensor arrangement, polarity and ADC behavior under controlled light.
- [ ] Verify each servo independently and record safe physical travel limits.
- [ ] Verify direction of movement for each sensor imbalance.
- [ ] Test near-balance behavior, threshold boundaries and travel limits.
- [ ] Compare predictions against observed hardware behavior; document faults and revisions.
- [ ] Record charging and regulated-output measurements only with compatible equipment and safe test procedures.
- [ ] Publish reviewed original firmware and verified evidence as development continues.

## References and attribution

- Primary evidence: Kairos C. Jamerson's handwritten Project 001 notebook, entries dated December 14, 2026, and December 15 tutoring/design exercises. Original notebook photographs are retained privately; this entry summarizes them.
- [KEYESTUDIO KS0530 official lesson index](https://docs.keyestudio.com/projects/KS0530/en/latest/index.html) — component lesson context and identification of DHT11/BH1750.
- [Lesson 9: Servo motor](https://docs.keyestudio.com/projects/KS0530/en/latest/lessons/16_Lesson_9_Servo_Motor.html) — nominal pulse control reference.
- [Lesson 10: Charging principle](https://docs.keyestudio.com/projects/KS0530/en/latest/lessons/17_Lesson_10_Charging_Principle.html) — kit power-system reference and limitations.
- Technical corrections in this entry are review notes; manufacturer sample code is not republished.

**Next session:** Continue from the deadband exercise; do not advance to integrated firmware or claim hardware validation before the corresponding work is performed.
