# Vehicle-Fault-Detection-and-Logging-System-VFDLS-
Dual ECU Design using ATmega32
 Overview

The Vehicle Fault Detection and Logging System (VFDLS) is an embedded automotive-oriented project designed to simulate real-time vehicle monitoring, fault detection, and diagnostic logging.

The system continuously monitors critical vehicle subsystems, detects abnormal conditions, logs faults permanently, and reports system status to the user through an LCD-based interface.

The project is implemented using two ATmega32 microcontrollers (8 MHz) communicating via UART, following a layered architecture design.

 System Architecture

The system is divided into two Electronic Control Units (ECUs):

 HMI ECU (ATmega32 #1)

Responsible for user interaction.

Inputs

4×4 Keypad

Outputs

4×16 LCD Display

Functions

Displays the main menu

Sends user commands to the Control ECU

Displays live sensor data (10-second cycle)

Retrieves and scrolls stored fault codes

Control ECU (ATmega32 #2)

Core processing unit of the system.

Interfaces

UART → Communication with HMI ECU

I2C → External EEPROM (24C16)

ADC → LM35 temperature sensor

Digital I/O → Ultrasonic sensor, DC motors, push buttons

Functions

Sensor data acquisition

Fault detection logic

Actuator control

Permanent fault logging in EEPROM

 Subsystems
🔹 Ultrasonic Sensor (Parking Aid)

Measures distance to obstacles

Fault Condition: Distance < 10 cm

DTC: P001 – ACCIDENT_MIGHT_HAPPENED

🔹 Engine Temperature Sensor (LM35)

Monitors engine temperature

Fault Condition: Temperature > 90°C

DTC: P002 – ENGINE_HIGH_TEMPERATURE

🔹 Car Windows (DC Motors)

Controls two car windows (Open / Close)

Window states displayed on LCD

🔹 External EEPROM (24C16 – I2C)

Stores Diagnostic Trouble Codes (DTCs)

Faults remain saved after power reset

📺 LCD Display Layout
Temp: XX °C
Distance: XX cm
Win1: Open   Win2: Closed

 Communication Protocol (UART)
HMI ECU → Control ECU
Command	Description
1	Start Monitoring
2	Request Live Sensor Values
3	Retrieve Logged Faults
4	Stop Monitoring
Control ECU → HMI ECU

Sends live temperature, distance, and window states

Sends stored DTCs upon request

 System Workflow
 Start Monitoring

Activates all sensors and actuators

Begins real-time monitoring and fault detection

Displays live data on LCD

 Display Live Values

Shows temperature, distance, and window states for 10 seconds

User can refresh or return to main menu

 Retrieve Faults

Reads all logged DTCs from EEPROM

Scrolls fault codes on LCD

 Stop Monitoring

Halts system operation

Returns to main menu after 10 seconds

 Diagnostic Trouble Codes (DTCs)
Fault Description	DTC Code	Trigger Condition
Accident Risk	P001	Distance < 10 cm
Engine Overheat	P002	Temperature > 90°C

 Each fault is logged once per occurrence.

 Drivers & Technologies Used

Embedded C

Layered Architecture

GPIO Driver

UART Driver (Configurable)

ADC Driver (Polling-based)

I2C (TWI) Driver

PWM (Timer0)

Timer Driver (Timer1 – Compare Mode, Interrupt-based)

DC Motor Driver

LM35 Driver

ICU & Ultrasonic Drivers

Proteus Simulation

Eclipse IDE

 Project Deliverables

Two Eclipse projects (HMI ECU & Control ECU)

Full Proteus simulation

Demo video covering all functionalities

Clean driver-based implementation
