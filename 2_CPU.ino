#include <Ticker.h>
Ticker every_1s;
volatile float cpu0_usage = 0.0;
volatile float cpu1_usage = 0.0;
/**************************************************************************
 *                        CONFIGURATION
 **************************************************************************/
void config_CPU(){
  Serial.println("Konfigurasi Monitoring CPU");
  every_1s.attach(1, monitoring_CPU); //Jalankan setiap 1s
}
/**************************************************************************
 *                        MAIN FUNCTION
 **************************************************************************/
void monitoring_CPU(){
  if(st_debug_cpu) Serial.println("Execution Time CPU0: " + String(task0_cpu_time) + "ms; CPU1 Usage: " + String(task1_cpu_time) + "ms");
  cpu0_usage = (task0_cpu_time * 100.0) / 1000000.0; 
  cpu1_usage = (task1_cpu_time * 100.0) / 1000000.0;
  if (cpu0_usage > 100) cpu0_usage = 100;
  if (cpu1_usage > 100) cpu1_usage = 100;
  if(st_debug_cpu) Serial.println("CPU0 Usage: " + String(cpu0_usage) + "%; CPU1 Usage: " + String(cpu1_usage) + "%");
  task0_cpu_time = 0;
  task1_cpu_time = 0;
}
/*************************** HELPER FUNCTION *****************************/
String get_cpu0_usage(){
  return String(cpu0_usage);
}
String get_cpu1_usage(){
  return String(cpu1_usage);
}
/********************************************************/
