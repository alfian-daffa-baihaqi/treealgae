#include <WiFi.h>
#define max_ssid 5
String d_ssid_name[max_ssid] = {"SSID", "MSIDAFFA", "SSID3", "SSID4", "SSID5"};
String d_ssid_password[max_ssid] = {"passwordnya", "12345678", "password3", "password4", "password5"};
String s_ssid_name[max_ssid];
String s_ssid_password[max_ssid];
const char* f_ssid_name[] = {"/ssid_name1.txt", "/ssid_name2.txt", "/ssid_name3.txt", "/ssid_name4.txt", "/ssid_name5.txt"};
const char* f_ssid_password[] = {"/ssid_password1.txt", "/ssid_password2.txt", "/ssid_password3.txt", "/ssid_password4.txt", "/ssid_password5.txt"};
String active_ssid = "";
unsigned int t_turn_off_AP = 300;
bool wifi_connected = false;
uint32_t wifi_disconnect;
/**************************************************************************
 *                        CONFIGURATION
 **************************************************************************/
void wifi_config(){
  Serial.println("Konfigurasi WiFi");
  s_mac = WiFi.macAddress();
  WiFi.mode(WIFI_AP_STA);
  WiFi.hostname(s_id_perangkat);
  WiFi.softAP(d_ap_ssid, d_ap_password);
}
/**************************************************************************
 *                        MAIN FUNCTION
 **************************************************************************/
void handle_wifi_AP(){
  if(WiFi.softAPgetStationNum()==0){
    if(t_turn_off_AP>0){
      t_turn_off_AP--;
      if(t_turn_off_AP==0){
        wifi_AP_dissable();
        //add_log("AP dimatikan oleh timer sistem");
      }
    }
  }
  else{
    t_turn_off_AP = 300;
  }
}
void handle_wifi_STA(){
  if (get_status_wifi() == "connected") {
    if (!wifi_connected) {
      Serial.println("WiFi terhubung.");
      Serial.print("Current ESP32 IP: ");
      Serial.println(WiFi.localIP());
      wifi_connected = true;
      //add_log()
    }
    wifi_disconnect = 0;
  } 
  else {
    if (wifi_connected) { //Apabila sebelumnya wifi terhubung
      Serial.println("Wifi terputus.");
      wifi_connected = false;
      wifi_STA_connect();
    }
    if(WiFi.softAPgetStationNum() > 0){
      wifi_disconnect = 0;
    } else {
      wifi_disconnect++;
    }

    if (wifi_disconnect >= 60) {
      Serial.println("Perangkat direstart karena jaringan");
      ESP.restart();
    }
  }
}
/**************************************************************************
 *                        HELPER FUNCTION
 **************************************************************************/
void default_SSID(){
  for(int i = 0; i < max_ssid; ++i){
    spiffs_save(f_ssid_name[i], d_ssid_name[i]); s_ssid_name[i] = d_ssid_name[i];
    spiffs_save(f_ssid_password[i], d_ssid_password[i]); s_ssid_password[i] = d_ssid_password[i];
  }
}
void load_SSID(){
  for(int i = 0; i < max_ssid; ++i){
    s_ssid_name[i] = spiffs_read(f_ssid_name[i]);
    s_ssid_password[i] = spiffs_read(f_ssid_password[i]);
  }
}
String get_status_wifi(){
  String s="disconnected";
  if(WiFi.status()==WL_CONNECTED){
    s="connected";
  }
  return s;
}
boolean add_ssid(String addSSID, String addPass){
  boolean add_status = false;
  if(addSSID.length() > 0){
    for(int i = 0; i < max_ssid; i++){
      if(s_ssid_name[i]==addSSID){
        Serial.println("Masuk Ke A");
        s_ssid_name[i] = addSSID;
        s_ssid_password[i] = addPass;
        spiffs_save(f_ssid_name[i], s_ssid_name[i]);
        spiffs_save(f_ssid_password[i], s_ssid_password[i]);
        add_status = true;
        break;
      }
    }
    if(add_status==false){
      for(int i = 0; i < max_ssid; i++){
        if(s_ssid_name[i]==""){
          Serial.println("Masuk Ke B");
          s_ssid_name[i] = addSSID;
          s_ssid_password[i] = addPass;
          spiffs_save(f_ssid_name[i], s_ssid_name[i]);
          spiffs_save(f_ssid_password[i], s_ssid_password[i]);
          add_status = true;
          break;
        }
      }
    }
  }
  return add_status;
}
boolean delete_ssid(String deleteSSID){
  boolean delete_status = false;
  for(int i = 0; i < max_ssid; ++i){
    if(s_ssid_name[i] == deleteSSID){
      s_ssid_name[i] = "";
      s_ssid_password[i] = "";
      spiffs_save(f_ssid_name[i], s_ssid_name[i]);
      spiffs_save(f_ssid_password[i], s_ssid_password[i]);
      delete_status = true;
      break;
    }
  }
  return delete_status;
}
/***************************** ACCESS POINT ********************************/
void wifi_AP_dissable(){
  WiFi.softAPdisconnect(true);
  t_turn_off_AP = 0;
}
void wifi_AP_enable(){
  WiFi.softAP(d_ap_ssid, d_ap_password);
  t_turn_off_AP = 300;
}
/***************************** STATION ********************************/
void wifi_STA_connect(){
  Serial.println("Mencari WiFi...");
  int n = WiFi.scanNetworks();
  if(n==0){
    Serial.println("Tidak ada WiFi yang ditemukan");
    return;
  }
  for(int i = 0; i < n; ++i){
    for(int x = 0; x < max_ssid; ++x){
      if(WiFi.SSID(i)==s_ssid_name[x]){
        active_ssid = s_ssid_name[x];
        WiFi.begin(s_ssid_name[x], s_ssid_password[x]);
        Serial.println("Connecting to " + s_ssid_name[x]);
        return;
      }
    }
  }
}
/**************************************************/
