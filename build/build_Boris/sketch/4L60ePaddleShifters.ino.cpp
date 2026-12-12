#line 1 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
#include <Arduino.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <U8g2lib.h>
#include <DallasTemperature.h>
#include <OneWire.h>
#include <math.h>

Adafruit_MPU6050 mpu;

U8G2_SH1107_PIMORONI_128X128_1_HW_I2C display(
    U8G2_R0,
    U8X8_PIN_NONE
);

#define SENSOR_PIN 37

OneWire oneWire(SENSOR_PIN);
DallasTemperature sensors(&oneWire);

float temperature = 0.0;
float pitch = 0.0;
float roll = 0.0;

#line 25 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void setup();
#line 35 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void loop();
#line 42 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void tempsensor();
#line 47 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void gsensor();
#line 59 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void dp();
#line 25 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void setup() {
    Serial.begin(9600);
    sensors.begin();
    display.begin();

    if (!mpu.begin()) {
        Serial.println("MPU6050 not found - check I2C wiring (SDA 20, SCL 21)");
    }
}

void loop() {
    tempsensor();
    gsensor();
    dp();
    delay(1000);
}

void tempsensor() {
    sensors.requestTemperatures();
    temperature = sensors.getTempCByIndex(0);
}

void gsensor() {
    sensors_event_t accel, gyro, temp;
    mpu.getEvent(&accel, &gyro, &temp);

    float x = accel.acceleration.x;
    float y = accel.acceleration.y;
    float z = accel.acceleration.z;

    pitch = atan2(-x, sqrt(y * y + z * z)) * 180.0 / PI;
    roll  = atan2(y, z) * 180.0 / PI;
}

void dp() {
    display.firstPage();
    do {
        display.setFont(u8g2_font_6x13_tr);

        // Row 1: Temperature
        display.drawStr(0, 14, "Temp:");
        display.setCursor(45, 14);
        if (temperature == DEVICE_DISCONNECTED_C) {
            display.print("ERR");
        } else {
            display.print(temperature, 1);
            display.print(" C");
        }

        // Row 2: Pitch
        display.drawStr(0, 42, "Pitch:");
        display.setCursor(55, 42);
        display.print(pitch, 1);

        // Row 3: Roll
        display.drawStr(0, 70, "Roll:");
        display.setCursor(55, 70);
        display.print(roll, 1);
    } while (display.nextPage());
}




