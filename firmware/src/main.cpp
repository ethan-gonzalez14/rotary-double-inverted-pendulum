#include <Arduino.h>

constexpr uint32_t kDtUs = 2000; // 2000 microseconds = 2 milliseconds
uint32_t last = 0;

void setup() {
  
}

void loop() {
  uint32_t now = micros();
if(now - last >= kDtUs) {
    last += kDtUs;
    //**************************
    

    
    
    
    
    
    
    
    
    
    //**************************
  }
}
