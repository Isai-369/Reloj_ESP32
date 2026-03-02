#include <Arduino.h>
#include <display7s.h>

display7s display (2,3,4); //DATA LATCH CLOCK 

void setup() {

  display.ledsOff();
  
  display.digitalWrite(0,true);
  display.digitalWrite(3,true);  
}

void loop() {

  static unsigned long lastRefresh = 0;

  if(micros() - lastRefresh >= 1000){ // 1ms
      lastRefresh = micros();
      display.update();        
  }

  uint8_t h = 11, m = 59;
  display.updateClock(h,m);
}

