#line 1 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"

#include<Arduino.h>
#include<U8g2lib.h>

U8G2_SH1107_PIMORONI_128X128_1_HW_I2C display(
    U8G2_R0,
    U8X8_PIN_NONE
);

#line 10 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void setup();
#line 14 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void loop();
#line 10 "F:\\_DATA\\Boris\\4L60ePaddleShifters\\4L60ePaddleShifters.ino"
void setup() {
    Serial.begin(9600);
    display.begin();
}
void loop()
{
    display.firstPage();

    do {
        display.setFont(u8g2_font_6x10_tf);

        display.drawStr(0, 15, "TEST 1");
        display.drawStr(0, 35, "ARDUINO MEGA");
        display.drawStr(0, 55, "128 x 128");

        display.drawFrame(0, 65, 128, 63);

    } while (display.nextPage());
    delay(1000);
}
