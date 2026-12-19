# Obstacle Avoiding Robot (Arduino)

A 4-wheel robot car that drives forward on its own and avoids obstacles. An ultrasonic sensor on a servo watches the road ahead. When something gets closer than 35 cm, the robot stops, backs up a little, looks right and left, and turns toward the side with more free space.

## Demo

![Robot driving on its own](media/demo.gif)

[Watch the full video (MP4)](media/demo.mp4)

## Parts

- Arduino Uno
- L298N motor driver
- 4 DC gear motors with wheels (left pair and right pair)
- HC-SR04 ultrasonic sensor
- SG90 (Tower Pro) micro servo
- Battery pack (2-3 x 18650 cells) with an on/off switch
- Breadboard and jumper wires

## Wiring

| Part | Pin | Arduino |
|---|---|---|
| HC-SR04 | Trig | 3 |
| HC-SR04 | Echo | 2 |
| HC-SR04 | Vcc / Gnd | 5V / GND |
| SG90 servo | Signal (yellow/orange) | 5 |
| SG90 servo | Power (red) / Ground (brown) | 5V / GND |
| L298N | IN1 / IN2 (right motors) | 9 / 10 |
| L298N | IN3 / IN4 (left motors) | 7 / 8 |
| L298N | ENA (right speed) | 11 |
| L298N | ENB (left speed) | 6 |
| L298N | GND | GND (shared with battery -) |

Remove the jumper caps from ENA and ENB on the L298N, otherwise the speed setting in the code has no effect.

The battery powers the L298N (12V/VCC terminal). The motors only run when the battery switch is on.

## Settings you can change

At the top of `obstacle_avoiding_robot.ino`:

- `speedLeft`, `speedRight`: motor speed (0-255). Raise one side if the robot pulls toward that side.
- `35` in `loop()`: stop distance in cm.
- `myServo.write(70)`: the servo angle where the sensor faces straight ahead.

## Upload

1. Open `obstacle_avoiding_robot/obstacle_avoiding_robot.ino` in the Arduino IDE.
2. Select **Arduino Uno** and the right COM port.
3. Click **Upload**. Open the Serial Monitor at 9600 baud to see the distance readings.

## Troubleshooting

- **Distance always 200**: the sensor gets no power or Trig/Echo are not on pins 3 and 2.
- **Robot drives backward**: swap the pin numbers of IN1/IN2 and IN3/IN4.
- **Upload fails with "not in sync"**: unplug anything on pins 0 and 1 and turn the battery off while uploading.
