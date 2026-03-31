/**************************************************************************
 *                        DECLARATION
 **************************************************************************/
/* LIBRARY *********************************/
// #include <OneWire.h>
// #include <DallasTemperature.h>
#include <DHT.h>
/* SENSOR DEFINITION ***********************/
#define DHT_PIN 32
#define DHTTYPE DHT22
// #define ONE_WIRE_BUS 18
#define PH_PIN 0
#define PH_OFFSET 0
/* SENSOR INSTANCES ************************/
DHT dht(DHT_PIN, DHTTYPE);
// OneWire oneWire(ONE_WIRE_BUS);
// DallasTemperature DallasTemperature(&oneWire);
/* MODBUS SENSOR **************************/
/*Ubah Untuk Sensor SeedStudio*/
#define CO2_slave 2
#define CO2_start 0x0002
#define CO2_quantity 1        //CO2
// #define PH_slave 3
// #define PH_start 0x0001
// #define PH_quantity 2         //Temp, pH
#define DO_slave 55
#define DO_start 0x0100
#define DO_quantity 2         //Temp, DO
#define TRB_slave 50
#define TRB_start 0x0100
#define TRB_quantity 2        //Temp, Trb
#define PT100_slave 5
#define PT100_start 0x0000
#define PT100_quantity 1
/* SENSOR DATA ***************************/
uint16_t CO2_DATA[CO2_quantity], TRB_DATA[TRB_quantity], DO_DATA[DO_quantity], PT100_DATA[PT100_quantity];
float v_ph,s_turbidity, s_ph, s_do, s_co2, s_water_temp, s_air_temp, s_air_hum;
/* TASK TIMER ***************************/
uint32_t t_historical_data = 5;
bool st_historical_data = false;
/**************************************************************************
 *                        CONFIGURATION
 **************************************************************************/
void config_sensor(){
  Serial.println("Konfigurasi Sensor");
  /* DS18B20 SENSOR ***/
  // DallasTemperature.begin();
  // DallasTemperature.setResolution(11);
  /* DHT22 SENSOR *****/
  dht.begin();
}
/**************************************************************************
 *                        MAIN FUNCTION
 **************************************************************************/
void handle_sensor(int sensorindex){
  switch (sensorindex) {
    case 0:
      Serial.println("Case 0");
      handle_dht22(); // Pertimbangkan untuk ganti sensor.
      break;
    case 1:
      Serial.println("Case 1");
      handle_turbidity();
      // handle_water_temp();
      break;
    case 2:
      Serial.println("Case 2");
      handle_ph();
      handle_pt100();
      break;
    case 3:
      Serial.println("Case 3");
      handle_do();
      break;
    case 4: 
      Serial.println("Case 4");
      handle_co2();
      break;
    default:
      break;
  }
}

void handle_kirim_data() {
  if(st_debug) Serial.println(t_historical_data);
  if (t_historical_data == 0) {
    st_historical_data = true;
    t_historical_data = 5;
  } else {
    t_historical_data--;
  }

  String _timeStamp = getTimeStamp(); 
  _timeStamp.replace(" ", "_");

  // PERBAIKAN: Gunakan ArduinoJson daripada String Concatenation
  // Kapasitas 512 byte cukup untuk data ini
  StaticJsonDocument<512> doc;

  doc["id_perangkat"] = s_id_perangkat;
  doc["turbidity"] = s_turbidity;
  doc["v_trbd"] = v_ph;
  doc["ph"] = s_ph;
  doc["do"] = s_do;
  doc["co2"] = s_co2;
  doc["water_temp"] = s_water_temp;
  doc["air_temp"] = s_air_temp;
  doc["air_hum"] = s_air_hum;
  doc["waktu"] = _timeStamp;
  doc["historical"] = st_historical_data; // Boolean otomatis dikonversi true/false

  String jsonData;
  serializeJson(doc, jsonData); // Konversi object ke String JSON yang valid

  String full_payload = "http://" + s_server_host + s_link_write_data + "||" + jsonData;
  add_list_http(full_payload);
  Serial.println(full_payload);
  st_historical_data = false;
}
/**************************************************************************
 *                        HELPER FUNCTION
 * Note on read_modbus(slave, start, quantity, useHolding)
 * useHolding 
    * True = readHoldingRegisters
    * Flase = readInputRegisters
 **************************************************************************/
