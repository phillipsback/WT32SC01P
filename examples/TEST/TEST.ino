#include <WT32SC01P.h>

void setup() {
  M5.begin();
}

void loop() {
  M5.update();
  M5.Lcd.setCursor(10,10);
  M5.Lcd.printf("Touch:(%03d,%03d)", M5.touch.X, M5.touch.Y);
}
