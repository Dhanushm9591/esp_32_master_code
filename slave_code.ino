// #include <WiFi.h>
// #include <WebServer.h>
// #include <HTTPClient.h>
// #include <ArduinoJson.h>
// #include <stdint.h>

// // --- RS485 / Drive config ---
// #define RXD2 16
// #define TXD2 17
// #define BAUD 9600

// // --- WiFi & Master config ---
// const char* AP_SSID = "MasterAP";
// const char* AP_PASS = "masterap123";
// const char* MASTER_IP = "192.168.4.1";
// // const char* AP_SSID = "master_hotspot";
// // const char* AP_PASS = "hexmoto_master123";
// // const char* MASTER_IP = "192.168.137.1";
// const int MASTER_PORT = 80;
// const char* MASTER_ENDPOINT = "/submit";
// const char* THIS_SLAVE_ID = "slave-10";

// WebServer server(80);

// // --- Cooperative pause gate for background ops ---
// volatile bool pauseBgOps = false;  // when true, background read/send are skipped [web:4][web:19]
// struct ScopePause {
//   ScopePause()  { pauseBgOps = true; }   // pause on enter [web:4][web:19]
//   ~ScopePause() { pauseBgOps = false; }  // resume on exit [web:4][web:19]
// };

// // --- Drive monitoring struct ---
// struct DriveMonitoringParams {
//   uint16_t Actual_Head, Actual_Flow, Total_Run_Hours, KWH, Total_Flow;
//   uint16_t PV_Current, Software_version, Motor_Run_Freq, Motor_RPM, motor_vll;
//   uint16_t motor_current_w_ph, motor_current_v_ph, motor_current_u_ph;
//   uint16_t fault_state, drive_mode, device_temperature, motor_current, DC_volts;
//   int Additional_status;
// };

// DriveMonitoringParams drive_monitoring_data;

// // --- Motor parameters storage (read from drive) ---
// struct StoredMotorParams {
//   uint16_t freqMax;
//   uint16_t controlType;
//   uint16_t ratedVoltage;
//   bool isValid;
// } storedParams = {0, 0, 0, false};

// String lastRawFrame = "";
// String lastRegisters = "";
// String lastSendStatus = "Never sent";
// String lastUpdateTime = "";

// // --- Motor Configuration Frames Structure ---
// struct MotorConfigFrames {
//   byte freqFrame[8];
//   byte ctrlTypeFrame[8];
//   byte ratedVoltFrame[8];
// };

// // ========== MODBUS CRC16 FUNCTION ==========
// uint16_t modbus_crc16(const uint8_t *buf, size_t len) {
//     uint16_t crc = 0xFFFF;
//     for (size_t i = 0; i < len; ++i) {
//         crc ^= buf[i];
//         for (int j = 0; j < 8; j++) {
//             if (crc & 1)
//                 crc = (crc >> 1) ^ 0xA001;
//             else
//                 crc >>= 1;
//         }
//     }
//     return crc;
// }

// // Helper to build a Modbus Write Single Register frame with CRC
// void buildFC06Frame(uint8_t slaveAddr, uint16_t regAddr, uint16_t value, uint8_t* frame) {
//   frame[0] = slaveAddr;
//   frame[1] = 0x06; // Function code
//   frame[2] = (regAddr >> 8) & 0xFF;
//   frame[3] = regAddr & 0xFF;
//   frame[4] = (value >> 8) & 0xFF;
//   frame[5] = value & 0xFF;

//   uint16_t crc = modbus_crc16(frame, 6);
//   frame[6] = crc & 0xFF;        // CRC Low
//   frame[7] = (crc >> 8) & 0xFF; // CRC High
// }

// // --- Predefined Modbus frames for each Motor Type + HP combination ---
// MotorConfigFrames getMotorConfigFrames(String motorType, String hp) {
//   MotorConfigFrames frames;

//   // We'll use register addresses:
//   // 0x2202 (8706) for Frequency
//   // 0x2205 (8709) for Control Type
//   // 0x2206 (8710) for Rated Voltage

//   uint16_t freqValue = 0;
//   uint16_t ctrlValue = 0;
//   uint16_t voltValue = 0;

//   // MOTOR 1 = PMSM
//   if (motorType == "MOTOR 1") {
//     if (hp == "1") { freqValue = 1000; ctrlValue = 1; voltValue = 90; }
//     else if (hp == "2") { freqValue = 1000; ctrlValue = 1; voltValue = 90; }
//     else if (hp == "3") { freqValue = 1000; ctrlValue = 1; voltValue = 230; }
//     else if (hp == "5") { freqValue = 1650; ctrlValue = 1; voltValue = 380; }
//     else if (hp == "7.5") { freqValue = 1650; ctrlValue = 1; voltValue = 380; }
//     else if (hp == "10") { freqValue = 1650; ctrlValue = 1; voltValue = 380; }
//   }
//   // MOTOR 2 = ACIM
//   else if (motorType == "MOTOR 2") {
//     if (hp == "1") { freqValue = 500; ctrlValue = 0; voltValue = 120; }
//     else if (hp == "2") { freqValue = 500; ctrlValue = 0; voltValue = 120; }
//     else if (hp == "3") { freqValue = 500; ctrlValue = 0; voltValue = 230; }
//     else if (hp == "5") { freqValue = 500; ctrlValue = 0; voltValue = 380; }
//     else if (hp == "7.5") { freqValue = 500; ctrlValue = 0; voltValue = 380; }
//     else if (hp == "10") { freqValue = 500; ctrlValue = 0; voltValue = 380; }
//   }
//   // MOTOR 3 = CHOKE
//   else if (motorType == "MOTOR 3") {
//     if (hp == "1") { freqValue = 500; ctrlValue = 0; voltValue = 120; }
//     else if (hp == "2") { freqValue = 500; ctrlValue = 0; voltValue = 120; }
//     else if (hp == "3") { freqValue = 500; ctrlValue = 0; voltValue = 190; }
//     else if (hp == "5") { freqValue = 500; ctrlValue = 0; voltValue = 190; }
//     else if (hp == "7.5") { freqValue = 500; ctrlValue = 0; voltValue = 190; }
//     else if (hp == "10") { freqValue = 500; ctrlValue = 0; voltValue = 190; }
//   }

//   // Build frames with automatic CRC calculation
//   buildFC06Frame(0x01, 0x2202, freqValue, frames.freqFrame);
//   buildFC06Frame(0x01, 0x2205, ctrlValue, frames.ctrlTypeFrame);
//   buildFC06Frame(0x01, 0x2206, voltValue, frames.ratedVoltFrame);

//   return frames;
// }

// // --- Helper functions ---
// String nowStr() {
//   time_t t = time(nullptr);
//   if (t == 0) return "-";
//   struct tm *tm = localtime(&t);
//   char buf[40];
//   strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
//   return String(buf);
// }

// // --- Send Modbus frame to drive ---
// void sendModbusFrame(byte *frame, int length) {
//   while (Serial2.available()) Serial2.read(); // clear RX buffer
//   // Serial.println("Sending Modbus frame:");
//   for (int i = 0; i < length; i++) {
//     Serial2.write(frame[i]);
//     // Serial.printf("%02X ", frame[i]);
//   }
//   // Serial.println();
//   Serial2.flush();
// }

