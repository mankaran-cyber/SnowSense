#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <math.h>

hd44780_I2Cexp lcd;

// Ultrasonic sensor
const int trigPin = 9;
const int echoPin = 10;
const float sensorHeight = 30.00;

// Thermistor
const int thermistorPin = A0;
const float BETA = 3950;
const float fixedResistor = 10000.0;
const float nominalResistance = 10000.0;

// Variables
float snowDepth;
float temperature;
float distance;
unsigned long duration;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Initialize LCD
  if (lcd.begin(16, 2) != 0) {
    Serial.println("LCD initialization failed");
    while (true) {}
  }

  lcd.backlight();

  // Startup screen
  lcd.setCursor(3, 0);
  lcd.print("SNOW SENSE");
  lcd.setCursor(1, 1);
  lcd.print("Initializing..");

  delay(2000);
  lcd.clear();
}

void loop() {

  // ULTRASONIC SENSOR

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    Serial.println("No echo received");

    lcd.setCursor(0, 0);
    lcd.print("No echo received");

  } else {
    distance = (duration * 0.0343) / 2;

    snowDepth = sensorHeight - distance;

    if (snowDepth < 0) {
      snowDepth = 0;
    }

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    Serial.print("Snow Depth: ");
    Serial.print(snowDepth);
    Serial.println(" cm");

    lcd.setCursor(0, 0);
    lcd.print("Depth: ");
    lcd.print(snowDepth, 2);
    lcd.print(" cm  ");
  }

  // THERMISTOR

  int sensorValue = analogRead(thermistorPin);

  // Debugging raw sensor value
  Serial.print("Raw Value: ");
  Serial.println(sensorValue);

  if (sensorValue > 0 && sensorValue < 1023) {

    // Calculate thermistor resistance
    float resistance = fixedResistor * sensorValue
                       / (1023.0 - sensorValue);

    Serial.print("Resistance: ");
    Serial.print(resistance);
    Serial.println(" ohms");

    // Calculate temperature in Celsius
    temperature = 1.0 / (
      log(resistance / nominalResistance) / BETA
      + 1.0 / 298.15
    ) - 273.15;

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    // Display temperature
    lcd.setCursor(0, 1);
    lcd.print("Temp: ");
    lcd.print(temperature, 2);
    lcd.write(byte(223));
    lcd.print("C    ");

  } else {
    Serial.println("Thermistor Error");

    lcd.setCursor(0, 1);
    lcd.print("Temp: Error     ");
  }

      if (snowDepth < 0) {
      snowDepth = 0;
    }

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    Serial.print("Snow Depth: ");
    Serial.print(snowDepth);
    Serial.println(" cm");

    lcd.setCursor(0, 0);
    lcd.print("Depth: ");
    lcd.print(snowDepth, 2);
    lcd.print(" cm  ");
  }

  // THERMISTOR

  int sensorValue = analogRead(thermistorPin);

  // Debugging raw sensor value
  Serial.print("Raw Value: ");
  Serial.println(sensorValue);

  if (sensorValue > 0 && sensorValue < 1023) {

    // Calculate thermistor resistance
    float resistance = fixedResistor * sensorValue
                       / (1023.0 - sensorValue);

    Serial.print("Resistance: ");
    Serial.print(resistance);
    Serial.println(" ohms");

    // Calculate temperature in Celsius
    temperature = 1.0 / (
      log(resistance / nominalResistance) / BETA
      + 1.0 / 298.15
    ) - 273.15;

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    // Display temperature
    lcd.setCursor(0, 1);
    lcd.print("Temp: ");
    lcd.print(temperature, 2);
    lcd.write(byte(223));
    lcd.print("C    ");

  } else {
    Serial.println("Thermistor Error");

    lcd.setCursor(0, 1);
    lcd.print("Temp: Error     ");
  }

  Serial.println("--------------------");

  delay(500);
}



  Serial.println("--------------------");

  delay(500);
}
