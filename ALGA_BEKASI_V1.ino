#include <ArduinoJson.h>
/************************* DEBUG *********************************/
bool st_debug = true;
bool st_debug_cpu = false;
/************************* Variable Sistem *********************************/
#define d_project_name "ALGAE_BEKASI_V0"
#define d_project_version "0.1"
#define d_id_perangkat "ALGAE_BEKASI_V0"
#define d_server_host "algaepark-iot.com"
const char* f_project_name = "/project_name.txt";
const char* f_project_version = "/project_version.txt";
const char* f_id_perangkat = "/id_perangkat.txt";
const char* f_server_host = "/server_host.txt";
String s_project_name;
String s_project_version;
String s_id_perangkat;
String s_server_host;
/************************* Variable Umum Sistem *********************************/
#define d_ap_ssid "ALGAE_BEKASI_V0"
#define d_ap_password "ALGAE_BEKASI_V0"
// String link_waktu = "/treealgae/datetime.php";
// String link_write_data = "/treealgae/write_data.php";

String s_link_waktu;
String s_link_write_data;
#define d_link_waktu "/public_api/datetime.php"
#define d_link_write_data "/public_api/write_data_bekasi.php"
const char* f_link_waktu = "/link_waktu.txt";
const char* f_link_write_data = "/link_write_data.txt";

String s_mac;
TaskHandle_t task0_handle;
TaskHandle_t task1_handle;
SemaphoreHandle_t mutex_http;

/************************* Setup Code *************************/
void setup(){
  Serial.begin(115200);
  
  mutex_http = xSemaphoreCreateMutex();
  
  config_spiffs();
  load_config();

  config_ads();
  config_modbus();
  config_sensor();

  config_wdt();
  config_core_0();
  config_core_1();
  config_CPU();

  wifi_config();
  wifi_STA_connect();
  config_async_http();
  config_web_server();
  delay(5000);
}

/************************* Loop Code *************************/
void loop(){
}