/**************************************************************************
 *                        CO2 SENSOR 
 * Read: 0x30, Write: 0x60
 * 0x0000 : Humidity (0.1%)
 * 0x0001 : Temperature (0.1°C)
 * 0x0002 : CO2 (1PPM)
 * 0x0033 : Temp Cal (0.1)
 * 0x0038 : Hum Cal (0.1)
 * 0x003D : CO2 Cal (1)
 * 0x07D0 : Slave ID
 * 0x07D1 : Baudrate
 **************************************************************************/
void handle_co2(){
  if (read_modbus(CO2_slave, CO2_start, CO2_quantity, CO2_DATA, true)) {
    s_co2 = CO2_DATA[0] / 1.0;
    Serial.print("CO2: ");
    Serial.print(s_co2);
    Serial.println(" PPM");
  }
}
/**************************************************************************
 *                         PH SENSOR 
 * ANALOG SENSOR
 **************************************************************************/
void handle_ph(){
  v_ph = read_ads(PH_PIN);
  s_ph = 3.5 * v_ph + PH_OFFSET;
  Serial.print("Voltage: ");
  Serial.print(v_ph, 3);
  Serial.print(" V  |  pH: ");
  Serial.println(s_ph, 2);
}
/**************************************************************************
 *                         DO SENSOR 
 * Read: 0x30, Write: 0x60
 * 0x0100 : Temperature (0.1°C)
 * 0x0101 : DO (0.01mg/L)
 **************************************************************************/
void handle_do() {
  if (read_modbus(DO_slave, DO_start, DO_quantity, DO_DATA, true)) {
    s_water_temp = DO_DATA[0] / 10.0;   // °C
    s_do         = DO_DATA[1] / 100.0;  // mg/L
    Serial.print("Temperature: ");
    Serial.print(s_water_temp, 2);
    Serial.println(" C");
    Serial.print("DO: ");
    Serial.print(s_do, 2);
    Serial.println(" mg/L");
  }
}

/**************************************************************************
 *                        TURBIDITY SENSOR
 * Konversi nilai tegangan ke nilai turbidity
 * 0.0 - 5.0 V -> 0 - 3000 NTU
 * Persamaan: y = -1120.4x^2 + 5742.3x - 4352.9
 **************************************************************************/
void handle_turbidity() {
  if (read_modbus(TRB_slave, TRB_start, TRB_quantity, TRB_DATA, true)) {
    s_water_temp = TRB_DATA[0] / 10.0;   // °C
    s_turbidity  = TRB_DATA[1] / 10.0;   // NTU
    Serial.print("Temperature: ");
    Serial.print(s_water_temp, 1);
    Serial.println(" C");
    Serial.print("Turbidity: ");
    Serial.print(s_turbidity, 1);
    Serial.println(" NTU");
  }
}

/**************************************************************************
 *                         WATER TEMPERATURE SENSOR
 * Get water temperature using DS18B20 sensor
 **************************************************************************/
// void handle_water_temp() {
//   DallasTemperature.requestTemperatures();
//   float temp = DallasTemperature.getTempCByIndex(0);
//   // Jika error (sensor tidak terbaca)
//   if (temp == -127) {
//     s_water_temp = temp;
//   } else {
//     // update nilai sebelumnya hanya jika pembacaan valid
//     s_water_temp = temp;
//   }
//   Serial.print("Water Temp: ");
//   Serial.print(s_water_temp);
//   Serial.println(" °C");
// }
/**************************************************************************
 *                         AIR SENSOR
 * GET air temperature and humidity using DHT22 sensor
 **************************************************************************/
void handle_dht22(){
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    Serial.println("Failed to read from DHT sensor!");
    s_air_temp = 0;
    s_air_hum = 0;
  } else {
    s_air_temp = t;
    s_air_hum = h;

    Serial.print("Temperature: ");
    Serial.print(s_air_temp);
    Serial.print(" °C, Humidity: ");
    Serial.print(s_air_hum);
    Serial.println(" %");
  }
}
/**************************************************************************/
void handle_pt100() {
  if (read_modbus(PT100_slave, PT100_start, PT100_quantity, PT100_DATA, true)) {
    s_water_temp = PT100_DATA[0] / 10.0;   // °C
    Serial.print("PT100 Temperature: ");
    Serial.print(s_water_temp, 1);
    Serial.println(" C");
  }
}
