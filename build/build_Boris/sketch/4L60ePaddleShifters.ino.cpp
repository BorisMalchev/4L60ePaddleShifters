#line 1 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"

#include<Arduino.h>
#include<U8g2lib.h>
#include<DallasTemperature.h>
#include<OneWire.h>

U8G2_SH1107_PIMORONI_128X128_1_HW_I2C display(
    U8G2_R0,
    U8X8_PIN_NONE
);

#define SENSOR_PIN 37

OneWire oneWire(SENSOR_PIN);
DallasTemperature sensors(&oneWire);

#line 17 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void setup();
#line 22 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void loop();
#line 32 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void tempsensor();
#line 41 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void dp();
#line 17 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void setup() {
    Serial.begin(9600);
    sensors.begin();
    display.begin();
}
void loop()
{
   tempsensor();
    dp();

    delay(1000);
}

float temperature = 0;

void tempsensor() {
    sensors.requestTemperatures();

    temperature = sensors.getTempCByIndex(0);

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");
}
void dp() {
    display.firstPage();

    do {
        display.setFont(u8g2_font_ncenB14_tr);
        display.drawStr(0, 20, "Temperature:");

        display.setCursor(0, 55);

        if (temperature == DEVICE_DISCONNECTED_C) {
            display.print("ERROR");
        } else {
            display.print(temperature);
            display.print(" C");
        }

    } while (display.nextPage());
}

