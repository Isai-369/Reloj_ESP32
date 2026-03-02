#include <Arduino.h>
#include <display7s.h>
#include <Bounce2.h>

display7s display(2, 3, 4); // DATA, LATCH, CLOCK

// Pines de botones
const int pinInc = 7;
const int pinDec = 8;

// Objetos Bounce
Bounce buttonInc = Bounce();
Bounce buttonDec = Bounce();

int counter = 0;

void setup() {
  display.ledsOff();

  // Configuración botones con pullup interno y debounce 50ms
  buttonInc.attach(pinInc, INPUT_PULLUP);
  buttonInc.interval(25);

  buttonDec.attach(pinDec, INPUT_PULLUP);
  buttonDec.interval(25);

  // Mostrar contador inicial
  display.print(counter);
}

void loop() {
  static unsigned long lastRefresh = 0;

  // 🔹 Multiplexado del display cada 1 ms
  if (micros() - lastRefresh >= 1000) {
    lastRefresh += 1000;
    display.update();
  }

  // 🔹 Actualizar estados de los botones
  buttonInc.update();
  buttonDec.update();

  // 🔹 Incrementar si se presiona
  if (buttonInc.fell()) { // Detecta transición HIGH->LOW
    counter++;
    if(counter > 9999) counter = 0;    
  }

  // 🔹 Decrementar si se presiona
  if (buttonDec.fell()) {
    counter--;
    if(counter < 0) counter = 9999;
  }
  
  display.print(counter);
}