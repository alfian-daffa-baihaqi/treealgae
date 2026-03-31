#include "esp_task_wdt.h"
#define WDT_TIMEOUT 15
uint32_t task_0_millis, task_0_second, task_0_minute;
uint32_t task_1_millis, task_1_second, task_1_minute;
uint32_t task0_cpu_time, task1_cpu_time;
uint32_t task_x_millis, sensor_millis;
int sensor_index = 0;

/**************************************************************************
 *                        CONFIGURATION
 **************************************************************************/
void config_wdt(){
  esp_task_wdt_init(WDT_TIMEOUT, true);
}

void config_core_0(){
  xTaskCreatePinnedToCore(
    core_0_task,
    "core_0_task",
    10000,
    NULL,
    1,
    &task0_handle,
    0
  );
  esp_task_wdt_add(task0_handle);
}

void config_core_1(){
  xTaskCreatePinnedToCore(
    core_1_task,
    "core_1_task",
    10000,
    NULL,
    1,
    &task1_handle,
    1
  );
  esp_task_wdt_add(task1_handle);
}

/**************************************************************************
 *                        MAIN FUNCTION
 **************************************************************************/
void core_0_task(void *pvParameters){
  Serial.println("Task 0 bekerja di Core:" + String(xPortGetCoreID()));
  while(1){
    uint32_t start_time = micros();
    /*************************** Program 1ms*****************************/
    if(millis() - task_0_millis >= 1){
      task_0_millis = millis();
      handle_async_http();
      handle_web_server();
    }
    /*************************** Program 1 detik*****************************/
    if(millis() - task_0_second >= 1000){
      task_0_second = millis();
      esp_task_wdt_reset();
    }
    /*************************** Program 1 menit*****************************/
    if(millis() - task_0_minute >= 60000){
      task_0_minute = millis();
    }
    task0_cpu_time += (micros() - start_time);
    vTaskDelay(1);
  }
}

void core_1_task(void *pvParameters){
  Serial.println("Task 1 bekerja di Core:" + String(xPortGetCoreID()));
  while(1){
    uint32_t start_time = micros();
    /*************************** Program 1ms*****************************/
    if(millis() - task_1_millis >= 1){
      task_1_millis = millis();
    }
    //Reset Siklus Pembacaan
    if(millis() - task_x_millis >= 10000){
      if(st_debug) Serial.println("Reset Siklus Pembacaan Sensor");
      task_x_millis = millis();
      sensor_millis = millis();
      handle_kirim_data();
      sensor_index = 0;
    }
    //Eksekusi Sensor
    if(millis() - sensor_millis >= 1200){
      sensor_millis = millis();
      handle_sensor(sensor_index);
      sensor_index++;
    }
    /*************************** Program 1 detik*****************************/
    if(millis() - task_1_second >= 1000){
      task_1_second = millis();
      handle_wifi_AP();
      handle_wifi_STA();
      handle_time();
      if(millis() > 86400000){ //Restart Perangkat Setiap 1 hari
        Serial.println("Waktu sudah lebih dari 1 hari");
        Serial.println("Perangkat akan direset");
        ESP.restart();
      }
      esp_task_wdt_reset();
    }
    /*************************** Program 1 menit*****************************/
    if(millis() - task_1_minute >= 60000){
      task_1_minute = millis();
    }
    task1_cpu_time += (micros() - start_time);
    vTaskDelay(1);
  }
}
/**************************************************/
