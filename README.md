# ESP Wheels

A four-wheel ESP32 robot car: drive it from your phone, and it can avoid obstacles, follow a line, and react to gas and heat.

![The finished robot car](robot.jpg)

## What it does

Five behaviours on one chassis:

1. **Phone driving** - single-letter commands sent to the car, one letter per movement.
2. **Obstacle avoidance** - an HC-SR04 ultrasonic sensor on an SG90 servo measures the distance ahead. Under 20 cm the car stops, the servo scans left and right, and it turns toward the clearer side.
3. **Line following** - two TCRT5000 infrared sensors read a black line and steer the car along it.
4. **Gas alert** - a gas sensor sounds the buzzer and the car drives toward the gas.
5. **Heat follow** - a temperature sensor sends the car after the heat source.

A push button switches between **Manual** (phone driving) and **Auto** (the four autonomous behaviours). In Auto the main loop checks gas first, then heat, then obstacles, then the line.

## Hardware

| Part | Role |
| --- | --- |
| ESP32 dev board | Dual-core microcontroller with built-in Wi-Fi. Reads the sensors, runs the mode logic, drives the motors. |
| L298N dual H-bridge driver | Sits between the ESP32 and the motors: takes 3.3 V logic in and switches battery power to the motor windings. |
| 4x TT geared DC motors | One per wheel, with rubber wheels, on a 1-piece acrylic chassis. |
| SG90 positional servo | Carries the ultrasonic sensor and scans left and right, 0-180 degrees. |
| HC-SR04 ultrasonic sensor | Head-mounted distance sensor for obstacle avoidance. |
| 2x TCRT5000 IR sensors | Left and right line sensors, looking at the floor. |
| Temperature sensor | Detects a heat source. |
| Gas sensor | Detects gas. |
| Push button | Mode selector: Manual or Auto. |
| Status LEDs, buzzer, 220 ohm resistors | Feedback, and the gas alarm. |
| 3-cell battery box, jumper wires | Powers the ESP32 and the motor driver from the same pack. |

Component specs from the design deck:

- **TT geared DC motor:** 3-12 V DC, 800 g/cm torque, 1:48 gear ratio, 70 mA running (up to 250 mA at 3 V), 29 g. Swap the two wires and the wheel spins the other way.
- **SG90 servo:** 4.8-6 V, 50 Hz PWM, 1.8 kg/cm torque, 0-180 degrees, 1-2 ms pulse width, 9 g.

### Why the car needs a motor driver

The ESP32's GPIO pins supply tiny logic signals, far too weak to power motors that pull hundreds of milliamps under load. The L298N separates the two: 3.3 V logic on one side, battery current to the motors on the other, so the board is never exposed to motor current. IN1 and IN2 steer the left side, IN3 and IN4 the right, and PWM on the enable pins (ENA, ENB) sets the speed.

## Pin map

Taken from `esp_wheels.ino`:

| Signal | ESP32 GPIO | Purpose |
| --- | --- | --- |
| Left motor speed (ENA) | 25 | PWM duty 0-255 |
| Right motor speed (ENB) | 23 | PWM duty 0-255 |
| IN1 | 26 | left side forward |
| IN2 | 27 | left side reverse |
| IN3 | 18 | right side forward |
| IN4 | 19 | right side reverse |

The sketch drives both sides at a fixed PWM of 150, which is the value the deck calls out for smooth, reliable traction.

## Skid-steer truth table

The two sides are driven independently, so the car steers by running them differently. This is the table the sketch implements:

| Movement | IN1 (left fwd) | IN2 (left rev) | IN3 (right fwd) | IN4 (right rev) |
| --- | --- | --- | --- | --- |
| Forward | 1 | 0 | 1 | 0 |
| Backward | 0 | 1 | 0 | 1 |
| Turn left | 0 | 0 | 1 | 0 |
| Turn right | 1 | 0 | 0 | 0 |
| Stop | 0 | 0 | 0 | 0 |

Turning is a pivot in place: one side is driven forward while the other is held at zero PWM.

## Control protocol

- Serial link at **9600 baud**, one character per command.
- `F` forward, `B` backward, `L` left, `R` right, `S` stop.
- Any other character is ignored and the motors keep their last state.

## The sketch and the design deck are two different layers

This repo ships the **serial motor layer**. `esp_wheels.ino` reads one byte from the USB serial port and sets IN1-IN4 plus the two PWM channels. That is the whole of it: no Wi-Fi, no HTTP, no sensors, no mode button.

The architecture deck describes the **full system**, including the phone control path: the phone joins the robot's own Wi-Fi network ("robot car") and opens `http://192.168.4.1`, then sends the same single letters over HTTP instead of over the serial cable. The deck also covers the sensor modules, the mode selector and the autonomous behaviours.

So: the command set and the motor behaviour in the sketch match the deck, but the Wi-Fi transport and the autonomous modes are described in the deck and not implemented in this sketch. Read the deck for the design, and the sketch for what runs on the board today.

## How the code is organised

One sketch, `esp_wheels.ino`, no libraries:

- `setup()` - starts Serial at 9600, sets the six motor pins as outputs, and stops the motors so the car is still at power-on.
- `forward()`, `backward()`, `turnRight()`, `turnLeft()`, `stopMotors()` - one function per movement. Each sets IN1-IN4 for that direction and writes the PWM duty to both speed pins.
- `loop()` - reads a byte when one is available and dispatches it through a `switch`. An unrecognised byte matches no case and changes nothing.

## Build and flash

1. Install the Arduino IDE and add ESP32 board support (Boards Manager, search "esp32" by Espressif).
2. Open `esp_wheels.ino`. Keep the file inside a folder named `esp_wheels`, which is the Arduino sketch rule.
3. Tools > Board: pick your ESP32 board. Tools > Port: pick the port the board is on.
4. Upload.
5. Open the Serial Monitor at **9600 baud** and send `F`, `B`, `L`, `R`, `S`.

The sketch only listens on the serial port. To drive the car from a phone, you need the Wi-Fi and HTTP layer the deck describes on top of these motor functions.

## Architecture deck

[architecture.pdf](architecture.pdf) - 22 pages: the project idea and system type, the system architecture, every component with its specs, the skid-steer logic, the module breakdown, a flowchart for the main loop and for each mode, the functional requirements, and the Phase 2 plan.

## A note on safety

The gas and heat behaviours are a lab demonstration of sensor-driven movement. They are not a gas detector or a fire alarm, and nothing here should be relied on to warn anyone of danger.

## License

MIT, see [LICENSE](LICENSE).

Built by Mahmoud Omran.
