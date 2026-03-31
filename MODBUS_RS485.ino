/**************************************************************************
 *                        DECLARATION
 **************************************************************************/
/* LIBRARY *********************************/
 #include <ModbusMaster.h>
/* DEFINITION ******************************/
#define RXD2 16
#define TXD2 17
#define RE_DE 4
/* INSTANCES *******************************/
HardwareSerial modbusSerial(2);
ModbusMaster modbus; 
/**************************************************************************
 *                        CONFIGURATION
 **************************************************************************/
void preTransmission() {
  digitalWrite(RE_DE, HIGH);
}
void postTransmission() {
  digitalWrite(RE_DE, LOW);
}
void config_modbus(){
  Serial.println("Konfigurasi Modbus");
  modbusSerial.begin(9600, SERIAL_8N1, RXD2, TXD2);
  pinMode(RE_DE, OUTPUT);
  digitalWrite(RE_DE, LOW);
  modbus.preTransmission(preTransmission);
  modbus.postTransmission(postTransmission);
}
/**************************************************************************
 *                        MAIN FUNCTION
 **************************************************************************/
bool read_modbus(uint8_t slave, uint16_t start, uint16_t quantity, uint16_t *data, bool useHolding) {
  modbus.begin(slave, modbusSerial);
  int8_t result;
  
  if (useHolding) {
    result = modbus.readHoldingRegisters(start, quantity); // Function Code 0x03
  } else {
    result = modbus.readInputRegisters(start, quantity);   // Function Code 0x04
  }
  
  if (result == modbus.ku8MBSuccess) {
    for (uint8_t i = 0; i < quantity; i++) {
      data[i] = modbus.getResponseBuffer(i);
    }
    return true;
  } else {
    Serial.print("Read failed: ");
    Serial.println(result);
    return false;
  }
}

  
