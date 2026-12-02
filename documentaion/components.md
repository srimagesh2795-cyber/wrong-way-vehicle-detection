## Hardware Components

The following hardware components are used to develop the Wrong-Way Vehicle Detection System:

| S.No | Component | Quantity | Purpose |
|---|---|---:|---|
| 1 | ESP32 Development Board | 1 | Main controller for processing sensor signals and identifying vehicle direction |
| 2 | IR Obstacle Detection Sensor Module (FC-51) | 2 | Detects vehicle movement and determines the direction based on sensor activation sequence |
| 3 | Active Buzzer (5V) | 1 | Generates an audible alert when wrong-way movement is detected |
| 4 | LED Indicator (Red) | 1 | Provides a visual warning for wrong-way vehicle detection |
| 5 | 220Ω Resistor | 1 | Limits current flowing through the LED |
| 6 | Breadboard | 1 | Provides a platform for circuit prototyping |
| 7 | Jumper Wires | As required | Establishes electrical connections between components |
| 8 | USB Cable | 1 | Provides power and enables ESP32 programming |
| 9 | 5V Power Supply | 1 | Supplies power to the circuit |

### Software Requirements

- Arduino IDE – For writing and uploading the ESP32 program.
- Embedded C/C++ – For implementing sensor monitoring and direction detection logic.
- ESP32 Board Package – Provides the required board support in Arduino IDE.