// // --- Read single frame response and extract value ---
// uint16_t readSingleRegisterResponse(bool &success) {
//   unsigned long start = millis();
//   byte response[8];
//   int index = 0;
//   success = false;

//   Serial.print("Response: ");
//   while (millis() - start < 500) {
//     while (Serial2.available()) {
//       byte b = Serial2.read();
//       if (index < (int)sizeof(response)) {
//         response[index++] = b;
//         // Serial.printf("%02X ", b);
//       }
//     }
//   }
//   // Serial.println();

//   if (index < 6) {
//     // Serial.println("ERROR: No response or incomplete data");
//     return 0xFFFF;
//   }

//   if (response[1] != 0x06) {
//     // Serial.printf("ERROR: Invalid function code: 0x%02X\n", response[1]);
//     return 0xFFFF;
//   }

//   uint16_t value = (response[4] << 8) | response[5];
//   Serial.printf("✓ Extracted value: %u (0x%04X)\n", value, value);
//   success = true;
//   return value;
// }

// // --- Read response from drive (existing monitoring function) ---
// void readModbusResponse() {
//   unsigned long start = millis();
//   byte response[128];
//   int index = 0;
//   lastRawFrame = "";

//   while (millis() - start < 150) {
//     while (Serial2.available()) {
//       byte b = Serial2.read();
//       if (index < (int)sizeof(response)) response[index++] = b;
//       char buf[4];
//       sprintf(buf, "%02X ", b);
//       lastRawFrame += String(buf);
//     }
//   }

//   if (index >= 49) {
//     // drive_monitoring_data.Additional_status  = (response[3] << 8 | response[4]); // not required
//     drive_monitoring_data.DC_volts           = (response[5] << 8 | response[6]);
//     drive_monitoring_data.motor_current      = (response[7] << 8 | response[8]);
//     drive_monitoring_data.device_temperature = (response[9] << 8 | response[10]);
//     // drive_monitoring_data.drive_mode         = (response[11] << 8 | response[12]); // not required
//     drive_monitoring_data.fault_state        = (response[13] << 8 | response[14]);
//     drive_monitoring_data.motor_current_u_ph = (response[15] << 8 | response[16]);
//     drive_monitoring_data.motor_current_v_ph = (response[17] << 8 | response[18]);
//     drive_monitoring_data.motor_current_w_ph = (response[19] << 8 | response[20]);
//     // drive_monitoring_data.motor_vll          = (response[21] << 8 | response[22]); // not required
//     // drive_monitoring_data.Motor_RPM          = (response[23] << 8 | response[24]); // not required
//     drive_monitoring_data.Motor_Run_Freq     = (response[25] << 8 | response[26]);
//     drive_monitoring_data.Software_version   = (response[27] << 8 | response[28]);
//     drive_monitoring_data.PV_Current         = (response[29] << 8 | response[30]);
//     // drive_monitoring_data.Total_Flow         = (response[31]<<24 | response[32]<<16 | response[33]<<8 | response[34]); // not required
//     drive_monitoring_data.KWH                = (response[35]<<24 | response[36]<<16 | response[37]<<8 | response[38]);
//     // drive_monitoring_data.Total_Run_Hours    = (response[39]<<24 | response[40]<<16 | response[41]<<8 | response[42]); // not required
//     // drive_monitoring_data.Actual_Flow        = (response[43]<<24 | response[44]<<16 | response[45]<<8 | response[46]); // not required
//     // drive_monitoring_data.Actual_Head        = (response[47]<<8 | response[48]); // not required
//     lastRegisters = "OK";
//   } else {
//     lastRegisters = "ERR";
//     lastRawFrame = "No response or incomplete";
//   }

//   lastUpdateTime = nowStr();
// }

// // --- Perform read cycle ---
// void doModbusRead() {
//   byte frame[] = {0x01, 0x03, 0x21, 0x00, 0x00, 0x16, 0xCE, 0x38};
//   sendModbusFrame(frame, sizeof(frame));
//   readModbusResponse();
// }

// // --- Send JSON to master ---
// void sendToMaster() {
//   StaticJsonDocument<1024> doc;
//   doc["slave_id"] = THIS_SLAVE_ID;
//   doc["timestamp"] = nowStr();
//   JsonObject data = doc.createNestedObject("drive_data");

//   data["Actual_Head"]         = drive_monitoring_data.Actual_Head;
//   data["Actual_Flow"]         = drive_monitoring_data.Actual_Flow;
//   data["Total_Run_Hours"]     = drive_monitoring_data.Total_Run_Hours;
//   data["KWH"]                 = drive_monitoring_data.KWH;
//   data["Total_Flow"]          = drive_monitoring_data.Total_Flow;
//   data["PV_Current"]          = drive_monitoring_data.PV_Current;
//   data["Software_version"]    = drive_monitoring_data.Software_version;
//   data["Motor_Run_Freq"]      = drive_monitoring_data.Motor_Run_Freq;
//   data["Motor_RPM"]           = drive_monitoring_data.Motor_RPM;
//   data["motor_vll"]           = drive_monitoring_data.motor_vll;
//   data["motor_current_w_ph"]  = drive_monitoring_data.motor_current_w_ph;
//   data["motor_current_v_ph"]  = drive_monitoring_data.motor_current_v_ph;
//   data["motor_current_u_ph"]  = drive_monitoring_data.motor_current_u_ph;
//   data["fault_state"]         = drive_monitoring_data.fault_state;
//   data["drive_mode"]          = drive_monitoring_data.drive_mode;
//   data["device_temperature"]  = drive_monitoring_data.device_temperature;
//   data["motor_current"]       = drive_monitoring_data.motor_current;
//   data["DC_volts"]            = drive_monitoring_data.DC_volts;
//   data["Additional_status"]   = drive_monitoring_data.Additional_status;

//   String payload;
//   serializeJson(doc, payload);

//   HTTPClient http;
//   String url = String("http://") + MASTER_IP + ":" + MASTER_PORT + MASTER_ENDPOINT;
//   http.begin(url);
//   http.setTimeout(500);
//   http.addHeader("Content-Type", "application/json");
//   int code = http.POST(payload);
//   lastSendStatus = (code > 0) ? "HTTP " + String(code) : "HTTP_FAIL " + http.errorToString(code);
//   http.end();
// }

// // --- Handle Set Motor Config ---
// void handleSetMotor() {
//   ScopePause guard;  // pause background read/send during this handler [web:4][web:19]

//   if (!server.hasArg("motor") || !server.hasArg("hp")) {
//     server.send(400, "text/plain", "Missing motor or hp parameter");
//     return;  // guard ensures resume
//   }

//   String motorType = server.arg("motor");
//   String hp = server.arg("hp");

//   // Serial.println("\n=== Setting Motor Config ===");
//   // Serial.printf("Motor: %s, HP: %s\n", motorType.c_str(), hp.c_str());

//   MotorConfigFrames frames = getMotorConfigFrames(motorType, hp);

//   bool freqSuccess = false;
//   bool ctrlSuccess = false;
//   bool voltSuccess = false;

//   // Serial.println("\n[1/3] Sending Frequency Maximum Frame...");
//   sendModbusFrame(frames.freqFrame, 8);
//   uint16_t freqValue = readSingleRegisterResponse(freqSuccess);
//   if (freqSuccess) storedParams.freqMax = freqValue;
//   delay(1000);

