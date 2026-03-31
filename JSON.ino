

void deserialize_Json(const String& dt_Json) {
  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, dt_Json);
  if (error) {
      Serial.print("JSON Parsing Failed: ");
      Serial.println(error.c_str());
      return;
  }
  
  //Adjust sesuai data yang dibutuhkan
  if (doc.containsKey("Tahun")) set_tahun(doc["Tahun"].as<String>());
  if (doc.containsKey("Bulan")) set_bulan(doc["Bulan"].as<String>());
  if (doc.containsKey("Tanggal")) set_tanggal(doc["Tanggal"].as<String>());
  if (doc.containsKey("Jam")) set_jam(doc["Jam"].as<String>());
  if (doc.containsKey("Menit")) set_menit(doc["Menit"].as<String>());
  if (doc.containsKey("Detik")) set_detik(doc["Detik"].as<String>());
}