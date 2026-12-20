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
    U8G2_R1,
    U8X8_PIN_NONE
);

#define SENSOR_PIN 37

OneWire oneWire(SENSOR_PIN);
DallasTemperature sensors(&oneWire);

float temperature = 0.0;
float pitch = 0.0;
float roll = 0.0;

// Zero offsets are measured on level ground. Scale follows the reported 40/45 and 80/90 readings.
const float pitchScale = 90.0f / 80.0f;
const float rollScale = 90.0f / 80.0f;
const float pitchOffsetDeg = 0.0f;
const float rollOffsetDeg = 0.0f;

// Supply the measured engine RPM here. Negative means unavailable.
int engineRpm = -1;
// Supply the current gear from your transmission input.
const char *currentGear = "--";
const int shiftRpm = 5500;  // Example threshold; tune for your engine.

#line 37 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void showStartupLogo();
#line 59 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void setup();
#line 74 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void loop();
#line 80 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void tempsensor();
#line 95 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void gsensor();
#line 113 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void dp();
#line 121 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void drawDegreeReading(int centerX, int baseline, float degrees);
#line 131 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void drawUi();
#line 37 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void showStartupLogo() {
    display.firstPage();
    do {
        display.drawRFrame(2, 2, 124, 124, 10);

        // Seven-slot Jeep grille and round headlights.
        display.drawRFrame(8, 24, 112, 62, 9);
        display.drawCircle(20, 54, 9);
        display.drawCircle(20, 54, 6);
        display.drawCircle(108, 54, 9);
        display.drawCircle(108, 54, 6);
        for (int i = 0; i < 7; ++i) {
            display.drawRBox(32 + i * 9, 33, 6, 42, 3);
        }

        display.setFont(u8g2_font_helvB24_tr);
        int logoX = (128 - display.getStrWidth("Jeep")) / 2;
        display.drawStr(logoX, 118, "Jeep");
    } while (display.nextPage());
    delay(2500);
}

void setup()
{
   
    Serial.begin(9600);
    sensors.begin();
    sensors.setWaitForConversion(false);
    display.begin();
    showStartupLogo();
    

    if (!mpu.begin()) {
        Serial.println("MPU6050 not found - check I2C wiring (SDA 20, SCL 21)");
    }
}

void loop() {
    tempsensor();
    gsensor();
    dp();
    delay(50);
}
void tempsensor() {
    // Read the previous conversion without blocking the display animation.
    static bool requested = false;
    static unsigned long requestedAt = 0;
    unsigned long now = millis();
    if (!requested) {
        sensors.requestTemperatures();
        requestedAt = now;
        requested = true;
    } else if (now - requestedAt >= 750) {
        temperature = sensors.getTempCByIndex(0);
        sensors.requestTemperatures();
        requestedAt = now;
    }
}
void gsensor() {
    sensors_event_t accel, gyro, temp;
    mpu.getEvent(&accel, &gyro, &temp);

    float x = accel.acceleration.x;
    float y = accel.acceleration.y;
    float z = accel.acceleration.z;

    pitch = atan2(-x, sqrt(y * y + z * z)) * 180.0 / PI;
    pitch = (pitch - pitchOffsetDeg) * pitchScale;
    roll  = atan2(y, z) * 180.0 / PI;
    roll = (roll - rollOffsetDeg) * rollScale;
    if (roll > 180.0f) roll -= 360.0f;
    if (roll < -180.0f) roll += 360.0f;
}

bool frameBlinkOn = true;

void dp() {
    frameBlinkOn = (millis() / 250) % 2 == 0;
    display.firstPage();
    do {
        drawUi();
    } while (display.nextPage());
}

void drawDegreeReading(int centerX, int baseline, float degrees) {
    display.setFont(u8g2_font_logisoso18_tn);
    char number[16];
    dtostrf(degrees, 1, 1, number);
    int width = display.getStrWidth(number);
    int x = centerX - (width + 6) / 2;
    display.drawStr(x, baseline, number);
    display.drawCircle(x + width + 3, baseline - 15, 2);
}

void drawUi() {
    const int dotCount = 10;
    int litDots = 0;
    if (engineRpm >= 0) {
        litDots = (int)min(10L, (long)engineRpm * dotCount / shiftRpm);
    }
    bool shiftAlert = engineRpm >= shiftRpm;

    for (int i = 0; i < dotCount; ++i) {
        int x = 10 + i * 12;
        bool filled = shiftAlert ? frameBlinkOn : i < litDots;
        if (filled) display.drawDisc(x, 9, 4);
        else display.drawCircle(x, 9, 4);
    }

    // Large gear number beneath the RPM dots.
    display.setFont(u8g2_font_logisoso24_tn);
    if (currentGear[0] == '-') {
        display.setFont(u8g2_font_6x13_tr);
        int x = (128 - display.getStrWidth(currentGear)) / 2;
        display.drawStr(x, 51, currentGear);
    } else {
        int x = (128 - display.getStrWidth(currentGear)) / 2;
        display.drawStr(x, 55, currentGear);
    }

    display.setFont(u8g2_font_6x13_tr);
    display.drawStr(17, 81, "PITCH");
    display.drawStr(85, 81, "ROLL");
    drawDegreeReading(32, 105, pitch);
    drawDegreeReading(96, 105, roll);

    display.setFont(u8g2_font_6x13_tr);
    char tempText[24];
    if (temperature == DEVICE_DISCONNECTED_C) {
        snprintf(tempText, sizeof(tempText), "TEMP ERROR");
    } else {
        char value[12];
        dtostrf(temperature, 1, 1, value);
        snprintf(tempText, sizeof(tempText), "TEMP %s C", value);
    }
    display.drawStr((128 - display.getStrWidth(tempText)) / 2, 124, tempText);
}

