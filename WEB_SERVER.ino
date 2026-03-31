#include <WebServer.h>
// #include <ESPmDNS.h>
#include <Update.h>

WebServer server(80);

uint32_t max_sketch_size = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
unsigned char use_storage;
unsigned long time_upload;

String web_page;
String msg="";
String cookie="";
String header_HTML = R"html(
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style type="text/css">
      body{ font-family: Arial, Helvetica, sans-serif; }
      .progress{ color:#fff!important;background-color: #f1f1f1;display: block;width: 50%; }
      .progress-bar{ background-color: #45a049;text-align: center;vertical-align: middle; }
      table{width: 100%; border-collapse: collapse; margin: 10px auto;background-color: #fff;font-size: 14px; }
      table tr{ height: 35px;background: #fafafa; }
      table th{ background: #333;color: white;font-weight: bold;font-size: 18px; }
      table td, th{ padding: 6px 6px 6px 10px;border: 1px solid #ccc; }
      table tr:nth-of-type(odd){ background: #efefef; }
    </style>
  </head>
  )html";

void handle_web_server(){
  server.handleClient();
}
/**************************************************************************
 *                        CONFIGURATION
 **************************************************************************/
void config_web_server(){
  Serial.println("Konfigurasi Web Server");
  server.on("/", handle_show_root);  
  server.on("/login", handle_show_login);
  server.on("/save_login_page", handle_save_login);
  server.on("/information_page_show", handle_show_home);
  server.on("/list_ssid_show", handle_list_ssid);
  server.on("/delete_ssid", handle_delete_ssid);
  server.on("/add_ssid", handle_add_ssid);
  server.on("/search_ssid_show", handle_scan_ssid);
  server.on("/setting_page_show", handle_show_setting);
  server.on("/save_setting", handle_save_setting);
  server.on("/update_show", handle_show_update);
  server.on("/update", HTTP_POST, [](){
    server.sendHeader("Connection", "close");
    delay(50);
    ESP.restart();
    }, [](){
    HTTPUpload& upload = server.upload();
    if(upload.status == UPLOAD_FILE_START){
      Serial.setDebugOutput(true);
      Serial.println("File update: " + upload.filename);
      if (!Update.begin(max_sketch_size)){
        Update.printError(Serial);
      }
      use_storage = 0;
      time_upload = millis();
    }
    else if(upload.status == UPLOAD_FILE_WRITE){
      unsigned char progress = upload.totalSize*100/max_sketch_size;
      if(use_storage < progress){
        use_storage = progress;
        Serial.printf("Progress: %d%%\n", use_storage);
      }
      if(Update.write(upload.buf, upload.currentSize) != upload.currentSize){
        Update.printError(Serial);
      }
    }
    else if(upload.status == UPLOAD_FILE_END){
      if(Update.end(true)){
        Serial.println("Upload selesai.");
        Serial.println("Waktu upload: " + String((millis()-time_upload)/1000) + " detik");
        Serial.println("Memory terpakai: " + String(upload.totalSize) + " bytes (" + String(use_storage) + "%) dari total " + String(max_sketch_size) + " bytes.");
        Serial.println("Rebooting...\n");
      }
      else{
        Update.printError(Serial);
      }
      Serial.setDebugOutput(false);
    }
    yield();
    }
  );

  server.onNotFound([](){
    server.send(404, "text/plain", "404: Not Found");
  });
  
  const char * headerkeys[] = {"User-Agent","Cookie"} ;
  size_t headerkeyssize = sizeof(headerkeys)/sizeof(char*);
  server.collectHeaders(headerkeys, headerkeyssize );
  server.begin();  
  server.enableDelay(false); 
}
/**************************************************************************
 *                        HELPER FUNCTION
 **************************************************************************/
bool autentikasi(){
  if(server.hasHeader("Cookie")){
    cookie = server.header("Cookie");
    if (cookie.indexOf("ESPSESSIONID=1") != -1){
      Serial.println("Berhasil Autentikasi");
      return true;
    }
  }
  Serial.println("Gagal Autentikasi");
  return false;
}
void redirect_to_login(){
  server.sendContent(
    "HTTP/1.1 301 OK\r\n"
    "Location: /login\r\n"
    "Cache-Control: no-cache\r\n"
    "\r\n"
  );
}
/**************************************************************************
 *                        MAIN FUNCTION
 **************************************************************************/
void handle_show_root(){
  if(!autentikasi()){
    redirect_to_login();
  } else{
    server.sendContent(
      "HTTP/1.1 301 OK\r\n"
      "Location: /information_page_show\r\n"
      "Cache-Control: no-cache\r\n"
      "\r\n"
    );
  }
}
/**************************************************************************/
void handle_show_login() {
  server.send(
    200,
    "text/html",
    "\n<!DOCTYPE html>"
    "\n<html lang='en'>"
    + header_HTML +
    R"html(
      <head>
        <style>
          body {
            font-family: Arial, sans-serif;
            background-color: #f4f4f4;
            margin: 0;
            padding: 0;
          }
          .center {
            width: 100%;
            max-width: 320px;
            margin: 80px auto;
            padding: 20px;
            background-color: #ffffff;
            border-radius: 8px;
            box-shadow: 0 4px 8px rgba(0, 0, 0, 0.1);
            text-align: center;
          }
          input[type='text'],
          input[type='password'] {
            width: 90%;
            padding: 10px;
            margin: 10px 0;
            border: 1px solid #ccc;
            border-radius: 4px;
            font-size: 14px;
          }
          input[type='submit'] {
            width: 95%;
            padding: 10px;
            background-color: #4CAF50;
            color: white;
            border: none;
            border-radius: 4px;
            font-size: 16px;
            cursor: pointer;
          }
          input[type='submit']:hover {
            background-color: #45a049;
          }
          .error {
            color: red;
            font-size: 13px;
            margin-top: 10px;
          }
        </style>
      </head>
      <body>
        <div class='center'>
          <p><strong>)html" + s_id_perangkat + R"html(</strong></p>
          <form action='/save_login_page' method='post'>
            <input type='text' name='username' maxlength='32' placeholder='Username' required>
            <input type='password' name='password' maxlength='32' placeholder='Password' required>
            <input type='submit' value='Login'>
          </form>
          <p class='error'>)html" + msg + R"html(</p>
        </div>
      </body>
      </html>
    )html"
  );
}

/**************************************************************************/
void handle_save_login(){
  if(server.hasArg("username") && server.hasArg("password")){
    if(server.arg("username") == "admin" && server.arg("password") == s_id_perangkat){
      Serial.println("Berhasil Masuk");
      server.sendContent(
        "HTTP/1.1 301 OK\r\n"
        "Set-Cookie: ESPSESSIONID=1\r\n"
        "Location: /information_page_show\r\n"
        "Cache-Control: no-cache\r\n"
        "\r\n"
      );
    } else{
      redirect_to_login();
      msg = "Username atau Password salah!";
    }
  }
}
/**************************************************************************/
void handle_show_home() {
  if (!autentikasi()) {
    redirect_to_login();
  } else {
    web_page =
      "\n<!DOCTYPE html>"
      "\n<html lang='id'>"
      + header_HTML +
      R"html(
        <head>
          <style>
            body {
              font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
              background-color: #f9f9f9;
              margin: 0;
              padding: 20px;
            }
            h2 {
              text-align: center;
              color: #333;
            }
            table {
              width: 90%;
              max-width: 600px;
              margin: 20px auto;
              border-collapse: collapse;
              background-color: #fff;
              box-shadow: 0 2px 6px rgba(0,0,0,0.1);
              border-radius: 8px;
              overflow: hidden;
            }
            th, td {
              padding: 12px 16px;
              text-align: left;
              border-bottom: 1px solid #ddd;
            }
            th {
              background-color: #f2f2f2;
              color: #555;
              width: 40%;
            }
            td {
              color: #333;
            }
            .button {
              padding: 10px 20px;
              margin: 10px;
              font-size: 14px;
              background-color: #4CAF50;
              color: white;
              border: none;
              border-radius: 4px;
              cursor: pointer;
              transition: background-color 0.3s;
            }
            .button:hover {
              background-color: #45a049;
            }
            .center {
              text-align: center;
              margin-top: 30px;
            }
          </style>
        </head>
        <body>
          <h2>Informasi Perangkat</h2>
          <table>
            <tr><th>Nama Proyek</th><td>)html" + s_project_name + R"html(</td></tr>
            <tr><th>Versi Proyek</th><td>)html" + s_project_version + R"html(</td></tr>
            <tr><th>ID Perangkat</th><td>)html" + s_id_perangkat + R"html(</td></tr>
            <tr><th>Host Server</th><td>)html" + s_server_host + R"html(</td></tr>
            <tr><th>Link Waktu</th><td>)html" + s_link_waktu + R"html(</td></tr>
            <tr><th>Link Write Data</th><td>)html" + s_link_write_data + R"html(</td></tr>
          </table>
          <div class='center'>
            <a href='/setting_page_show'><button class='button'>Konfigurasi Server</button></a>
            <a href='/list_ssid_show'><button class='button'>Konfigurasi WiFi</button></a>
            <a href='/update_show'><button class='button'>Update</button></a>
          </div>
        </body>
        </html>
      )html";
    server.send(200, "text/html", web_page);
  }
}

/**************************************************************************/
void handle_list_ssid(){
  if(!autentikasi()){
    redirect_to_login();
  } else if(cookie.indexOf("ESPSESSIONID=1") != -1){
    String select_ssid = "";
    if(server.hasArg("select_ssid")){
      select_ssid = server.arg("select_ssid");
    }
    String daftar_ssid;
    for(int i = 0; i < max_ssid; ++i){
      if(s_ssid_name[i].length() > 0){
        daftar_ssid +=
        "\n<tr>"
        "\n<td align='center'>" + s_ssid_name[i] + "</td>"
        "\n<td align='center'>" + s_ssid_password[i] + "</td>"
        "\n<td align='center'><button type='button' onclick=\"window.location.href='/delete_ssid?ssid_name=" + s_ssid_name[i] + "'\">Delete</button></td>"
        "\n</tr>";
      }
    }
    server.send(
      200, 
      "text/html",
      "\n<!DOCTYPE html>"
      "\n<html>"
      + header_HTML +
      R"html(
        <body>
          <h2>Daftar SSID</h2>
          <table>
          <thead>
          <tr>
            <th align='center'><b>SSID<b></th>
            <th align='center'><b>Password<b></th>
            <th align='center'><b>Aksi<b></th>
          </tr>
          </thead>
          <tbody>
          )html" + daftar_ssid + R"html(
          </tr>
          <form action='add_ssid'>
            <td align='center'><input type='text' name='add_ssid' maxlength='31' value=')html" + select_ssid +R"html(' required style='width:160px;text-align:center;'></td>
            <td align='center'><input type='text' name='add_password' maxlength='31' value='' style='width:210px;text-align:center;'></td>
            <td align='center'><input type='submit' value='Add'></td>
          </form>
          </tr>
          </tbody>
          </table>
          <div align='right'> 
          <a href='/search_ssid_show'><button class='button'>Scan</button></a>
          <a href='/information_page_show'><button class='button'>Kembali</button></a>
          </div>
        </body>
        </html>
    )html"
    );
  }
  cookie = "";
}
/**************************************************************************/
void handle_delete_ssid(){
  if(!autentikasi()){
    redirect_to_login();
  } else if(cookie.indexOf("ESPSESSIONID=1") != -1){
    delete_ssid(server.arg("ssid_name"));
    server.sendContent(
      "HTTP/1.1 301 OK\r\n"
      "Location: /list_ssid_show\r\n"
      "Cache-Control: no-cache\r\n"
      "\r\n"
    );
  }
}
/**************************************************************************/
void handle_add_ssid(){
  if(!autentikasi()){
    redirect_to_login();
  } else if(cookie.indexOf("ESPSESSIONID=1") != -1){
    Serial.println("Tambah SSID");
    if(server.hasArg("add_ssid") && server.hasArg("add_password")){
      Serial.println("Masuk ke argumen");
      add_ssid(server.arg("add_ssid"), server.arg("add_password"));
    }
    server.sendContent(
      "HTTP/1.1 301 OK\r\n"
      "Location: /list_ssid_show\r\n"
      "Cache-Control: no-cache\r\n"
      "\r\n"
    );
  }
  cookie = "";
}
/**************************************************************************/
void handle_scan_ssid(){
  if(!autentikasi()){
    redirect_to_login();
  } else if(cookie.indexOf("ESPSESSIONID=1") != -1){
    int n = WiFi.scanNetworks();
    String SSID_page = "";
    if(n>0){
      SSID_page = 
      R"html(
        <form action='list_ssid_show' method='get'>
        <table>
        <thead>
        <tr>
          <th align='center'><b>SSID<b></th>
          <th align='center'><b>Ch<b></th>
          <th align='center'><b>Sinyal<b></th>
          <th align='center'><b>Pilih<b></th>
        </tr>
        </thead>
        <tbody>
      )html";
      for(int i = 0; i < n; ++i){
        SSID_page += 
        "\n<tr>"
        "\n<td align='center'>" + WiFi.SSID(i) + "</td>"
        "\n<td align='center'>" + String(WiFi.channel(i)) + "</td>"
        "\n<td align='center'>" + String(WiFi.RSSI(i)) + " dBm</td>"
        "\n<td align='center'><input type='radio' name='select_ssid' value='" + WiFi.SSID(i) + "'></td>"
        "\n</tr>";
      }
      SSID_page +=
      "\n</tbody>"
      "\n</table>"
      "\n<div align='right'><input type='submit' value='Pilih'></div><br>"
      "\n</form>";
    }
    server.send(
      200, 
      "text/html",
      "\n<!DOCTYPE html>"
      "\n<html>"
      + header_HTML +
      R"html(
        <body>
          <h2>Scan SSID</h2>
          <p>Hasil scan SSID:</p>
          )html" + SSID_page + R"html(
          <div align='right'><a href='/search_ssid_show'><button class='button'>Rescan</button></a></div>
          <br>
          <div align='right'><a href='/list_ssid_show'><button class='button'>Kembali</button></a></div>
        </body>
        </html>
      )html"
    );
    WiFi.scanDelete();
  }
  cookie = "";
}

void handle_show_setting() {
  // Used to set Host server, link waktu, and link write data
  if (!autentikasi()) {
    redirect_to_login();
  } else if (cookie.indexOf("ESPSESSIONID=1") != -1) {
    String setting_page =
      "\n<!DOCTYPE html>"
      "\n<html lang='id'>"
      + header_HTML +
      R"html(
        <head>
          <style>
            body {
              font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
              background-color: #f4f4f4;
              margin: 0;
              padding: 20px;
            }
            h2 {
              text-align: center;
              color: #333;
            }
            form {
              max-width: 500px;
              margin: 30px auto;
              background-color: #fff;
              padding: 25px;
              border-radius: 10px;
              box-shadow: 0 4px 8px rgba(0,0,0,0.1);
            }
            label {
              display: block;
              margin-bottom: 6px;
              font-weight: bold;
              color: #555;
            }
            input[type='text'] {
              width: 100%;
              padding: 10px;
              margin-bottom: 20px;
              border: 1px solid #ccc;
              border-radius: 5px;
              font-size: 14px;
            }
            input[type='submit'] {
              width: 100%;
              padding: 12px;
              background-color: #4CAF50;
              color: white;
              border: none;
              border-radius: 5px;
              font-size: 16px;
              cursor: pointer;
              transition: background-color 0.3s;
            }
            input[type='submit']:hover {
              background-color: #45a049;
            }
            .button {
              background-color: #888;
              color: white;
              padding: 10px 16px;
              border: none;
              border-radius: 5px;
              font-size: 14px;
              cursor: pointer;
              margin-top: 20px;
              float: right;
            }
            .button:hover {
              background-color: #666;
            }
          </style>
        </head>
        <body>
          <h2>Pengaturan</h2>
          <form action='/save_setting' method='post'>
            <label for='host_server'>Host Server:</label>
            <input type='text' id='host_server' name='host_server' value=')html" + s_server_host + R"html(' required>

            <label for='link_waktu'>Link Waktu:</label>
            <input type='text' id='link_waktu' name='link_waktu' value=')html" + s_link_waktu + R"html(' required>

            <label for='link_write_data'>Link Write Data:</label>
            <input type='text' id='link_write_data' name='link_write_data' value=')html" + s_link_write_data + R"html(' required>

            <input type='submit' value='Simpan'>
          </form>
          <div style='max-width: 500px; margin: 0 auto;'>
            <a href='/information_page_show'><button class='button'>Kembali</button></a>
          </div>
        </body>
        </html>
      )html";
    server.send(200, "text/html", setting_page);
  }
}