//   Serial.println("\n[2/3] Sending Control Type Frame...");
//   sendModbusFrame(frames.ctrlTypeFrame, 8);
//   uint16_t ctrlValue = readSingleRegisterResponse(ctrlSuccess);
//   if (ctrlSuccess) storedParams.controlType = ctrlValue;
//   delay(1000);

//   // Serial.println("\n[3/3] Sending Rated Voltage Frame...");
//   sendModbusFrame(frames.ratedVoltFrame, 8);
//   uint16_t voltValue = readSingleRegisterResponse(voltSuccess);
//   if (voltSuccess) {
//     storedParams.ratedVoltage = voltValue;
//     storedParams.isValid = true;
//   }

//   String responseMsg = "";
//   int successCount = 0;
//   if (freqSuccess) successCount++;
//   if (ctrlSuccess) successCount++;
//   if (voltSuccess) successCount++;

//   if (successCount == 3) {
//     // Serial.println("\n=== ✓ All Frames Sent & Received Successfully ===");
//     Serial.printf("FreqMax: %u, ControlType: %u, RatedVoltage: %u\n",
//                   storedParams.freqMax, storedParams.controlType, storedParams.ratedVoltage);
//     responseMsg = "SUCCESS: All 3 parameters written successfully";
//     server.send(200, "text/plain", responseMsg);
//   } else {
//     // Serial.println("\n=== ✗ Some Frames Failed ===");
//     responseMsg = "PARTIAL FAILURE: ";
//     if (!freqSuccess) responseMsg += "Frequency frame failed. ";
//     if (!ctrlSuccess) responseMsg += "Control Type frame failed. ";
//     if (!voltSuccess) responseMsg += "Rated Voltage frame failed.";
//     server.send(500, "text/plain", responseMsg);
//   }
// }

// // --- Handle Get Parameters ---
// void handleGetParams() {
//   ScopePause guard;  // pause briefly to avoid interleaving with background [web:4][web:19]

//   // Serial.println("Retrieving stored parameters...");

//   StaticJsonDocument<300> doc;

//   if (storedParams.isValid) {
//     doc["success"] = true;
//     doc["freqMax"] = storedParams.freqMax / 10;
//     doc["controlType"] = storedParams.controlType;
//     doc["ratedVoltage"] = storedParams.ratedVoltage;
//     doc["message"] = "Data retrieved successfully";
//   } else {
//     doc["success"] = false;
//     doc["freqMax"] = 0;
//     doc["controlType"] = 0;
//     doc["ratedVoltage"] = 0;
//     doc["error"] = "No data received from drive yet";
//     doc["message"] = "Please send motor config first";
//   }

//   String response;
//   serializeJson(doc, response);
//   // Serial.println("Response: " + response);
//   server.send(200, "application/json", response);
// }

// // --- Handle Commands ---
// void handleCommand(const char* cmdName, byte* frame, int frameLen) {
//   // Serial.println(String(cmdName) + " command received");
//   sendModbusFrame(frame, frameLen);
//   readModbusResponse();
//   sendToMaster();
//   server.send(200, "text/plain", String(cmdName) + " OK");
// }

// void handleRoot() { server.send(200, "text/html", "<h3>Slave " + String(THIS_SLAVE_ID) + "</h3>"); }
// void handleStart() { byte frame[] = {0x01,0x06,0x03,0xEA,0x00,0x10,0xA9,0xB6}; handleCommand("START", frame, sizeof(frame)); }
// void handleStop()  { byte frame[] = {0x01,0x06,0x03,0xEA,0x00,0x00,0xA8,0x7A}; handleCommand("STOP", frame, sizeof(frame)); }
// void handleReset() { byte frame[] = {0x01,0x06,0x03,0xEA,0x00,0x10,0xA9,0xB6}; handleCommand("RESET", frame, sizeof(frame)); }

// // --- Setup ---
// void setup() {
//   Serial.begin(115200);
//   Serial2.begin(BAUD, SERIAL_8N1, RXD2, TXD2);

//   WiFi.mode(WIFI_STA);
//   WiFi.begin(AP_SSID, AP_PASS);
//   Serial.print("Connecting");
//   unsigned long start = millis();
//   while (WiFi.status() != WL_CONNECTED && millis()-start<10000) {
//     delay(200);
//     Serial.print(".");
//   }
//   // Serial.println(WiFi.status()==WL_CONNECTED ? "\nOK" : "\nFailed");

//   server.on("/", HTTP_GET, handleRoot);
//   server.on("/start", HTTP_GET, handleStart);
//   server.on("/stop",  HTTP_GET, handleStop);
//   server.on("/reset", HTTP_GET, handleReset);
//   server.on("/setmotor", HTTP_GET, handleSetMotor);
//   server.on("/getparams", HTTP_GET, handleGetParams);

//   server.begin();
//   // Serial.println("Server started");
// }

// // --- Loop ---
// unsigned long lastCycle = 0;
// const unsigned long CYCLE_MS = 1000;
// unsigned long lastRead = 0;
// unsigned long lastSend = 0;

// void loop() {
//   server.handleClient();  // keep HTTP responsive [web:11][web:19]

//   // Skip background operations while paused by a handler
//   if (!pauseBgOps && (millis() - lastRead >= 400)) {
//     lastRead = millis();
//     doModbusRead();
//     // Serial.println("Modbus read done");
//   }

//   if (!pauseBgOps && (millis() - lastSend >= 700)) {
//     lastSend = millis();
//     sendToMaster();
//     // Serial.println("HTTP send done");
//   }
// }



// #include <WiFi.h>
// #include <WebServer.h>
// #include <HTTPClient.h>
// #include <ArduinoJson.h>
// #include <stdint.h>

// // --- RS485 / Drive config ---
// #define RXD2 16
// #define TXD2 17
// #define BAUD 9600

// // --- WiFi & Master config ---
// const char* AP_SSID = "MasterAP";
// const char* AP_PASS = "masterap123";
// const char* MASTER_IP = "192.168.4.1";
// const int MASTER_PORT = 80;
// const char* MASTER_ENDPOINT = "/submit";
// const char* THIS_SLAVE_ID = "slave-1";

// WebServer server(80);

// // --- Drive monitoring struct ---
// struct DriveMonitoringParams {
//   uint16_t Actual_Head, Actual_Flow, Total_Run_Hours, KWH, Total_Flow;
//   uint16_t PV_Current, Software_version, Motor_Run_Freq, Motor_RPM, motor_vll;
//   uint16_t motor_current_w_ph, motor_current_v_ph, motor_current_u_ph;
//   uint16_t fault_state, drive_mode, device_temperature, motor_current, DC_volts;
//   int Additional_status;
// };

// DriveMonitoringParams drive_monitoring_data;

// // --- Motor parameters storage (read from drive) ---
// struct StoredMotorParams {
//   uint16_t freqMax;
//   uint16_t controlType;
//   uint16_t ratedVoltage;
//   bool isValid;
// } storedParams = {0, 0, 0, false};

// String lastRawFrame = "";
// String lastRegisters = "";
// String lastSendStatus = "Never sent";
// String lastUpdateTime = "";

// // --- Motor Configuration Frames Structure ---
// struct MotorConfigFrames {
//   byte freqFrame[8];
//   byte ctrlTypeFrame[8];
//   byte ratedVoltFrame[8];
// };

