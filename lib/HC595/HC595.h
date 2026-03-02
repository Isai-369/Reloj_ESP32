#include<Arduino.h>

class HC595{  
  
private:
	
	uint8_t pinData  = 0xff, pinLatch = 0xff, pinClock = 0xff;	
	byte noDevice = 0x01;
	
public: 
		
	HC595(uint8_t pinData, uint8_t pinLatch, uint8_t  pinClock,uint8_t noDevice = 1){ 	
		
		this->pinData   = pinData;
		this->pinLatch  = pinLatch;
		this->pinClock  = pinClock;               
		this->noDevice  = noDevice; 
		
		pinMode(pinData,OUTPUT);
		pinMode(pinLatch,OUTPUT);
		pinMode(pinClock,OUTPUT);
		
		digitalWrite(pinData,false);
		digitalWrite(pinLatch,false);
		digitalWrite(pinClock,false);  
	}
	
	
	virtual void write(unsigned long dato){
				
		for(uint8_t i = 0 ; i < 8 * noDevice; i++){    
			 
			digitalWrite( pinData, bitRead( dato, ( 8 * noDevice - 1) - i ));
									
			digitalWrite(pinClock,true);        
			delayMicroseconds(10);
			digitalWrite(pinClock,false);  
		}

		digitalWrite(pinLatch,true);  
		delayMicroseconds(10);
		digitalWrite(pinLatch,false);        
	}
	
			
	void clear(){
			write(0x00);
		}  
};
