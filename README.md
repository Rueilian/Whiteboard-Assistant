# Arduino Drawing Robot Project

## Overview
This is an Arduino-based drawing robot project that combines autonomous navigation, drawing capabilities, and Bluetooth communication. The robot can follow predefined paths, draw lines and curves, and navigate using various sensors including ultrasonic distance measurement and IMU (Inertial Measurement Unit).

## Features
- **Autonomous Drawing**: Draws lines and curves based on pre-programmed instructions
- **Bluetooth Communication**: Receives drawing commands via Bluetooth
- **Obstacle Avoidance**: Uses HC-SR04 ultrasonic sensor for distance measurement
- **IMU Navigation**: MPU-6050 sensor for tilt and orientation control
- **Servo Control**: Two SG-90 servos for pen control and drawing mechanism
- **Motor Control**: TB6612 motor driver for precise movement control
- **Multiple Operating Modes**: Search mode, halt mode, and drawing mode

## Hardware Components
- **Microcontroller**: Arduino (compatible board)
- **Motor Driver**: TB6612 dual motor driver
- **Motors**: Two DC motors for movement
- **Servos**: Two SG-90 servos (pen control and drawing mechanism)
- **Sensors**:
  - HC-SR04 ultrasonic sensor (obstacle detection)
  - MPU-6050 IMU (orientation and tilt sensing)
- **Communication**: HC-05 Bluetooth module
- **Power**: External power supply for motors and servos

## Pin Configuration

### Motor Control (TB6612)
- `LIN1` (Pin 3): Left motor input 1
- `LIN2` (Pin 4): Left motor input 2
- `PWML` (Pin 2): Left motor PWM control
- `RIN1` (Pin 7): Right motor input 1
- `RIN2` (Pin 6): Right motor input 2
- `PWMR` (Pin 8): Right motor PWM control
- `STBY` (Pin 5): Standby control

### Sensors
- `trigPin` (Pin 10): HC-SR04 trigger pin
- `echoPin` (Pin 9): HC-SR04 echo pin

### Servos
- `servoA` (Pin 11): Drawing mechanism servo
- `servoB` (Pin 12): Pen control servo

### Bluetooth
- `TX` (Pin 18): Bluetooth RX
- `RX` (Pin 19): Bluetooth TX

### Buttons
- `button_out` (Pin 22): Button output
- `button_in` (Pin 23): Button input

## Operating Modes

### State 0: Halt Mode
- Stops all motors
- Positions servos to neutral position
- Robot remains stationary

### State 1: Search Mode
- Continuously tracks and follows a path
- Uses ultrasonic sensor for obstacle detection
- Performs U-turn when obstacles are detected

### State 2: Drawing Mode
- Executes pre-programmed drawing sequences
- Processes line and curve drawing commands
- Handles pen up/down operations

### State 3: Return Mode
- Returns to starting position after drawing
- Uses tracking algorithm for navigation

## File Structure

- `final_project_0618.ino` - Main Arduino sketch with setup and loop functions
- `variables.h` - Global variable definitions and constants
- `bluetooth.h` - Bluetooth communication functions
- `hc_sr04.h` - Ultrasonic sensor distance measurement
- `mpu_6050.h` - IMU sensor initialization and tilt calculation
- `sg_90.h` - Servo control for drawing operations
- `track.h` - Motor control and tracking algorithms

## Key Functions

### Drawing Functions
- `do_line()`: Draws straight lines with specified length and angle
- `do_curve()`: Draws curved lines with specified radius and degree
- `MotorWriting()`: Controls motor speed and direction

### Navigation Functions
- `track()`: Maintains straight-line movement using IMU feedback
- `movement()`: Executes specific movement commands
- `get_distance()`: Measures distance using ultrasonic sensor
- `get_tilt()`: Calculates tilt angle using IMU

### Communication Functions
- `send_msg()`: Sends messages via Bluetooth
- `send_byte()`: Sends byte data via Bluetooth

## Usage Instructions

1. **Hardware Setup**:
   - Connect all components according to pin configuration
   - Ensure proper power supply for motors and servos
   - Calibrate IMU sensor on level surface

2. **Software Setup**:
   - Upload the Arduino sketch to your board
   - Open Serial Monitor at 9600 baud for debugging
   - Connect Bluetooth module and pair with controlling device

3. **Operation**:
   - Send drawing commands via Bluetooth
   - Use state commands to control robot behavior
   - Monitor robot status through Serial output

## Bluetooth Commands

- `s[state]`: Change robot state (0=halt, 1=search, 2=drawing, 3=return)
- `v[V_A][V_B]`: Set motor speeds
- Drawing commands: `l[length][angle][enable]` for lines, `c[radius][degree][begin]` for curves

## Dependencies

- Adafruit MPU6050 library
- Adafruit Sensor library
- HCSR04 library
- Servo library
- Wire library (I2C communication)

## Troubleshooting

- Ensure all connections are secure
- Check power supply voltage and current capacity
- Verify sensor calibration
- Monitor Serial output for error messages
- Check Bluetooth pairing and communication

## Author
Erik Kuo - 2020/03/27

## License
This project is for educational purposes. Please ensure proper safety measures when operating the robot.