// // ========== MODBUS CRC16 FUNCTION ==========
// uint16_t modbus_crc16(const uint8_t *buf, size_t len) {
//     uint16_t crc = 0xFFFF;
//     for (size_t i = 0; i < len; ++i) {
//         crc ^= buf[i];
//         for (int j = 0; j < 8; j++) {
//             if (crc & 1)
//                 crc = (crc >> 1) ^ 0xA001;
//             else
//                 crc >>= 1;
//         }
//     }
//     return crc;
// }

// // Helper to build a Modbus Write Single Register frame with CRC
// void buildFC06Frame(uint8_t slaveAddr, uint16_t regAddr, uint16_t value, uint8_t* frame) {
//   frame[0] = slaveAddr;
//   frame[1] = 0x06; // Function code
//   frame[2] = (regAddr >> 8) & 0xFF;
//   frame[3] = regAddr & 0xFF;
//   frame[4] = (value >> 8) & 0xFF;
//   frame[5] = value & 0xFF;
  
//   uint16_t crc = modbus_crc16(frame, 6);
//   frame[6] = crc & 0xFF;        // CRC Low
//   frame[7] = (crc >> 8) & 0xFF; // CRC High
// }

// // --- Predefined Modbus frames for each Motor Type + HP combination ---
// MotorConfigFrames getMotorConfigFrames(String motorType, String hp) {
//   MotorConfigFrames frames;
  
//   // We'll use register addresses:
//   // 0x2202 (8706) for Frequency
//   // 0x2205 (8709) for Control Type
//   // 0x2206 (8710) for Rated Voltage
//   // Adjust these based on your actual drive registers
  
//   uint16_t freqValue = 0;
//   uint16_t ctrlValue = 0;
//   uint16_t voltValue = 0;
  
//   // MOTOR 1 = PMSM
//   if (motorType == "MOTOR 1") {
//     if (hp == "1") {
//       freqValue = 1100; // 110Hz * 10
//       ctrlValue = 1;
//       voltValue = 90;
//     }
//     else if (hp == "2") {
//       freqValue = 1100;
//       ctrlValue = 1;
//       voltValue = 90;
//     }
//     else if (hp == "3") {
//       freqValue = 1100;
//       ctrlValue = 1;
//       voltValue = 230;
//     }
//     else if (hp == "5") {
//       freqValue = 1100;
//       ctrlValue = 1;
//       voltValue = 380;
//     }
//     else if (hp == "7.5") {
//       freqValue = 1100;
//       ctrlValue = 1;
//       voltValue = 380;
//     }
//     else if (hp == "10") {
//       freqValue = 1100;
//       ctrlValue = 1;
//       voltValue = 380;
//     }
//   }
//   // MOTOR 2 = ACIM
//   else if (motorType == "MOTOR 2") {
//     if (hp == "1") {
//       freqValue = 500; // 50Hz * 10
//       ctrlValue = 0;
//       voltValue = 120;
//     }
//     else if (hp == "2") {
//       freqValue = 500;
//       ctrlValue = 0;
//       voltValue = 120;
//     }
//     else if (hp == "3") {
//       freqValue = 500;
//       ctrlValue = 0;
//       voltValue = 230;
//     }
//     else if (hp == "5") {
//       freqValue = 500;
//       ctrlValue = 0;
//       voltValue = 380;
//     }
//     else if (hp == "7.5") {
//       freqValue = 500;
//       ctrlValue = 0;
//       voltValue = 380;
//     }
//     else if (hp == "10") {
//       freqValue = 500;
//       ctrlValue = 0;
//       voltValue = 380;
//     }
//   }
//   // MOTOR 3 = CHOKE
//   else if (motorType == "MOTOR 3") {
//     if (hp == "1") {
//       freqValue = 500;
//       ctrlValue = 0;
//       voltValue = 120;
//     }
//     else if (hp == "2") {
//       freqValue = 500;
//       ctrlValue = 0;
//       voltValue = 120;
//     }
//     else if (hp == "3") {
//       freqValue = 500;
//       ctrlValue = 0;
//       voltValue = 190;
//     }
//     else if (hp == "5") {
//       freqValue = 500;
//       ctrlValue = 0;
//       voltValue = 190;
//     }
//     else if (hp == "7.5") {
//       freqValue = 500;
//       ctrlValue = 0;
//       voltValue = 190;
//     }
//     else if (hp == "10") {
//       freqValue = 500;
//       ctrlValue = 0;
//       voltValue = 190;
//     }
//   }
  
//   // Build frames with automatic CRC calculation
//   buildFC06Frame(0x01, 0x2202, freqValue, frames.freqFrame);
//   buildFC06Frame(0x01, 0x2205, ctrlValue, frames.ctrlTypeFrame);
//   buildFC06Frame(0x01, 0x2206, voltValue, frames.ratedVoltFrame);
  
//   return frames;
// }

// // --- Helper functions ---
// String nowStr() {
//   time_t t = time(nullptr);
//   if (t == 0) return "-";
//   struct tm *tm = localtime(&t);
//   char buf[40]; 
//   strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
//   return String(buf);
// }

// // --- Send Modbus frame to drive ---
// void sendModbusFrame(byte *frame, int length) {
//   while (Serial2.available()) Serial2.read(); // clear RX buffer
//   Serial.println("Sending Modbus frame:");
//   for (int i = 0; i < length; i++) {
//     Serial2.write(frame[i]);
//     Serial.printf("%02X ", frame[i]);
//   }
//   Serial.println();
//   Serial2.flush();
// }

// // --- Read single frame response and extract value ---
// uint16_t readSingleRegisterResponse(bool &success) {
//   unsigned long start = millis();
//   byte response[8];
//   int index = 0;
//   success = false;
  
//   Serial.print("Response: ");
//   while (millis() - start < 500) {
//     while (Serial2.available()) {
//       byte b = Serial2.read();
//       if (index < sizeof(response)) {
//         response[index++] = b;
//         Serial.printf("%02X ", b);
//       }
//     }
//   }
//   Serial.println();
  
//   if (index < 6) {
//     Serial.println("ERROR: No response or incomplete data");
//     return 0xFFFF;
//   }
  
//   if (response[1] != 0x06) {
//     Serial.printf("ERROR: Invalid function code: 0x%02X\n", response[1]);
//     return 0xFFFF;
//   }
  
//   uint16_t value = (response[4] << 8) | response[5];
//   Serial.printf("✓ Extracted value: %u (0x%04X)\n", value, value);
//   success = true;
//   return value;
// }

// // --- Read response from drive (existing monitoring function) ---
// void readModbusResponse() {
//   unsigned long start = millis();
//   byte response[128];
//   int index = 0;
//   lastRawFrame = "";

//   while (millis() - start < 1000) {
//     while (Serial2.available()) {
//       byte b = Serial2.read();
//       if (index < sizeof(response)) response[index++] = b;
//       char buf[4]; 
//       sprintf(buf, "%02X ", b);
//       lastRawFrame += String(buf);
//     }
//   }

