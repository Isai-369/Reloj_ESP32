#include <Arduino.h>
#include <HC595.h>
#include <tabla7s.h>

class Display7s:public HC595{

    private:
        uint8_t  reg0 = 0x00, reg1 = 0x00, reg2 = 0x00;
        uint16_t data = 0x0000;
        uint8_t  display_value[4] = { };
        uint8_t  pos = 0;

        //  reloj
        bool colonState = false;
        unsigned long lastBlink = 0;
        uint8_t hour = 0;
        uint8_t minute = 0;
        
    public:
        Display7s(uint8_t, uint8_t, uint8_t, uint8_t);
        ~Display7s();

        void print(const char* text);        
        void print(float value, uint8_t decimals);
        void print(int value);
        void clear();
        void writeLeds(uint8_t);
        void digitalWrite(uint8_t,bool);
        void update();
        void ledsOff();
        void ledsOn();

        void updateClock(uint8_t,uint8_t);
};

Display7s::Display7s(uint8_t pinData, uint8_t pinLatch,uint8_t pinClock,uint8_t noDevice = 2)
:HC595(pinData,pinLatch,pinClock,noDevice){
    clear();
}

Display7s::~Display7s(){}

void Display7s::print(const char* text){

    uint8_t pos = 0;
    
    uint8_t len = strlen(text);

    for(uint8_t i = 0; i < len && pos < 4; i++){

        char c = text[i];
        uint8_t value = 0x00;

        // 🔹 Número
        if(c >= '0' && c <= '9') value = tabla7s[c - '0'];
        
        // 🔹 Letras
        else if(c >= 'a' && c <= 'z') value = tabla7sAlfa[c - 'a'];
        
        // 🔹 Grado
        else if(c == '*') value = DEGREE;
        else if(c == '-') value = MENOS;
        else if(c == ' ') value = ESPACIO;        
        else continue;
        

        // 🔹 Si el siguiente carácter es punto, activarlo        
        if( (i + 1) < len && text[i+1] == '.'){
            value |= 0x80;   // activar punto decimal
            i++;             // saltar el '.'
        }

        display_value[pos++] = value;       
    }
}

void Display7s::print(float value, uint8_t decimals){

    char bufferFloat[10];  

    dtostrf(value, 0, decimals, bufferFloat);
    
    print(bufferFloat);
}

void Display7s::print(int value){

    char bufferInt[5];  // 4 dígitos + terminador
    itoa(value, bufferInt, 10);

    // Limpiar display_value
    for(uint8_t i=0; i<4; i++) display_value[i] = tabla7s[0];//ESPACIO;

    uint8_t len = strlen(bufferInt);
    uint8_t pos = 4 - len;  // derecha-justificado

    for(uint8_t i=0; i<len; i++){
        char c = bufferInt[i];
        display_value[pos+i] = tabla7s[c - '0'];
    }
}


void  Display7s::writeLeds(uint8_t value){
    reg2 = value & 0x0f;
}

void Display7s::digitalWrite(uint8_t pos,bool value){
    bitWrite(reg2,pos,!value);
}

void Display7s::ledsOff(){ 
    reg2 = 0x0f;
}

void Display7s::ledsOn(){ 
    reg2 = 0x00;
}

void Display7s::update(){

    reg0 = display_value[pos];

    reg1 = 0x01 << pos;

    data = (reg2 << 12) | (reg1 << 8) | reg0;

    write(data);

    pos++;
    if( pos >=4) pos=0;
}


void Display7s::updateClock(uint8_t h, uint8_t m){

    display_value[0] = tabla7s[h / 10];
    display_value[1] = tabla7s[h % 10];
    display_value[2] = tabla7s[m / 10];
    display_value[3] = tabla7s[m % 10];

    if(millis() - lastBlink >= 1000){
        lastBlink += 1000;
        colonState = !colonState;
    }

    // aplicar estado actual del punto SIEMPRE
    if(colonState)  display_value[1] |= 0x80;
    else            display_value[1] &= ~0x80;
}

void Display7s::clear(){
    print("    ");
}