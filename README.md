# ❄️ SnowSense

An Arduino-based system for monitoring snow depth and temperature.

## About

Living in Canada, we often see how quickly snow accumulates during
the winter. This gave us the idea of building a device that could
measure snow depth without having to check it each time manually.

We built SnowSense using an Arduino, an ultrasonic sensor and a
thermistor. Both the snow depth and temperature readings are
displayed on a 16x2 LCD.

## How It Works

The ultrasonic sensor is placed at a fixed height above the ground.
As snow accumulates, the distance between the sensor and the
surface decreases.

We used the following calculations to determine the snow depth:

```cpp
distance = (duration * 0.0343) / 2;
snowDepth = sensorHeight - distance;
```

The speed of sound at room temperature is approximately
0.0343 cm/µs. We divide by two because the sound travels
to the surface and back.

For example, if the sensor is mounted 30 cm above the ground
and measures a distance of 22 cm, the snow depth is 8 cm.

We also used an NTC thermistor with a voltage divider to measure
the surrounding temperature.

## Components

- Arduino Uno
- HC-SR04 Ultrasonic Sensor
- NTC Thermistor
- 10kΩ Resistor
- 16x2 I2C LCD
- Breadboard and Jumper Wires

## Built With

- C++
- Arduino IDE
- Wire.h
- hd44780 Library

## Testing and Challenges

We tested our prototype indoors using objects of different
heights to simulate snow accumulation.

One issue we faced was that the ultrasonic sensor would sometimes
return zero when it failed to receive an echo. This caused the
program to calculate an incorrect snow depth. We fixed this by
adding a timeout and checking the reading before calculating
the depth.

We also encountered an unexpected temperature reading of -30°C
during indoor testing, which we investigated using the Serial
Monitor. The temperature readings still need to be verified.

## Contributors

- [Mankaran Singh Batth](https://github.com/mankaran-cyber)
- [Manveer Singh](https://github.com/Manveer-Cyber)
