#include <IRremote.h>

// Button pins
const int forwardBtn = 2;
const int leftBtn = 3;
const int rightBtn = 4;

#define FORWARD_CODE 0x1FE48B7
#define LEFT_CODE 0x1FE807F
#define RIGHT_CODE 0x1FEC03F

unsigned long lastSendTime = 0;
const unsigned long sendInterval = 120;  // Send every 120 ms

void setup() {
  pinMode(forwardBtn, INPUT_PULLUP);
  pinMode(leftBtn, INPUT_PULLUP);
  pinMode(rightBtn, INPUT_PULLUP);

  IrSender.begin(9);  // IR LED on pin 9
}

void loop() {
  bool fwd = digitalRead(forwardBtn) == LOW;
  bool lft = digitalRead(leftBtn) == LOW;
  bool rgt = digitalRead(rightBtn) == LOW;

  // Only send if a button is pressed and time has passed
  if (millis() - lastSendTime > sendInterval) {
    if (fwd) {
      IrSender.sendNEC(FORWARD_CODE, 32);
      lastSendTime = millis();
    } else if (lft) {
      IrSender.sendNEC(LEFT_CODE, 32);
      lastSendTime = millis();
    } else if (rgt) {
      IrSender.sendNEC(RIGHT_CODE, 32);
      lastSendTime = millis();
    }
  }
}
