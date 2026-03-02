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

  uint8_t m = 17, s =38;
  char buffer[10];
  sprintf(buffer,"%2i.%2i",m,s);
  display.print(buffer);
}