# Pocket-Sized-Portable-Sonar-Acoustic-Mapper
  Designed a compact sonar prototype for distance measurement and obstacle detection. •  Implemented ultrasonic signal processing for distance estimation. •  Developed a spatial-mapping approach to represent nearby objects.

# Project Overview

 The Pocket-Sized Portable Sonar & Acoustic Mapper is designed to detect nearby objects and visualize their positions using ultrasonic sensing.

 A rotating ultrasonic sensor scans the surrounding area, measures object distances, and displays the detected objects on a compact OLED screen. An additional sound sensor monitors sudden acoustic spikes and provides alerts.

# Features
- Ultrasonic Distance Measurement: Detects nearby objects using the HC-SR04 ultrasonic sensor.
- 360° Scanning Mechanism: Motorized scanning system for surveying the surrounding area.
- Radar-Style Visualization: Displays scanning information and detected objects on an OLED display.
- Automatic Scanning Mode: Automatically sweeps the surrounding area.
- Manual Control Mode: Allows manual control using a joystick.
- Selectable Detection Ranges: 60 cm, 120 cm and 200 cm range settings.
- Acoustic Spike Detection: Monitors sudden changes in sound levels using a KY-038 sound sensor.
- Portable Power Supply: Rechargeable 18650 battery-based power system.

# Components

- Arduino UNO R3
- HC-SR04
- Ultrasonic distance measurement
- 28BYJ-48 Stepper Motor
- ULN2003 Driver
- 0.96" OLED SSD1306
- KY-038 Sound Sensor
- Joystick Module
- TP4056
- 18650 Battery
- MT3608

# Libraries Used

- Stepper
- Wire
- Adafruit GFX
- Adafruit SSD1306

# Working 

1. The Arduino UNO controls the ultrasonic sensor and stepper motor.
2. The stepper motor rotates the ultrasonic sensor to scan the surrounding area.
3. The HC-SR04 measures the distance of detected objects using ultrasonic pulses.
4. The measured distances and scanning angles are used to generate a radar-style representation on the OLED.
5. The joystick allows switching between automatic and manual scanning modes and selecting detection ranges.
6. The KY-038 monitors sound levels and detects sudden acoustic spikes.