//   if (index >= 49) {
//     drive_monitoring_data.Additional_status  = (response[3] << 8 | response[4]);
//     drive_monitoring_data.DC_volts           = (response[5] << 8 | response[6]);
//     drive_monitoring_data.motor_current      = (response[7] << 8 | response[8]);
//     drive_monitoring_data.device_temperature = (response[9] << 8 | response[10]);
//     drive_monitoring_data.drive_mode         = (response[11] << 8 | response[12]);
//     drive_monitoring_data.fault_state        = (response[13] << 8 | response[14]);
//     drive_monitoring_data.motor_current_u_ph = (response[15] << 8 | response[16]);
//     drive_monitoring_data.motor_current_v_ph = (response[17] << 8 | response[18]);
//     drive_monitoring_data.motor_current_w_ph = (response[19] << 8 | response[20]);
//     drive_monitoring_data.motor_vll          = (response[21] << 8 | response[22]);
//     drive_monitoring_data.Motor_RPM          = (response[23] << 8 | response[24]);
//     drive_monitoring_data.Motor_Run_Freq     = (response[25] << 8 | response[26]);
//     drive_monitoring_data.Software_version   = (response[27] << 8 | response[28]);
//     drive_monitoring_data.PV_Current         = (response[29] << 8 | response[30]);
//     drive_monitoring_data.Total_Flow         = (response[31]<<24 | response[32]<<16 | response[33]<<8 | response[34]);
//     drive_monitoring_data.KWH                = (response[35]<<24 | response[36]<<16 | response[37]<<8 | response[38]);
//     drive_monitoring_data.Total_Run_Hours    = (response[39]<<24 | response[40]<<16 | response[41]<<8 | response[42]);
//     drive_monitoring_data.Actual_Flow        = (response[43]<<24 | response[44]<<16 | response[45]<<8 | response[46]);
//     drive_monitoring_data.Actual_Head        = (response[47]<<8 | response[48]);
//     lastRegisters = "OK";
//   } else {
//     lastRegisters = "ERR";
//     lastRawFrame = "No response or incomplete";
//   }

//   lastUpdateTime = nowStr();
// }

// // --- Perform read cycle ---
// void doModbusRead() {
//   byte frame[] = {0x01, 0x03, 0x21, 0x00, 0x00, 0x16, 0xCE, 0x38};
//   sendModbusFrame(frame, sizeof(frame));
//   readModbusResponse();
// }

// // --- Send JSON to master ---
// void sendToMaster() {
//   StaticJsonDocument<1024> doc;
//   doc["slave_id"] = THIS_SLAVE_ID;
//   doc["timestamp"] = nowStr();
//   JsonObject data = doc.createNestedObject("drive_data");
  
//   data["Actual_Head"]        = drive_monitoring_data.Actual_Head;
//   data["Actual_Flow"]        = drive_monitoring_data.Actual_Flow;
//   data["Total_Run_Hours"]    = drive_monitoring_data.Total_Run_Hours;
//   data["KWH"]                = drive_monitoring_data.KWH;
//   data["Total_Flow"]         = drive_monitoring_data.Total_Flow;
//   data["PV_Current"]         = drive_monitoring_data.PV_Current;
//   data["Software_version"]   = drive_monitoring_data.Software_version;
//   data["Motor_Run_Freq"]     = drive_monitoring_data.Motor_Run_Freq;
//   data["Motor_RPM"]          = drive_monitoring_data.Motor_RPM;
//   data["motor_vll"]          = drive_monitoring_data.motor_vll;
//   data["motor_current_w_ph"] = drive_monitoring_data.motor_current_w_ph;
//   data["motor_current_v_ph"] = drive_monitoring_data.motor_current_v_ph;
//   data["motor_current_u_ph"] = drive_monitoring_data.motor_current_u_ph;
//   data["fault_state"]        = drive_monitoring_data.fault_state;
//   data["drive_mode"]         = drive_monitoring_data.drive_mode;
//   data["device_temperature"] = drive_monitoring_data.device_temperature;
//   data["motor_current"]      = drive_monitoring_data.motor_current;
//   data["DC_volts"]           = drive_monitoring_data.DC_volts;
//   data["Additional_status"]  = drive_monitoring_data.Additional_status;

//   String payload; 
//   serializeJson(doc, payload);

//   HTTPClient http;
//   String url = String("http://") + MASTER_IP + ":" + MASTER_PORT + MASTER_ENDPOINT;
//   http.begin(url);
//   http.addHeader("Content-Type", "application/json");
//   int code = http.POST(payload);
//   lastSendStatus = (code > 0) ? "HTTP " + String(code) : "HTTP_FAIL " + http.errorToString(code);
//   http.end();
// }

// // --- Handle Set Motor Config ---
// void handleSetMotor() {
//   if (!server.hasArg("motor") || !server.hasArg("hp")) {
//     server.send(400, "text/plain", "Missing motor or hp parameter");
//     return;
//   }
  
//   String motorType = server.arg("motor");
//   String hp = server.arg("hp");
  
//   Serial.println("\n=== Setting Motor Config ===");
//   Serial.printf("Motor: %s, HP: %s\n", motorType.c_str(), hp.c_str());
  
//   MotorConfigFrames frames = getMotorConfigFrames(motorType, hp);
  
//   bool freqSuccess = false;
//   bool ctrlSuccess = false;
//   bool voltSuccess = false;
  
//   Serial.println("\n[1/3] Sending Frequency Maximum Frame...");
//   sendModbusFrame(frames.freqFrame, 8);
//   uint16_t freqValue = readSingleRegisterResponse(freqSuccess);
//   if (freqSuccess) storedParams.freqMax = freqValue;
//   delay(1000);
  
//   Serial.println("\n[2/3] Sending Control Type Frame...");
//   sendModbusFrame(frames.ctrlTypeFrame, 8);
//   uint16_t ctrlValue = readSingleRegisterResponse(ctrlSuccess);
//   if (ctrlSuccess) storedParams.controlType = ctrlValue;
//   delay(1000);
  
//   Serial.println("\n[3/3] Sending Rated Voltage Frame...");
//   sendModbusFrame(frames.ratedVoltFrame, 8);
//   uint16_t voltValue = readSingleRegisterResponse(voltSuccess);
//   if (voltSuccess) {
//     storedParams.ratedVoltage = voltValue;
//     storedParams.isValid = true;
//   }
  
//   String responseMsg = "";
//   int successCount = 0;
//   if (freqSuccess) successCount++;
//   if (ctrlSuccess) successCount++;
//   if (voltSuccess) successCount++;
  
//   if (successCount == 3) {
//     Serial.println("\n=== ✓ All Frames Sent & Received Successfully ===");
//     Serial.printf("FreqMax: %u, ControlType: %u, RatedVoltage: %u\n", 
//                   storedParams.freqMax, storedParams.controlType, storedParams.ratedVoltage);
//     responseMsg = "SUCCESS: All 3 parameters written successfully";
//     server.send(200, "text/plain", responseMsg);
//   } else {
//     Serial.println("\n=== ✗ Some Frames Failed ===");
//     responseMsg = "PARTIAL FAILURE: ";
//     if (!freqSuccess) responseMsg += "Frequency frame failed. ";
//     if (!ctrlSuccess) responseMsg += "Control Type frame failed. ";
//     if (!voltSuccess) responseMsg += "Rated Voltage frame failed.";
//     server.send(500, "text/plain", responseMsg);
//   }
// }

// // --- Handle Get Parameters ---
// void handleGetParams() {
//   Serial.println("Retrieving stored parameters...");
  
