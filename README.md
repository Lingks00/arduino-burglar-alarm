<div align="center">

# Arduino Burglar Alarm

**A motion-detecting home alarm on an Arduino Uno: PIR and door sensors, PIN arm and disarm, an entry delay, lockout after repeated wrong PINs, and LCD, LED and buzzer alerts.**

<img src="https://img.shields.io/badge/Arduino-00878F?style=flat&logo=arduino&logoColor=white" /> <img src="https://img.shields.io/badge/C%2B%2B-00599C?style=flat&logo=cplusplus&logoColor=white" /> <img src="https://img.shields.io/badge/Tinkercad-1477D1?style=flat&logo=autodesk&logoColor=white" /> <img src="https://img.shields.io/badge/UML-374151?style=flat" /> <img src="https://img.shields.io/badge/Requirements_Engineering-2563EB?style=flat" />

*ACS233 group project (Group 3, January 2021) · BEng Mechatronic and Robotic Engineering · The University of Sheffield · repository by **Lau Ling Kei***

<img src="docs/tinkercad-circuit.jpg" alt="Tinkercad circuit" width="760" />
<br/><sub>The circuit, built and simulated in Tinkercad</sub>

</div>

---

## How we built it

The project followed a small systems-engineering process, not just "write some Arduino code":

1. **Requirements:** a numbered, traceable requirements specification covering states, PIN management, alerts, deactivation, sensor calibration and upgradability.
2. **Design:** a **UML activity diagram** of the whole system behaviour.
3. **Traceability:** a table mapping each function (calibration, user interface, PIN change, activation, alert, lockout, deactivation…) to its hardware, its requirements and its part of the design.
4. **Circuit:** built and simulated in **Tinkercad**.
5. **Code:** split between team members, then integrated, with comments in the code linking each section back to the UML diagram and the traceability table.

## Features

| | |
|---|---|
| 🚶 **Motion detection** | 2 × HC-SR501 PIR sensors: the main door and another room |
| 🚪 **Window / safe contacts** | 2 × slide-switch sensors |
| 🔢 **PIN control** | Arm, disarm and change the PIN (entered over serial, standing in for a keypad), with old-PIN check and confirm-twice entry |
| ⏱️ **Exit delay** | Countdown after arming so the user can leave |
| ⏳ **Entry delay** | A main-door trigger gives a grace period to enter the PIN; any other sensor alarms immediately |
| 🔒 **Lockout** | After repeated wrong PINs, or no response within the time limit, the keypad locks and the LCD shows "contacting police" until a master PIN is entered |
| 🖥️ **Status display** | 16×2 LCD menus and prompts; red LED and 1 kHz buzzer for the alarm; green LED for armed |

## System design

<table>
<tr>
<td width="55%"><img src="docs/uml-activity-diagram.png" /><br/><sub>UML activity diagram</sub></td>
<td width="45%" valign="top">

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> ChangePIN: 0
    ChangePIN --> Idle: PIN changed
    Idle --> ExitDelay: 1
    ExitDelay --> Armed
    Armed --> EntryDelay: main-door PIR
    Armed --> Alarm: other sensor
    EntryDelay --> Alarm: no PIN in time
    EntryDelay --> Idle: correct PIN
    Alarm --> Idle: correct PIN
    Alarm --> Lockout: wrong PINs / timeout
```
<sub>Simplified state machine, as implemented</sub>

</td>
</tr>
</table>

<img src="docs/traceability-table.png" alt="Traceability table" width="900" />
<br/><sub>Traceability table: each function mapped to its hardware, requirements and design element</sub>

## My contribution

- **Hardware:** routed and troubleshot the **LCD wiring**, including adding the contrast **potentiometer**.
- **Main loop and menu:** wrote the `loop()` that drives the idle screen and the two top-level options, *change PIN* (0) and *activate* (1).
- **PIN change:** the full change-PIN flow, with the `enterOldPassword()` and `enterNewPassword()` functions (old-PIN check, then new PIN entered twice).
- **Timeout to authorities:** `FiveMinCountDown()`, which escalates to the "contacting police" lockout if the alarm isn't cleared in time.
- **Integration:** reworked teammates' sections to work with the shared PIN state and functions, then tested and fixed the combined sketch.

## Hardware

| Part | Pin(s) |
|---|---|
| Arduino Uno | — |
| 16×2 LCD (`LiquidCrystal`) + contrast potentiometer | A0–A5 |
| HC-SR501 PIR × 2 | D4 (main door), D5 |
| Slide-switch sensors × 2 | D10, D11 |
| Active buzzer | D3 |
| Red LED (alarm) / green LED (armed), with resistors | D13 / D12 |

## Running it

Open `burglar_alarm/burglar_alarm.ino` in the Arduino IDE, or paste it into a Tinkercad circuit wired as above. Use the Serial Monitor at 9600 baud: `0` = change PIN, `1` = arm. The default PIN is `1234` (demo only). Timers are shortened for testing, as noted in the code comments.

## License

© 2021 Lau Ling Kei and the ACS233 Group 3 team. All rights reserved. Shared for portfolio viewing only; see [LICENSE](LICENSE).
