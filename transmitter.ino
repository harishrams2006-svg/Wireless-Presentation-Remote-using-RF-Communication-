#include <RH_ASK.h>
#include <SPI.h>

RH_ASK rf_driver;

// Button pins
const int nextButton = 2;
const int prevButton = 3;

void setup() {
  rf_driver.init();

  pinMode(nextButton, INPUT_PULLUP);
  pinMode(prevButton, INPUT_PULLUP);
}

void loop() {

  // NEXT button pressed
  if (digitalRead(nextButton) == LOW) {
    const char *msg = "NEXT";
    rf_driver.send((uint8_t *)msg, strlen(msg));
    rf_driver.waitPacketSent();
    delay(300);
  }

  // PREVIOUS button pressed
  if (digitalRead(prevButton) == LOW) {
    const char *msg = "PREV";
    rf_driver.send((uint8_t *)msg, strlen(msg));
    rf_driver.waitPacketSent();
    delay(300);
  }
}