//   StaticJsonDocument<300> doc;
  
//   if (storedParams.isValid) {
//     doc["success"] = true;
//     doc["freqMax"] = storedParams.freqMax / 10;
//     doc["controlType"] = storedParams.controlType;
//     doc["ratedVoltage"] = storedParams.ratedVoltage;
//     doc["message"] = "Data retrieved successfully";
//   } else {
//     doc["success"] = false;
//     doc["freqMax"] = 0;
//     doc["controlType"] = 0;
//     doc["ratedVoltage"] = 0;
//     doc["error"] = "No data received from drive yet";
//     doc["message"] = "Please send motor config first";
//   }
  
//   String response;
//   serializeJson(doc, response);
//   Serial.println("Response: " + response);
//   server.send(200, "application/json", response);
// }

// // --- Handle Commands ---
// void handleCommand(const char* cmdName, byte* frame, int frameLen) {
//   Serial.println(String(cmdName) + " command received");
//   sendModbusFrame(frame, frameLen);
//   readModbusResponse();
//   sendToMaster();
//   server.send(200, "text/plain", String(cmdName) + " OK");
// }

// void handleRoot() { server.send(200, "text/html", "<h3>Slave " + String(THIS_SLAVE_ID) + "</h3>"); }
// void handleStart() { byte frame[] = {0x01,0x06,0x03,0xEA,0x00,0x10,0xA9,0xB6}; handleCommand("START", frame, sizeof(frame)); }
// void handleStop()  { byte frame[] = {0x01,0x06,0x03,0xEA,0x00,0x00,0xA8,0x7A}; handleCommand("STOP", frame, sizeof(frame)); }
// void handleReset() { byte frame[] = {0x01,0x06,0x03,0xEA,0x00,0x10,0xA9,0xB6}; handleCommand("RESET", frame, sizeof(frame)); }

// // --- Setup ---
// void setup() {
//   Serial.begin(115200);
//   Serial2.begin(BAUD, SERIAL_8N1, RXD2, TXD2);

//   WiFi.mode(WIFI_STA);
//   WiFi.begin(AP_SSID, AP_PASS);
//   Serial.print("Connecting");
//   unsigned long start = millis();
//   while (WiFi.status() != WL_CONNECTED && millis()-start<10000) { 
//     delay(200); 
//     Serial.print("."); 
//   }
//   Serial.println(WiFi.status()==WL_CONNECTED ? "\nOK" : "\nFailed");

//   server.on("/", HTTP_GET, handleRoot);
//   server.on("/start", HTTP_GET, handleStart);
//   server.on("/stop",  HTTP_GET, handleStop);
//   server.on("/reset", HTTP_GET, handleReset);
//   server.on("/setmotor", HTTP_GET, handleSetMotor);
//   server.on("/getparams", HTTP_GET, handleGetParams);
  
//   server.begin();
//   Serial.println("Server started");
// }

// // --- Loop ---
// unsigned long lastCycle = 0;
// const unsigned long CYCLE_MS = 1000;

// void loop() {
//   server.handleClient();
//   if (millis() - lastCycle >= CYCLE_MS) {
//     lastCycle = millis();
//     doModbusRead();
//     sendToMaster();
//     Serial.printf("Fetching data at an interval of: %lu ms\n", CYCLE_MS);
//   }
// }




#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <stdint.h>

// --- RS485 / Drive config ---
#define RXD2 16
#define TXD2 17
#define BAUD 9600

// --- WiFi & Master config ---
const char* AP_SSID = "MasterAP";
const char* AP_PASS = "masterap123";
const char* MASTER_IP = "192.168.4.1";
// const char* AP_SSID = "master_hotspot";
// const char* AP_PASS = "hexmoto_master123";
// const char* MASTER_IP = "192.168.137.1";
const int MASTER_PORT = 80;
const char* MASTER_ENDPOINT = "/submit";
const char* THIS_SLAVE_ID = "slave-10";

WebServer server(80);

// --- Cooperative pause gate for background ops ---
volatile bool pauseBgOps = false;  // when true, background read/send are skipped [web:4][web:19]
struct ScopePause {
  ScopePause()  { pauseBgOps = true; }   // pause on enter [web:4][web:19]
  ~ScopePause() { pauseBgOps = false; }  // resume on exit [web:4][web:19]
};

// --- Drive monitoring struct ---
struct DriveMonitoringParams {
  uint16_t Actual_Head, Actual_Flow, Total_Run_Hours, KWH, Total_Flow;
  uint16_t PV_Current, Software_version, Motor_Run_Freq, Motor_RPM, motor_vll;
  uint16_t motor_current_w_ph, motor_current_v_ph, motor_current_u_ph;
  uint16_t fault_state, drive_mode, device_temperature, motor_current, DC_volts;
  int Additional_status;
};

DriveMonitoringParams drive_monitoring_data;

// --- Motor parameters storage (read from drive) ---
struct StoredMotorParams {
  uint16_t freqMax;
  uint16_t controlType;
  uint16_t ratedVoltage;
  bool isValid;
} storedParams = {0, 0, 0, false};

String lastRawFrame = "";
String lastRegisters = "";
String lastSendStatus = "Never sent";
String lastUpdateTime = "";

// --- Motor Configuration Frames Structure ---
struct MotorConfigFrames {
  byte freqFrame[8];
  byte ctrlTypeFrame[8];
  byte ratedVoltFrame[8];
};

// ========== MODBUS CRC16 FUNCTION ==========
uint16_t modbus_crc16(const uint8_t *buf, size_t len) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; ++i) {
        crc ^= buf[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xA001;
            else
                crc >>= 1;
        }
    }
    return crc;
}

// Helper to build a Modbus Write Single Register frame with CRC
void buildFC06Frame(uint8_t slaveAddr, uint16_t regAddr, uint16_t value, uint8_t* frame) {
  frame[0] = slaveAddr;
  frame[1] = 0x06; // Function code
  frame[2] = (regAddr >> 8) & 0xFF;
  frame[3] = regAddr & 0xFF;
  frame[4] = (value >> 8) & 0xFF;
  frame[5] = value & 0xFF;

  uint16_t crc = modbus_crc16(frame, 6);
  frame[6] = crc & 0xFF;        // CRC Low
  frame[7] = (crc >> 8) & 0xFF; // CRC High
}

