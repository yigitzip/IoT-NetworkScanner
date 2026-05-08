#include "thingProperties.h"
#include <ESP32Servo.h>
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

Servo myServo;

int servoPin = 18;
int currentLevel = 0;
int currentAngle = 0;

// ADXL345
#define SDA_PIN 21
#define SCL_PIN 22

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

unsigned long lastSensorRead = 0;

void setup() {
  Serial.begin(115200);
  delay(1500);

  initProperties();

  ArduinoCloud.begin(ArduinoIoTPreferredConnection);

  setDebugMessageLevel(0);
  ArduinoCloud.printDebugInfo();

  myServo.attach(servoPin);
  level = currentLevel;
  myServo.write(currentAngle);

  Wire.begin(SDA_PIN, SCL_PIN);

  if (!accel.begin()) {
    Serial.println("ADXL345 bulunamadi!");
    while (1);
  }

  accel.setRange(ADXL345_RANGE_2_G);
 
}

void loop() {
  ArduinoCloud.update();
  if (WiFi.status() == WL_CONNECTED) {
    wifiSignal = WiFi.RSSI();
  }
  

  if (millis() - lastSensorRead > 300) {
    lastSensorRead = millis();

    sensors_event_t event;
    accel.getEvent(&event);

    float x = event.acceleration.x;
    float y = event.acceleration.y;
    float z = event.acceleration.z;

    // Zeminle yaptığı açı
    angle = atan2(sqrt(x * x + y * y), z) * 180.0 / PI;

    Serial.print("Aci: ");
    Serial.println(angle);
  }

  
}


/*
  Since Down is READ_WRITE variable, onDownChange() is
  executed every time a new value is received from IoT Cloud.
*/
void onDownChange()  {
   if (down) {
    currentLevel--;
    currentLevel = constrain(currentLevel, 0, 3);

    currentAngle = currentLevel * 33;

    myServo.write(currentAngle);

    level = currentLevel; // cloud display update

    down = false; // reset button
 }
}

void onUpChange()  {
   if (up) {
    currentLevel++;
    currentLevel = constrain(currentLevel, 0, 3);

    currentAngle = currentLevel * 33;

    myServo.write(currentAngle);

    level = currentLevel; // cloud display update

    up = false; // reset button
  }
}
