#include <Arduino.h>

#define DEGREE   0x63
#define MENOS    0x40
#define ESPACIO  0x00

uint8_t const tabla7s[10] = { 
        0x3f,   //0
        0x06,   //1  
        0x5b,   //2
        0x4f,   //3
        0x66,   //4 
        0x6d,   //5
        0x7d,   //6 
        0x07,   //7 
        0x7f,   //8
        0x6f    //9 
};

uint8_t const tabla7sAlfa[27] = {
        0x77, //A
        0x7C, //B
        0x39, //C
        0x5E, //D
        0x79, //E
        0x71, //F
        0x7D, //G
        0x76, //H
        0x06, //I
        0x1E, //J
        0x00, //K
        0x38, //L
        0x00, //M
        0x54, //N
        0x5c, //O
        0x73, //P
        0x67, //Q
        0x50, //R
        0x6d, //S
        0x78, //T
        0x1c, //U
        0x00, //V
        0x00, //W
        0x00, //X
        0x6e, //Y
        0x00  //Z
};