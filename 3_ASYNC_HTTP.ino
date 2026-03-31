#include <HTTPClient.h>
#define timeout_HTTP 500
unsigned long millis_receive_http;
boolean st_wait_receive;
String dt_HTTP;
String fb_HTTP;
/**************************************************************************
 *                        CONFIGURATION
 **************************************************************************/
void config_async_http(){
  Serial.println("Konfigurasi AsyncHTTPRequest");
  millis_receive_http = millis();
  st_wait_receive = false;
  dt_HTTP = "";
  fb_HTTP = "";
}
/**************************************************************************
 *                        MAIN FUNCTION
 **************************************************************************/
void handle_async_http(){
  if(st_wait_receive) handle_get_fb_http();
  else handle_send_http();
}
/**************************************************************************
 *                        HELPER FUNCTION
 **************************************************************************/
void add_list_http(String dt_List){
  // PERBAIKAN: Cek apakah Mutex valid dan bisa diambil (Tunggu max 10 tick)
  if (mutex_http != NULL && xSemaphoreTake(mutex_http, (TickType_t)10) == pdTRUE) {
    dt_HTTP += (dt_List + "\n");
    xSemaphoreGive(mutex_http); // PERBAIKAN: Lepaskan kunci setelah selesai
  } else {
    Serial.println("Gagal akses Mutex (Add HTTP)");
  }
}

void handle_send_http(){
  String b_api = "";
  
  // BAGIAN 1: AMBIL DATA DARI ANTRIAN (DILINDUNGI MUTEX)
  if (mutex_http != NULL && xSemaphoreTake(mutex_http, (TickType_t)10) == pdTRUE) {
    if(dt_HTTP.length() > 0){
      int newline_pos = dt_HTTP.indexOf("\n");
      if (newline_pos != -1) {
         b_api = dt_HTTP.substring(0, newline_pos);
         dt_HTTP.remove(0, newline_pos + 1); // Hapus dari antrian global segera
      }
    }
    xSemaphoreGive(mutex_http); // Lepas kunci agar Core 1 bisa isi data lagi
  }

  // BAGIAN 2: PROSES PENGIRIMAN (DI LUAR MUTEX AGAR TIDAK MEMBLOKIR)
  if(b_api.length() > 0 && get_status_wifi() == "connected"){
      unsigned int l_HTTP = b_api.length(); // Variable lama, untuk kompatibilitas logika

      if(b_api.indexOf("||") > 0){
        //POST METHOD
        int split_index = b_api.indexOf("||");
        String url = b_api.substring(0, split_index);
        String payload = b_api.substring(split_index + 2);
        
        HTTPClient http;
        http.begin(url);
        http.addHeader("Content-Type", "application/json");

        int httpResponseCode = http.POST(payload);
        if(httpResponseCode > 0){
          fb_HTTP = http.getString();
          st_wait_receive = true;
          millis_receive_http = millis() + timeout_HTTP;
        } else {
          Serial.println("Gagal menghubungkan ke " + url);
        }
        http.end();
      } else if(b_api.startsWith("http://")){
        //GET METHOD
        HTTPClient http;
        http.begin(b_api);
        int httpResponseCode = http.GET();
        if (httpResponseCode > 0) {
          fb_HTTP = http.getString();
          st_wait_receive = true;
          millis_receive_http = millis() + timeout_HTTP;
        } else {
          Serial.println("Gagal menghubungkan ke " + b_api);
        }
        http.end();
      } else{
        Serial.println("Format HTTP tidak valid: " + b_api);
      }
      // dt_HTTP.remove dipindah ke atas (Bagian 1)
  }
}


void handle_get_fb_http(){
  if(fb_HTTP.length() > 0){
    Serial.println("Respon HTTP: " + fb_HTTP);
    int header_HTTP = fb_HTTP.indexOf("\r\n\r\n");
    if(header_HTTP != -1){
      fb_HTTP.remove(0, header_HTTP+4);
    }
    if ((fb_HTTP.startsWith("{")) && (fb_HTTP.endsWith("}"))){
      deserialize_Json(fb_HTTP);
    }
    fb_HTTP = ""; 
  }else if(millis_receive_http < millis()){
    if(st_debug) Serial.println("Request HTTP Time Out");
    st_wait_receive = false;
  }
}
