<div align="center">

# Arduino Burglar Alarm

**A motion-detecting home alarm on an Arduino Uno: PIR and door sensors, PIN arm and disarm, an entry delay, lockout after repeated wrong PINs, and LCD, LED and buzzer alerts.**

<img src="https://img.shields.io/badge/Arduino-00878F?style=flat&logo=arduino&logoColor=white" /> <img src="https://img.shields.io/badge/C%2B%2B-00599C?style=flat&logo=cplusplus&logoColor=white" /> <img src="https://img.shields.io/badge/Embedded_Systems-374151?style=flat" /> <img src="https://img.shields.io/badge/State_Machine-2563EB?style=flat" />

*ACS233 group project (Group 3, January 2021) · BEng Mechatronic and Robotic Engineering · The University of Sheffield · repository by **Lau Ling Kei***

<img src="docs/wiring-diagram.svg" alt="Wiring diagram" width="900" />
<br/><sub>Wiring diagram drawn from the pin assignments in the sketch (resistor values are typical choices)</sub>

</div>

---

## Features

| | |
|---|---|
| 🚶 **Motion detection** | 2 × HC-SR501 PIR sensors: the main door and another room |
| 🚪 **Door / window contacts** | 2 × switch sensors |
| 🔢 **PIN control** | Arm, disarm and change the PIN (entered over serial, standing in for a keypad) with confirm-twice entry |
| ⏱️ **Exit delay** | Countdown after arming so the user can leave |
| ⏳ **Entry delay** | Main-door trigger gives a grace period to enter the PIN before the siren; other sensors alarm immediately |
| 🔒 **Lockout** | After repeated wrong PINs, or a timeout, the keypad locks and the system shows "contacting police" |
| 🖥️ **Status display** | 16×2 LCD menus and prompts; red LED and 1 kHz buzzer for the alarm; green LED for armed |

## How it works

```mermaid
stateDiagram-v2
    [*] --> Idle: power on
    Idle --> ChangePIN: input 0
    ChangePIN --> Idle: old PIN ok, new PIN confirmed
    Idle --> ExitDelay: input 1
    ExitDelay --> Armed: countdown ends
    Armed --> EntryDelay: main-door PIR
    Armed --> Alarm: other PIR or door switch
    EntryDelay --> Alarm: no PIN in time
    EntryDelay --> Idle: correct PIN
    Alarm --> Idle: correct PIN
    Alarm --> Lockout: repeated wrong PIN or timeout
    Lockout --> Lockout: "contacting police", master PIN required
```

## Hardware

See the wiring diagram above. Pin map:

| Part | Pin(s) |
|---|---|
| Arduino Uno | — |
| 16×2 LCD (`LiquidCrystal`) | A0–A5 |
| HC-SR501 PIR × 2 | D4, D5 |
| Door / window switch × 2 | D10, D11 |
| Active buzzer | D3 |
| Red LED (alarm) / green LED (armed) | D13 / D12 |

## Running it

Open `burglar_alarm/burglar_alarm.ino` in the Arduino IDE, upload it to an Uno wired as above, and use the Serial Monitor at 9600 baud: `0` = change PIN, `1` = arm. The default PIN is `1234` (demo only). Timers are shortened for testing, as noted in the code comments.

## License

© 2021 Lau Ling Kei and the ACS233 Group 3 team. All rights reserved. Shared for portfolio viewing only; see [LICENSE](LICENSE).