// --- Predefined Modbus frames for each Motor Type + HP combination ---
MotorConfigFrames getMotorConfigFrames(String motorType, String hp) {
  MotorConfigFrames frames;

  // We'll use register addresses:
  // 0x2202 (8706) for Frequency
  // 0x2205 (8709) for Control Type
  // 0x2206 (8710) for Rated Voltage

  uint16_t freqValue = 0;
  uint16_t ctrlValue = 0;
  uint16_t voltValue = 0;

  // MOTOR 1 = PMSM
  if (motorType == "MOTOR 1") {
    if (hp == "1") { freqValue = 1000; ctrlValue = 1; voltValue = 90; }
    else if (hp == "2") { freqValue = 1000; ctrlValue = 1; voltValue = 90; }
    else if (hp == "3") { freqValue = 1000; ctrlValue = 1; voltValue = 230; }
    else if (hp == "5") { freqValue = 1650; ctrlValue = 1; voltValue = 380; }
    else if (hp == "7.5") { freqValue = 1650; ctrlValue = 1; voltValue = 380; }
    else if (hp == "10") { freqValue = 1650; ctrlValue = 1; voltValue = 380; }
  }
  // MOTOR 2 = ACIM
  else if (motorType == "MOTOR 2") {
    if (hp == "1") { freqValue = 500; ctrlValue = 0; voltValue = 120; }
    else if (hp == "2") { freqValue = 500; ctrlValue = 0; voltValue = 120; }
    else if (hp == "3") { freqValue = 500; ctrlValue = 0; voltValue = 230; }
    else if (hp == "5") { freqValue = 500; ctrlValue = 0; voltValue = 380; }
    else if (hp == "7.5") { freqValue = 500; ctrlValue = 0; voltValue = 380; }
    else if (hp == "10") { freqValue = 500; ctrlValue = 0; voltValue = 380; }
  }
  // MOTOR 3 = CHOKE
  else if (motorType == "MOTOR 3") {
    if (hp == "1") { freqValue = 500; ctrlValue = 0; voltValue = 120; }
    else if (hp == "2") { freqValue = 500; ctrlValue = 0; voltValue = 120; }
    else if (hp == "3") { freqValue = 500; ctrlValue = 0; voltValue = 190; }
    else if (hp == "5") { freqValue = 500; ctrlValue = 0; voltValue = 190; }
    else if (hp == "7.5") { freqValue = 500; ctrlValue = 0; voltValue = 190; }
    else if (hp == "10") { freqValue = 500; ctrlValue = 0; voltValue = 190; }
  }

  // Build frames with automatic CRC calculation
  buildFC06Frame(0x01, 0x2202, freqValue, frames.freqFrame);
  buildFC06Frame(0x01, 0x2205, ctrlValue, frames.ctrlTypeFrame);
  buildFC06Frame(0x01, 0x2206, voltValue, frames.ratedVoltFrame);

  return frames;
}

// --- Helper functions ---
String nowStr() {
  time_t t = time(nullptr);
  if (t == 0) return "-";
  struct tm *tm = localtime(&t);
  char buf[40];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
  return String(buf);
}

// --- Send Modbus frame to drive ---
void sendModbusFrame(byte *frame, int length) {
  while (Serial2.available()) Serial2.read(); // clear RX buffer
  // Serial.println("Sending Modbus frame:");
  for (int i = 0; i < length; i++) {
    Serial2.write(frame[i]);
    // Serial.printf("%02X ", frame[i]);
  }
  // Serial.println();
  Serial2.flush();
}

// --- Read single frame response and extract value ---
uint16_t readSingleRegisterResponse(bool &success) {
  unsigned long start = millis();
  byte response[8];
  int index = 0;
  success = false;

  Serial.print("Response: ");
  while (millis() - start < 500) {
    while (Serial2.available()) {
      byte b = Serial2.read();
      if (index < (int)sizeof(response)) {
        response[index++] = b;
        // Serial.printf("%02X ", b);
      }
    }
  }
  // Serial.println();

  if (index < 6) {
    // Serial.println("ERROR: No response or incomplete data");
    return 0xFFFF;
  }

  if (response[1] != 0x06) {
    // Serial.printf("ERROR: Invalid function code: 0x%02X\n", response[1]);
    return 0xFFFF;
  }

  uint16_t value = (response[4] << 8) | response[5];
  Serial.printf("✓ Extracted value: %u (0x%04X)\n", value, value);
  success = true;
  return value;
}

// --- Read response from drive (existing monitoring function) ---
void readModbusResponse() {
  unsigned long start = millis();
  byte response[128];
  int index = 0;
  lastRawFrame = "";

  while (millis() - start < 150) {
    while (Serial2.available()) {
      byte b = Serial2.read();
      if (index < (int)sizeof(response)) response[index++] = b;
      char buf[4];
      sprintf(buf, "%02X ", b);
      lastRawFrame += String(buf);
    }
  }

  if (index >= 49) {
    // drive_monitoring_data.Additional_status  = (response[3] << 8 | response[4]); // not required
    drive_monitoring_data.DC_volts           = (response[5] << 8 | response[6]);
    drive_monitoring_data.motor_current      = (response[7] << 8 | response[8]);
    drive_monitoring_data.device_temperature = (response[9] << 8 | response[10]);
    // drive_monitoring_data.drive_mode         = (response[11] << 8 | response[12]); // not required
    drive_monitoring_data.fault_state        = (response[13] << 8 | response[14]);
    drive_monitoring_data.motor_current_u_ph = (response[15] << 8 | response[16]);
    drive_monitoring_data.motor_current_v_ph = (response[17] << 8 | response[18]);
    drive_monitoring_data.motor_current_w_ph = (response[19] << 8 | response[20]);
    // drive_monitoring_data.motor_vll          = (response[21] << 8 | response[22]); // not required
    // drive_monitoring_data.Motor_RPM          = (response[23] << 8 | response[24]); // not required
    drive_monitoring_data.Motor_Run_Freq     = (response[25] << 8 | response[26]);
    drive_monitoring_data.Software_version   = (response[27] << 8 | response[28]);
    drive_monitoring_data.PV_Current         = (response[29] << 8 | response[30]);
    // drive_monitoring_data.Total_Flow         = (response[31]<<24 | response[32]<<16 | response[33]<<8 | response[34]); // not required
    drive_monitoring_data.KWH                = (response[35]<<24 | response[36]<<16 | response[37]<<8 | response[38]);
    // drive_monitoring_data.Total_Run_Hours    = (response[39]<<24 | response[40]<<16 | response[41]<<8 | response[42]); // not required
    // drive_monitoring_data.Actual_Flow        = (response[43]<<24 | response[44]<<16 | response[45]<<8 | response[46]); // not required
    // drive_monitoring_data.Actual_Head        = (response[47]<<8 | response[48]); // not required
    lastRegisters = "OK";
  } else {
    lastRegisters = "ERR";
    lastRawFrame = "No response or incomplete";
  }

  lastUpdateTime = nowStr();
}

// --- Perform read cycle ---
void doModbusRead() {
  byte frame[] = {0x01, 0x03, 0x21, 0x00, 0x00, 0x16, 0xCE, 0x38};
  sendModbusFrame(frame, sizeof(frame));
  readModbusResponse();
}

