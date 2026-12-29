#include "core/bus_HAL.h"
#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include <Arduino.h>
#include <interface.h>

#define BTN_PREV 4
#define BTN_NEXT 5
#define BTN_SEL  6
#define BTN_ESC  7

void _setup_gpio() {
    bruceConfigPins.irTx = -1;
    bruceConfigPins.irRx = -1;
    bruceConfigPins.rotation = 0;
    bruceConfigPins.badusb_bus = {(gpio_num_t)-1, (gpio_num_t)-1};
    bruceConfigPins.SDCARD_bus = {
        (gpio_num_t)21, (gpio_num_t)38, (gpio_num_t)18, (gpio_num_t)-1
    };
    bruceConfigPins.outer_bus = {(gpio_num_t)21, (gpio_num_t)38, (gpio_num_t)18, (gpio_num_t)15};
    bruceConfigPins.PN532_bus = {(gpio_num_t)21, (gpio_num_t)38, (gpio_num_t)18, (gpio_num_t)15};

    pinMode(BTN_PREV, INPUT_PULLUP);
    pinMode(BTN_NEXT, INPUT_PULLUP);
    pinMode(BTN_SEL,  INPUT_PULLUP);
    pinMode(BTN_ESC,  INPUT_PULLUP);
}

void _post_setup_gpio() {
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}

void _setBrightness(uint8_t brightval) { hal_bright_set(TFT_BL, brightval); }

void InputHandler(void) {
    static unsigned long lastPress = 0;
    static unsigned long selDownTime = 0;
    static bool selHandled = false;

    // Nút OK: bấm thả nhanh = Chọn (SelPress), nhấn giữ >= 0.6s = LongPress
    if (digitalRead(BTN_SEL) == LOW) {
        if (selDownTime == 0) {
            selDownTime = millis();
            selHandled = false;
        } else if (!selHandled && (millis() - selDownTime >= 600)) {
            LongPress = true;
            selHandled = true;
            lastPress = millis();
        }
        return;
    } else if (selDownTime > 0) {
        if (!selHandled && (millis() - selDownTime >= 30)) {
            SelPress = true;
            lastPress = millis();
        }
        selDownTime = 0;
        selHandled = false;
        return;
    }

    // Chống dội phím cho 3 nút điều hướng còn lại
    if (millis() - lastPress < 180) return;

    if (digitalRead(BTN_PREV) == LOW) {
        lastPress = millis();
        PrevPress = true;
    } else if (digitalRead(BTN_NEXT) == LOW) {
        lastPress = millis();
        NextPress = true;
    } else if (digitalRead(BTN_ESC) == LOW) {
        lastPress = millis();
        EscPress = true;
    }
}

void powerOff() {}

void checkReboot() {}
