/******************************************************/
#include "SPIFFS.h"
#define status_success 1
#define status_failed 0
/**************************************************************************
 *                        CONFIGURATION
 **************************************************************************/
void config_spiffs(){
  SPIFFS.begin(true);
}
/**************************************************************************
 *                        MAIN FUNCTION
 **************************************************************************/
void load_config(){
  Serial.println("Konfigurasi SPIFFS");
  spiffs_load();
  if(s_project_name == d_project_name){ //Jika project sama
    if(s_project_version != d_project_version){ //Jika versi beda
      Serial.println("Software baru diupgrade");
      s_project_version = d_project_version;
      spiffs_save(f_project_version, s_project_version);
    }
  }
  else{ //Jika project baru
    Serial.println("Software baru didownload");
    Serial.println("Proses format SPIFFS");
    spiffs_format();
    Serial.println("Proses default SPIFFS");
    spiffs_default();
  }
}
/**************************************************************************
 *                        HELPER FUNCTION
 **************************************************************************/
void spiffs_format(){
  SPIFFS.format();
}
void spiffs_load(){
  s_project_name = spiffs_read(f_project_name);
  s_project_version = spiffs_read(f_project_version);
  s_id_perangkat = spiffs_read(f_id_perangkat);
  s_server_host = spiffs_read(f_server_host);
  s_link_waktu = spiffs_read(f_link_waktu);
  s_link_write_data = spiffs_read(f_link_write_data);
  load_SSID();
}
void spiffs_default(){
  spiffs_save(f_project_name, d_project_name); s_project_name = d_project_name;
  spiffs_save(f_project_version, d_project_version); s_project_version = d_project_version;
  spiffs_save(f_id_perangkat, d_id_perangkat); s_id_perangkat = d_id_perangkat;
  spiffs_save(f_server_host, d_server_host); s_server_host = d_server_host;
  spiffs_save(f_link_waktu, d_link_waktu); s_link_waktu = d_link_waktu;
  spiffs_save(f_link_write_data, d_link_write_data); s_link_write_data = d_link_write_data;
  default_SSID();
}
boolean spiffs_save(String file_name, String file_data){
  boolean st_save = status_failed;
  File save_file = SPIFFS.open(file_name, "w");
  if(save_file){
    save_file.print(file_data);
    save_file.close();
    st_save = status_success;
  }
  return st_save;
}
String spiffs_read(String file_name){
  String file_data = "";
  File load_file = SPIFFS.open(file_name, "r");
  if(load_file){
    file_data = load_file.readString();
    load_file.close();
  }
  return file_data;
}