void handle_save_setting(){
  if(!autentikasi()){
    redirect_to_login();
  } else if(cookie.indexOf("ESPSESSIONID=1") != -1){
    if(server.hasArg("host_server") && server.arg("host_server") != s_server_host){
      s_server_host = server.arg("host_server");
      spiffs_save(f_server_host, s_server_host);
    }
    if(server.hasArg("link_waktu") && server.arg("link_waktu") != s_link_waktu){
      s_link_waktu = server.arg("link_waktu");
      spiffs_save(f_link_waktu, s_link_waktu);
    }
    if(server.hasArg("link_write_data") && server.arg("link_write_data") != s_link_write_data){
      s_link_write_data = server.arg("link_write_data");
      spiffs_save(f_link_write_data, s_link_write_data);
    }
    server.sendContent(
      "HTTP/1.1 301 OK\r\n"
      "Location: /information_page_show\r\n"
      "Cache-Control: no-cache\r\n"
      "\r\n"
    );
  }
  cookie = "";
}

void handle_show_update(){
  if(!autentikasi()){
    redirect_to_login();
  } else if(cookie.indexOf("ESPSESSIONID=1") != -1){
    String update_page = 
      "\n<!DOCTYPE html>"
      "\n<html>"
      + header_HTML +
      R"html(
        <body>
          <h2>Update Perangkat</h2>
          <form action='/update' method='post' enctype='multipart/form-data'>
            <input type='file' name='update_file' accept='.bin' required>
            <input type='submit' value='Update'>
          </form>
          <div align='right'><a href='/information_page_show'><button class='button'>Kembali</button></a></div>
        </body>
        </html>
      )html";
    server.send(200, "text/html", update_page);
  }
  cookie = "";
}