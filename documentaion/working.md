## Working Principle

The Wrong-Way Vehicle Detection System operates using two IR sensors interfaced with an ESP32 microcontroller to identify the direction of vehicle movement. The system continuously monitors the activation sequence of both sensors and determines whether a vehicle is travelling in the permitted or restricted direction.

### 1. Vehicle Detection
Two IR sensors are positioned at a fixed distance along the vehicle detection path. Each sensor detects the presence of a vehicle when it interrupts the infrared sensing field.

### 2. Sensor Signal Processing
The IR sensors send digital signals to the ESP32 whenever a vehicle passes through their detection zones. The ESP32 continuously reads these signals and monitors the order in which the sensors are activated.

### 3. Direction Identification
The system determines the direction of vehicle movement based on the sensor activation sequence:

- **Normal Direction:** When Sensor 1 is activated first, followed by Sensor 2, the vehicle is identified as travelling in the permitted direction.
- **Wrong Direction:** When Sensor 2 is activated first, followed by Sensor 1, the ESP32 identifies the movement as a wrong-way traffic violation.

### 4. Alert Generation
When wrong-way movement is detected, the ESP32 activates the connected buzzer and LED indicator to generate an immediate audio and visual warning. During normal vehicle movement, the alert system remains inactive.

### 5. Continuous Monitoring
After processing a vehicle detection event, the system resets its detection sequence and continues monitoring for subsequent vehicles. This enables repeated vehicle direction detection and real-time violation alerts.