// --- Send JSON to master ---
void sendToMaster() {
  StaticJsonDocument<1024> doc;
  doc["slave_id"] = THIS_SLAVE_ID;
  doc["timestamp"] = nowStr();
  JsonObject data = doc.createNestedObject("drive_data");

  data["Actual_Head"]         = drive_monitoring_data.Actual_Head;
  data["Actual_Flow"]         = drive_monitoring_data.Actual_Flow;
  data["Total_Run_Hours"]     = drive_monitoring_data.Total_Run_Hours;
  data["KWH"]                 = drive_monitoring_data.KWH;
  data["Total_Flow"]          = drive_monitoring_data.Total_Flow;
  data["PV_Current"]          = drive_monitoring_data.PV_Current;
  data["Software_version"]    = drive_monitoring_data.Software_version;
  data["Motor_Run_Freq"]      = drive_monitoring_data.Motor_Run_Freq;
  data["Motor_RPM"]           = drive_monitoring_data.Motor_RPM;
  data["motor_vll"]           = drive_monitoring_data.motor_vll;
  data["motor_current_w_ph"]  = drive_monitoring_data.motor_current_w_ph;
  data["motor_current_v_ph"]  = drive_monitoring_data.motor_current_v_ph;
  data["motor_current_u_ph"]  = drive_monitoring_data.motor_current_u_ph;
  data["fault_state"]         = drive_monitoring_data.fault_state;
  data["drive_mode"]          = drive_monitoring_data.drive_mode;
  data["device_temperature"]  = drive_monitoring_data.device_temperature;
  data["motor_current"]       = drive_monitoring_data.motor_current;
  data["DC_volts"]            = drive_monitoring_data.DC_volts;
  data["Additional_status"]   = drive_monitoring_data.Additional_status;

  String payload;
  serializeJson(doc, payload);

  HTTPClient http;
  String url = String("http://") + MASTER_IP + ":" + MASTER_PORT + MASTER_ENDPOINT;
  http.begin(url);
  http.setTimeout(500);
  http.addHeader("Content-Type", "application/json");
  int code = http.POST(payload);
  lastSendStatus = (code > 0) ? "HTTP " + String(code) : "HTTP_FAIL " + http.errorToString(code);
  http.end();
}

// --- Handle Set Motor Config ---
void handleSetMotor() {
  ScopePause guard;  // pause background read/send during this handler [web:4][web:19]

  if (!server.hasArg("motor") || !server.hasArg("hp")) {
    server.send(400, "text/plain", "Missing motor or hp parameter");
    return;  // guard ensures resume
  }

  String motorType = server.arg("motor");
  String hp = server.arg("hp");

  // Serial.println("\n=== Setting Motor Config ===");
  // Serial.printf("Motor: %s, HP: %s\n", motorType.c_str(), hp.c_str());

  MotorConfigFrames frames = getMotorConfigFrames(motorType, hp);

  bool freqSuccess = false;
  bool ctrlSuccess = false;
  bool voltSuccess = false;

  // Serial.println("\n[1/3] Sending Frequency Maximum Frame...");
  sendModbusFrame(frames.freqFrame, 8);
  uint16_t freqValue = readSingleRegisterResponse(freqSuccess);
  if (freqSuccess) storedParams.freqMax = freqValue;
  delay(1000);

  Serial.println("\n[2/3] Sending Control Type Frame...");
  sendModbusFrame(frames.ctrlTypeFrame, 8);
  uint16_t ctrlValue = readSingleRegisterResponse(ctrlSuccess);
  if (ctrlSuccess) storedParams.controlType = ctrlValue;
  delay(1000);

  // Serial.println("\n[3/3] Sending Rated Voltage Frame...");
  sendModbusFrame(frames.ratedVoltFrame, 8);
  uint16_t voltValue = readSingleRegisterResponse(voltSuccess);
  if (voltSuccess) {
    storedParams.ratedVoltage = voltValue;
    storedParams.isValid = true;
  }

  String responseMsg = "";
  int successCount = 0;
  if (freqSuccess) successCount++;
  if (ctrlSuccess) successCount++;
  if (voltSuccess) successCount++;

  if (successCount == 3) {
    // Serial.println("\n=== ✓ All Frames Sent & Received Successfully ===");
    Serial.printf("FreqMax: %u, ControlType: %u, RatedVoltage: %u\n",
                  storedParams.freqMax, storedParams.controlType, storedParams.ratedVoltage);
    responseMsg = "SUCCESS: All 3 parameters written successfully";
    server.send(200, "text/plain", responseMsg);
  } else {
    // Serial.println("\n=== ✗ Some Frames Failed ===");
    responseMsg = "PARTIAL FAILURE: ";
    if (!freqSuccess) responseMsg += "Frequency frame failed. ";
    if (!ctrlSuccess) responseMsg += "Control Type frame failed. ";
    if (!voltSuccess) responseMsg += "Rated Voltage frame failed.";
    server.send(500, "text/plain", responseMsg);
  }
}

// --- Handle Get Parameters ---
void handleGetParams() {
  ScopePause guard;  // pause briefly to avoid interleaving with background [web:4][web:19]

  // Serial.println("Retrieving stored parameters...");

  StaticJsonDocument<300> doc;

  if (storedParams.isValid) {
    doc["success"] = true;
    doc["freqMax"] = storedParams.freqMax / 10;
    doc["controlType"] = storedParams.controlType;
    doc["ratedVoltage"] = storedParams.ratedVoltage;
    doc["message"] = "Data retrieved successfully";
  } else {
    doc["success"] = false;
    doc["freqMax"] = 0;
    doc["controlType"] = 0;
    doc["ratedVoltage"] = 0;
    doc["error"] = "No data received from drive yet";
    doc["message"] = "Please send motor config first";
  }

  String response;
  serializeJson(doc, response);
  // Serial.println("Response: " + response);
  server.send(200, "application/json", response);
}

// --- Handle Commands ---
void handleCommand(const char* cmdName, byte* frame, int frameLen) {
  // Serial.println(String(cmdName) + " command received");
  sendModbusFrame(frame, frameLen);
  readModbusResponse();
  sendToMaster();
  server.send(200, "text/plain", String(cmdName) + " OK");
}

void handleRoot() { server.send(200, "text/html", "<h3>Slave " + String(THIS_SLAVE_ID) + "</h3>"); }
void handleStart() { byte frame[] = {0x01,0x06,0x03,0xEA,0x00,0x10,0xA9,0xB6}; handleCommand("START", frame, sizeof(frame)); }
void handleStop()  { byte frame[] = {0x01,0x06,0x03,0xEA,0x00,0x00,0xA8,0x7A}; handleCommand("STOP", frame, sizeof(frame)); }
void handleReset() { byte frame[] = {0x01,0x06,0x03,0xEA,0x00,0x10,0xA9,0xB6}; handleCommand("RESET", frame, sizeof(frame)); }

// --- Setup ---
void setup() {
  Serial.begin(115200);
  Serial2.begin(BAUD, SERIAL_8N1, RXD2, TXD2);

  WiFi.mode(WIFI_STA);
  WiFi.begin(AP_SSID, AP_PASS);
  Serial.print("Connecting");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis()-start<10000) {
    delay(200);
    Serial.print(".");
  }
  // Serial.println(WiFi.status()==WL_CONNECTED ? "\nOK" : "\nFailed");

  server.on("/", HTTP_GET, handleRoot);
  server.on("/start", HTTP_GET, handleStart);
  server.on("/stop",  HTTP_GET, handleStop);
  server.on("/reset", HTTP_GET, handleReset);
  server.on("/setmotor", HTTP_GET, handleSetMotor);
  server.on("/getparams", HTTP_GET, handleGetParams);

  server.begin();
  // Serial.println("Server started");
}

// --- Loop ---
unsigned long lastCycle = 0;
const unsigned long CYCLE_MS = 1000;
unsigned long lastRead = 0;
unsigned long lastSend = 0;

void loop() {
  server.handleClient();  // keep HTTP responsive [web:11][web:19]

  // Skip background operations while paused by a handler
  if (!pauseBgOps && (millis() - lastRead >= 400)) {
    lastRead = millis();
    doModbusRead();
    // Serial.println("Modbus read done");
  }

  if (!pauseBgOps && (millis() - lastSend >= 700)) {
    lastSend = millis();
    sendToMaster();
    // Serial.println("HTTP send done");
  }
}


