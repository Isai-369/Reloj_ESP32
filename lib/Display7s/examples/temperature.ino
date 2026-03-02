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

  
  float temperature = 25.7;
  char buffer[10];

  dtostrf(temperature, 4, 1, buffer);  // ancho 4, 1 decimal
  strcat(buffer, "*");
  display.print(buffer);
}

