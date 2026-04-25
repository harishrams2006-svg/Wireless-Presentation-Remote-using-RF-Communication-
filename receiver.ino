#include <RH_ASK.h>
#include <SPI.h>
#include <Keyboard.h>

RH_ASK rf_driver;

void setup() {
  rf_driver.init();
  Keyboard.begin();
}

void loop() {
  uint8_t buf[10];
  uint8_t buflen = sizeof(buf);

  if (rf_driver.recv(buf, &buflen)) {

    String command = String((char*)buf);

    if (command == "NEXT") {
      Keyboard.press(KEY_RIGHT_ARROW);
      delay(100);
      Keyboard.releaseAll();
    }

    if (command == "PREV") {
      Keyboard.press(KEY_LEFT_ARROW);
      delay(100);
      Keyboard.releaseAll();
    }
  }
}
