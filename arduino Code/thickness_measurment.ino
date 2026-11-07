#include "driver/pcnt.h"

#define INPUT_PIN 41 


float thickness[] = {0.04, 0.2, 0.63, 5.0}; 


long frequencies[] = {860000, 874000, 885000, 7956000}; 
const int numPoints = 4;

void setup() {
  Serial.begin(115200);
  delay(1000); 

  pcnt_config_t pcnt_config = {
    .pulse_gpio_num = INPUT_PIN,
    .ctrl_gpio_num = -1,             
    .lctrl_mode = PCNT_MODE_KEEP,
    .hctrl_mode = PCNT_MODE_KEEP,
    .pos_mode = PCNT_COUNT_INC,      
    .neg_mode = PCNT_COUNT_DIS,      
    .counter_h_lim = 30000,          
    .counter_l_lim = -30000,
    .unit = PCNT_UNIT_0,
    .channel = PCNT_CHANNEL_0,
  };

  pcnt_unit_config(&pcnt_config);
  pcnt_counter_pause(PCNT_UNIT_0);
  pcnt_counter_clear(PCNT_UNIT_0);
  pcnt_counter_resume(PCNT_UNIT_0);
}

long getFrequency() {
  int16_t count;
  long readings[15];
  
  for(int i = 0; i < 15; i++) {
    pcnt_counter_clear(PCNT_UNIT_0); 
    delay(10); 
    pcnt_get_counter_value(PCNT_UNIT_0, &count); 
    readings[i] = (long)count * 100; 
  }
  
  // DSP Median Filter
  for (int i = 0; i < 14; i++) {
    for (int j = i + 1; j < 15; j++) {
      if (readings[j] < readings[i]) {
        long temp = readings[i];
        readings[i] = readings[j];
        readings[j] = temp;
      }
    }
  }
  return readings[7]; 
}

void loop() {
  long currentFreq = getFrequency();
  float estimatedThickness = -1.0; 

  // Piecewise Linear Interpolation
  for (int i = 0; i < numPoints - 1; i++) {
    long f1 = frequencies[i];
    long f2 = frequencies[i+1];
    
    if ((currentFreq <= f1 && currentFreq >= f2) || (currentFreq >= f1 && currentFreq <= f2)) {
      float t1 = thickness[i];
      float t2 = thickness[i+1];
      estimatedThickness = t1 + (currentFreq - f1) * (t2 - t1) / (f2 - f1);
      break;
    }
  }

  Serial.print("Freq: ");
  Serial.print(currentFreq);
  Serial.print(" Hz | Thickness: ");
  
  if (estimatedThickness == -1.0) {
    Serial.println("Out of Range");
  } else {
    Serial.print(estimatedThickness, 2); 
    Serial.println(" mm");
  }

  delay(200); 
}