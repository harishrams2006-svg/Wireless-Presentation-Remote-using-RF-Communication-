# 📡 Wireless Presentation Remote using Arduino and RF Communication

## 📖 Overview
This project presents a low-cost and user-friendly wireless presentation remote system that enables users to control slides from a distance. The system uses RF (Radio Frequency) communication to transmit signals between a handheld transmitter and a receiver connected to a computer.

It allows slide navigation (Next/Previous) and includes a laser pointer for highlighting content during presentations.

---

## 🚀 Features
- Wireless slide control (Next / Previous)
- Integrated laser pointer
- Real-time response
- Range up to 10 meters
- Portable and battery-powered
- No soldering required (breadboard design)

---

## 🛠️ Components Used

### Hardware
- Arduino Nano (Transmitter)
- Pro Micro (Receiver)
- 433 MHz RF Transmitter (FS1000A)
- 433 MHz RF Receiver (KL-CW11)
- 650nm Laser Diode Module
- Push Buttons
- MB102 Breadboard
- Battery Pack

### Software
- Arduino IDE
- RadioHead Library
- Arduino Keyboard Library

---

## ⚙️ Working Principle
- The transmitter reads button inputs (Next/Previous)
- RF module sends signals wirelessly
- Receiver captures signals and decodes them
- Pro Micro converts signals into keyboard inputs
- Slides change on the connected computer

---

## 💻 Code Implementation

### 🔹 Transmitter Code (Arduino Nano)
```cpp
#include <RH_ASK.h>
#include <SPI.h>

RH_ASK rf_driver;

const int nextButton = 2;
const int prevButton = 3;

void setup() {
  rf_driver.init();
  pinMode(nextButton, INPUT);
  pinMode(prevButton, INPUT);
}

void loop() {
  if (digitalRead(nextButton) == HIGH) {
    rf_driver.send((uint8_t *)"NEXT", 4);
    rf_driver.waitPacketSent();
    delay(300);
  }

  if (digitalRead(prevButton) == HIGH) {
    rf_driver.send((uint8_t *)"PREV", 4);
    rf_driver.waitPacketSent();
    delay(300);
  }
}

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


 ## 🧪 How to Run
1. Upload transmitter code to Arduino Nano  
2. Upload receiver code to Pro Micro  
3. Connect Pro Micro to laptop via USB  
4. Power the transmitter  
5. Press buttons to control slides  

## 📊 Applications
- Classroom presentations  
- Business meetings  
- Seminars and workshops  

## 🎯 Advantages
- Low cost  
- Simple design  
- Easy to use  
- Portable  

## ⚠️ Limitations
- Limited range (~10 meters)  
- Susceptible to RF interference  

## 🔮 Future Improvements
- Increase range using better RF modules  
- Add rechargeable battery  
- Integrate Bluetooth/Wi-Fi  
- Add more control buttons  
