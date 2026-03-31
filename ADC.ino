#include <Adafruit_ADS1X15.h>
Adafruit_ADS1115 ads;

void config_ads(){
  Serial.println("Konfigurasi ADS");
  if (!ads.begin()) {
    Serial.println("Failed to initialize ADS1115!");
  }
  ads.setGain(GAIN_ONE);
}

float read_ads(int pin_ads){
  if(pin_ads > 3){
    Serial.println("Invalid ADS1115 channel");
    return -1.0f;
  }
  int16_t raw_ads = ads.readADC_SingleEnded(pin_ads);
  float voltage_ads = ads.computeVolts(raw_ads);
  return roundf(voltage_ads * 1000) / 1000;  // Round to 3 decimal
}