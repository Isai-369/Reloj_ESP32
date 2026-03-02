//-----Librrias del Proyecto
#include <Arduino.h>
#include <WiFi.h>
#include "time.h"
#include <display7s.h>
#include <credentials.h>

//-----Objeto display
Display7s display(25,26,27); // DATA, LATCH, CLOCK

//-----Variables para conectarse con el servidor 
const char* ntpServer1 = "3.mx.pool.ntp.org";
const char* ntpServer2 =  "pool.ntp.org";
const char* ntpServer3 =  "time.nist.gov";

const long gmtOffset_sec = -21600;
const int daylightOffset_sec = 0;//3600;

//-----variables de hora y calendario:
uint8_t h, m, s;
uint8_t day,month,year;


void displayTask(void * parameter) {
  while(true) {
    display.update();
    vTaskDelay(1 / portTICK_PERIOD_MS);  // refresco cada 1 ms
  }
}


void setup() {

  Serial.begin(115200);
  Serial.println("\nReloj con ESP32");

  xTaskCreatePinnedToCore(
    displayTask,      // función
    "Display Task",   // nombre
    2048,             // stack (mejor un poco más grande)
    NULL,
    1,                // prioridad baja
    NULL,
    1                 // Core 1 (el mismo donde corre loop)
  );

  //Aágamos los leds (Aqui podremos conectar mas dispositivos: Buzzer, rele, etc..)
  display.digitalWrite(0,false);
  display.digitalWrite(1,false);
  display.digitalWrite(2,false);
  display.digitalWrite(3,false);
  
  display.print("hola");delay(1000);
  display.print("ing ");delay(1000);
  display.print("isai");delay(1000);
  display.clear();
  
  
  //-----Configuracion de conexión WiFi:
  IPAddress local_IP(192,168,0,28);      // IP que quieres dar al ESP
  IPAddress gateway(192,168,0,1);        // puerta de enlace
  IPAddress subnet(255,255,255,0);       // máscara de subred
  IPAddress primaryDNS(8,8,8,8);         // opcional: DNS
  IPAddress secondaryDNS(8,8,4,4);       // opcional: DNS

  WiFi.config(local_IP, gateway, subnet, primaryDNS,secondaryDNS);
  
  WiFi.begin(ssid, password);

  //----Mostrar sistema cargando-----  
  uint8_t cont = 1;
  char buffer[5];  // 4 caracteres + null

  while (WiFi.status() != WL_CONNECTED) {

      // llenar todo con espacios
      for (int i = 0; i < 4; i++) buffer[i] = ' ';
      
      // colocar guiones según cont
      for (int i = 0; i < cont; i++) {
          buffer[i] = '-';
      }

      buffer[4] = '\0';

      display.print(buffer);
      Serial.print(".");

      cont++;
      if (cont > 4) {
          cont = 0;
      }

      delay(200);
  }

  // -----Ssitema conectado a Wifi-----
  display.print("con.");delay(1000);
  
  Serial.println("\nConectado a WiFi!");

  
  // -----Conectamos a NTP-----
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer1, ntpServer2, ntpServer3);

  pinMode(LED_BUILTIN,OUTPUT);
  digitalWrite(LED_BUILTIN,false);
}


void loop() {

  static unsigned long lastNTP = 0;

  if(millis() - lastNTP >= 1000){      // actualizar hora cada segundo
    lastNTP+=1000;

    struct tm timeinfo;

    if( getLocalTime(&timeinfo) ){
  
      h = (timeinfo.tm_hour % 12 == 0) ? 12 : timeinfo.tm_hour % 12;
      m = timeinfo.tm_min;
      s = timeinfo.tm_sec;

      day   = timeinfo.tm_mday;
      month = timeinfo.tm_mon + 1;
      year  = (timeinfo.tm_year + 1900) % 100;
    
      Serial.printf("%02i:%02i:%02i\t",h,m,s);                       
      Serial.printf("%02i/%02i/%02i\n",day,month,year);
    }

    display.updateClock(h,m);
  }  
}