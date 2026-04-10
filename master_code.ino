// // #include <dummy.h>
// // #include <WiFi.h>
// // #include <WebServer.h>
// // #include <HTTPClient.h>
// // #include <ArduinoJson.h>
// // #include <vector>
// // #include <ESPmDNS.h>

// // // --------- USER CONFIG ----------
// // // const char* STA_SSID = "HEXMOTO_OFFICE2G";
// // // const char* STA_PASS = "Hexmoto*Finance#1";

// // const char* STA_SSID = "Hexmoto_EXT";
// // const char* STA_PASS = "HEX@12345678";

// // const char* AP_SSID  = "MasterAP";                
// // const char* AP_PASS  = "masterap123";             

// // // const char* GOOGLE_SHEETS_URL = "";
// // const char* GOOGLE_SHEETS_URL = "https://script.google.com/macros/s/AKfycbwGfYebBCZoxZOrvvkVCgrW0WTG1WyFQLjJ8R_h39DHdGdpMt8ykG5gGxN3l92l0NwqBA/exec";

// // WebServer server(80);

// // // ---------- SLAVE IDS ----------
// // const int TOTAL_SLAVES = 10;
// // String SLAVE_IDS[] = {"01", "02", "03", "04", "05", "06", "07", "08", "09", "10"};

// // // ---------- Fault Names Mapping ----------
// // String getFaultName(int faultCode) {
// //   switch(faultCode) {
// //     case 0: return "NO Fault";
// //     case 1: return "DC UV Fault";
// //     case 2: return "DC OV Fault";
// //     case 3: return "OC in Run";
// //     case 4: return "Inverse OL";
// //     case 5: return "Over Temp";
// //     case 6: return "Output SC";
// //     case 7: return "Earth Fault";
// //     case 8: return "Unbalance";
// //     case 9: return "EXT 1 FLT";
// //     case 10: return "Phase Fail";
// //     case 11: return "COMM Fail";
// //     case 12: return "SURGE PV";
// //     case 13: return "Drive OFF";
// //     case 14: return "Motor Stall";
// //     case 15: return "Over Speed";
// //     case 16: return "EXT 2 FLT";
// //     case 17: return "Load DisCntd";
// //     case 18: return "DRY RUN!";
// //     case 19: return "WATER Level";
// //     case 20: return "CONTROL Err";
// //     case 21: return "DC LOW";
// //     case 22: return "DC HIGH";
// //     default: return "Unknown Fault";
// //   }
// // }

// // // ---------- Motor Type Name Mapping ----------
// // String getMotorTypeName(const String &motorType) {
// //   if (motorType == "MOTOR 1") return "PMSM";
// //   if (motorType == "MOTOR 2") return "ACIM";
// //   if (motorType == "MOTOR 3") return "CHOKE";
// //   return motorType; // Return as-is if unknown
// // }

// // // ---------- Slave Data Structure ----------
// // struct SlaveData {
// //   String id;
// //   String ip;
// //   String DriveSerialNumber;          // ← Serial number stored here!
// //   String lastUpdate;
// //   String rawJson;
// //   String gs_status;
// //   unsigned long runStartTime;
// //   unsigned long totalRunTime;
// //   bool wasRunning;
// //   String serialNumber;
// //   String motorType;
// //   String motorHP;
// //   uint16_t freqMax;
// //   uint16_t controlType;
// //   uint16_t ratedVoltage;
// //   bool paramsValid;
// // };

// // std::vector<SlaveData> slaves;

// // // ---------- Initialize All Slaves ----------
// // void initializeSlaves() {
// //   for (int i = 0; i < TOTAL_SLAVES; i++) {
// //     SlaveData s;
// //     s.id = SLAVE_IDS[i];
// //     s.ip = "";
// //     s.lastUpdate = "";
// //     s.rawJson = "";
// //     s.gs_status = "N/A";
// //     s.runStartTime = 0;
// //     s.totalRunTime = 0;
// //     s.wasRunning = false;
// //     s.serialNumber = "";
// //     s.DriveSerialNumber ="";
// //     s.motorType = "MOTOR 1";
// //     s.motorHP = "1";
// //     s.freqMax = 0;
// //     s.controlType = 0;
// //     s.ratedVoltage = 0;
// //     s.paramsValid = false;
// //     slaves.push_back(s);
// //   }
// //   // Serial.println("Initialized " + String(TOTAL_SLAVES) + " slave placeholders");
// // }


// // // ---------- Find or Create Slave ----------
// // SlaveData* findOrCreateSlave(const String &id, const String &ip = "") {
// //   for (auto &s : slaves) {
// //     if (s.id == id) {
// //       if (ip.length() > 0) s.ip = ip;
// //       return &s;
// //     }
// //   }
// //   // Serial.println("WARNING: Slave ID '" + id + "' not found in predefined list!");
// //   return nullptr;
// // }

// // // ---------- Debug: Print Slave Status ----------
// // // void printSlaveStatus() {
// // //   Serial.println("\n=== SLAVE STATUS ===");
// // //   for (auto &s : slaves) {
// // //     Serial.print("Slave ID: " + s.id);
// // //     Serial.print(" | IP: " + (s.ip.length() > 0 ? s.ip : "None"));
// // //     Serial.print(" | Last Update: " + (s.lastUpdate.length() > 0 ? s.lastUpdate : "Never"));
// // //     Serial.print(" | Has Data: " + String(s.rawJson.length() > 0 ? "YES" : "NO"));
// // //     Serial.println(" | JSON Length: " + String(s.rawJson.length()));
// // //   }
// // //   Serial.println("====================\n");
// // // }

// // // ---------- Time Utility ----------
// // String nowISO() {
// //   time_t t = time(nullptr);
// //   struct tm *tm = localtime(&t);
// //   char buf[64];
// //   if (tm) strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
// //   else strcpy(buf, "unknown");
// //   return String(buf);
// // }

// // // ---------- Format Run Time (MM:SS) ----------
// // String formatRunTime(unsigned long seconds) {
// //   unsigned long minutes = seconds / 60;
// //   unsigned long secs = seconds % 60;
// //   char buf[8];
// //   sprintf(buf, "%02lu:%02lu", minutes, secs);
// //   return String(buf);
// // }

// // // ---------- Flatten JSON ----------
// // String flattenJSON(const String &input) {
// //   StaticJsonDocument<2048> inDoc;
// //   DeserializationError err = deserializeJson(inDoc, input);
// //   if (err) return input;

// //   StaticJsonDocument<2048> flat;
// //   for (JsonPair kv : inDoc.as<JsonObject>()) {
// //     if (String(kv.key().c_str()) != "drive_data") {
// //       flat[kv.key()] = kv.value();
// //     }
// //   }

// //   if (inDoc.containsKey("drive_data")) {
// //     JsonObject data = inDoc["drive_data"].as<JsonObject>();
// //     for (JsonPair kv : data) {
// //       flat[kv.key()] = kv.value();
// //     }
// //   }

// //   String output;
// //   serializeJson(flat, output);
// //   return output;
// // }


// // void handleSaveSerial() {
// //   if (!server.hasArg("id") || !server.hasArg("serial")) {
// //     // Serial.println("✗ Missing parameters");
// //     server.send(400, "text/plain", "Missing parameters");
// //     return;
// //   }
  
// //   String sid = server.arg("id");
// //   String serial = server.arg("serial");
  
// //   // Serial.println("=============================");
// //   // Serial.println("SERIAL NUMBER ASSIGNMENT");
// //   // Serial.println("=============================");
// //   // Serial.println("Slave ID: " + sid);
// //   // Serial.println("Serial Number: " + serial);
// //   // Serial.println("Format Breakdown:");
// //   // if (serial.length() >= 14) {
// //   //   Serial.println("  Customer: " + String(serial.charAt(0)) + " (" + (serial.charAt(0)=='P' ? "Elcozen" : "Regular") + ")");
// //   //   Serial.println("  Voltage: " + serial.substring(1,3) + "V");
// //   //   Serial.println("  Current: " + serial.substring(3,5) + "A");
// //   //   Serial.println("  Month: " + serial.substring(5,7));
// //   //   Serial.println("  Year: 20" + serial.substring(7,9));
// //   //   Serial.println("  User Serial: " + serial.substring(9));
// //   // }
  
// //   // Store in master
// //   bool found = false;
// //   for (auto &s : slaves) {
// //     if (s.id == sid) {
// //       s.serialNumber = serial;
// //       s.DriveSerialNumber = serial;
// //       // Serial.println("Assined Serial number is : " + s.DriveSerialNumber);
// //       // Serial.println("✓ Serial number saved successfully in master");
// //       // Serial.println("=============================");
// //       found = true;
// //       break;
// //     }
// //   }
  
// //   if (!found) {
// //     // Serial.println("✗ Slave not found in list");
// //     // Serial.println("=============================");
// //     server.send(404, "text/plain", "Slave not found");
// //     return;
// //   }
  
// //   server.send(200, "text/plain", "Serial number saved");
// // }

// // // // ---------- Handle POST from Slave ----------
// // // void handleSubmit() {
// // //   if (server.method() != HTTP_POST) {
// // //     server.send(405, "text/plain", "Method Not Allowed");
// // //     return;
// // //   }

// // //   String body = server.arg("plain");
// // //   if (body.isEmpty()) {
// // //     server.send(400, "text/plain", "Empty body");
// // //     return;
// // //   }

// // //   StaticJsonDocument<1024> doc;
// // //   DeserializationError err = deserializeJson(doc, body);
// // //   String sid;
  
// // //   if (!err && doc.containsKey("slave_id")) {
// // //     sid = String((const char*)doc["slave_id"]);
    
// // //     if (sid.startsWith("slave-")) {
// // //       String numPart = sid.substring(6);
// // //       int num = numPart.toInt();
// // //       sid = (num < 10) ? "0" + String(num) : String(num);
// // //     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
// // //       sid = "0" + sid;
// // //     }
// // //   } else {
// // //     sid = server.client().remoteIP().toString();
// // //   }

// // //   // Serial.println("\n=== Received data from Slave: " + sid + " ===");

// // //   String slaveIP = server.client().remoteIP().toString();
// // //   SlaveData* rec = findOrCreateSlave(sid, slaveIP);
  
// // //   if (rec) {
// // //     rec->lastUpdate = nowISO();
// // //     rec->rawJson = body;
    
// // //     if (!err) {
// // //       JsonObject d = doc["drive_data"];
// // //       int motorFreq = (int)d["Motor_Run_Freq"];
// // //       bool isRunning = (motorFreq > 0);
      
// // //       unsigned long now = millis() / 1000;
      
// // //       if (isRunning && !rec->wasRunning) {
// // //         rec->runStartTime = now;
// // //         rec->wasRunning = true;
// // //       } else if (!isRunning && rec->wasRunning) {
// // //         if (rec->runStartTime > 0) {
// // //           rec->totalRunTime += (now - rec->runStartTime);
// // //         }
// // //         rec->wasRunning = false;
// // //         rec->runStartTime = 0;
// // //       }
// // //     }
    
// // //     // Serial.println("✓ Updated slave " + sid);
// // //   }

// // //   String flatJson = flattenJSON(body);

// // //   String gsStatus = "NOT SENT";
// // //   if (String(GOOGLE_SHEETS_URL).length() > 10) {
// // //     HTTPClient http;
// // //     http.begin(GOOGLE_SHEETS_URL);
// // //     http.addHeader("Content-Type", "application/json");
// // //     int httpCode = http.POST(flatJson);
// // //     if (httpCode > 0) {
// // //       String payload = http.getString();
// // //       gsStatus = (httpCode >= 200 && httpCode < 300) ? String("OK ") + String(httpCode) : String("ERR ") + String(httpCode);
// // //     } else {
// // //       gsStatus = String("HTTP_FAIL: ") + http.errorToString(httpCode);
// // //     }
// // //     http.end();
// // //   }

// // //   if (rec) rec->gs_status = gsStatus;

// // //   StaticJsonDocument<256> resp;
// // //   resp["status"] = "received";
// // //   resp["slave"] = sid;
// // //   String respStr;
// // //   serializeJson(resp, respStr);
// // //   server.send(200, "application/json", respStr);
// // // }

// // // ---------- Handle POST from Slave ----------
// // // void handleSubmit() {
// // //   if (server.method() != HTTP_POST) {
// // //     server.send(405, "text/plain", "Method Not Allowed");
// // //     return;
// // //   }

// // //   String body = server.arg("plain");
// // //   if (body.isEmpty()) {
// // //     server.send(400, "text/plain", "Empty body");
// // //     return;
// // //   }

// // //   // Bigger doc to avoid overflow when 5+ slaves or more fields
// // //   StaticJsonDocument<2048> doc;
// // //   DeserializationError err = deserializeJson(doc, body);

// // //   String sid;

// // //   if (!err && doc.containsKey("slave_id")) {
// // //     sid = String((const char*)doc["slave_id"]);

// // //     // Debug: see what is coming
// // //     Serial.println("\n=== HANDLE SUBMIT ===");
// // //       Serial.print("Body: ");
// // //       Serial.println(body);  
// // //     // Serial.print("Raw slave_id: ");
// // //     // Serial.println(sid);

// // //     // Normalization for forms like "slave-1", "1"
// // //     if (sid.startsWith("slave-")) {
// // //       String numPart = sid.substring(6);
// // //       int num = numPart.toInt();
// // //       sid = (num < 10) ? "0" + String(num) : String(num);
// // //     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
// // //       sid = "0" + sid;
// // //     }
// // //   } else {
// // //     if (err) {
// // //       Serial.print("JSON ERROR in handleSubmit: ");
// // //       Serial.println(err.c_str());
// // //     }
// // //     sid = server.client().remoteIP().toString();
// // //   }



// // //   Serial.print("Normalized SID: ");
// // //   Serial.println(sid);

// // //   String slaveIP = server.client().remoteIP().toString();
// // //   SlaveData* rec = findOrCreateSlave(sid, slaveIP);

// // //   if (!rec) {
// // //     Serial.println("WARNING: Slave ID not found in predefined list!");
// // //   }

// // //   if (rec) {
// // //     rec->lastUpdate = nowISO();
// // //     rec->rawJson = body;

// // //   Serial.print("Slot ");
// // //   Serial.print(rec->id);
// // //   Serial.print(" rawJson len = ");
// // //   Serial.println(rec->rawJson.length());

// // //     if (!err) {
// // //       JsonObject d = doc["drive_data"];
// // //       int motorFreq = (int)d["Motor_Run_Freq"];
// // //       bool isRunning = (motorFreq > 0);

// // //       unsigned long now = millis() / 1000;

// // //       if (isRunning && !rec->wasRunning) {
// // //         rec->runStartTime = now;
// // //         rec->wasRunning = true;
// // //       } else if (!isRunning && rec->wasRunning) {
// // //         if (rec->runStartTime > 0) {
// // //           rec->totalRunTime += (now - rec->runStartTime);
// // //         }
// // //         rec->wasRunning = false;
// // //         rec->runStartTime = 0;
// // //       }
// // //     }

// // //     Serial.println("✓ Updated slave " + sid);
// // //   }

// // //   // --------- IMPORTANT CHANGE ----------
// // //   // Remove per-submit Google Sheets POST to avoid blocking other slaves.
// // //   // All sheet logging should be done from your explicit "Send to Sheet"
// // //   // or "/sheet-then-stop-all-online" endpoint using stored rec->rawJson.

// // //   String gsStatus = "NOT SENT";
// // //   if (rec) rec->gs_status = gsStatus;
// // //   // -------------------------------------

// // //   StaticJsonDocument<512> resp;
// // //   resp["status"] = "received";
// // //   resp["slave"] = sid;
// // //   String respStr;
// // //   serializeJson(resp, respStr);
// // //   server.send(200, "application/json", respStr);
// // // }

// // // ---------- Handle POST from Slave ----------
// // void handleSubmit() {
// //   if (server.method() != HTTP_POST) {
// //     server.send(405, "text/plain", "Method Not Allowed");
// //     return;
// //   }

// //   String body = server.arg("plain");
// //   if (body.isEmpty()) {
// //     server.send(400, "text/plain", "Empty body");
// //     return;
// //   }

// //   Serial.println("\n=== HANDLE SUBMIT ===");
// //   Serial.print("Body: ");
// //   Serial.println(body);

// //   // Bigger doc to avoid overflow when many fields
// //   StaticJsonDocument<2048> doc;
// //   DeserializationError err = deserializeJson(doc, body);

// //   String sid;

// //   if (!err && doc.containsKey("slave_id")) {
// //     sid = String((const char*)doc["slave_id"]);

// //     Serial.print("Raw slave_id: ");
// //     Serial.println(sid);

// //     // Normalize forms like "slave-1" or "1" to "01"
// //     if (sid.startsWith("slave-")) {
// //       String numPart = sid.substring(6);
// //       int num = numPart.toInt();
// //       sid = (num < 10) ? "0" + String(num) : String(num);
// //     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
// //       sid = "0" + sid;
// //     }
// //   } else {
// //     if (err) {
// //       Serial.print("JSON ERROR in handleSubmit: ");
// //       Serial.println(err.c_str());
// //     }
// //     sid = server.client().remoteIP().toString();
// //   }

// //   Serial.print("Normalized SID: ");
// //   Serial.println(sid);

// //   String slaveIP = server.client().remoteIP().toString();
// //   SlaveData* rec = findOrCreateSlave(sid, slaveIP);

// //   if (!rec) {
// //     Serial.println("WARNING: Slave ID not found in predefined list!");
// //   }

// //   if (rec) {
// //     rec->lastUpdate = nowISO();
// //     rec->rawJson = body;

// //     Serial.print("Slot ");
// //     Serial.print(rec->id);
// //     Serial.print(" rawJson len = ");
// //     Serial.println(rec->rawJson.length());

// //     if (!err) {
// //       JsonObject d = doc["drive_data"];
// //       int motorFreq = (int)d["Motor_Run_Freq"];
// //       bool isRunning = (motorFreq > 0);

// //       unsigned long now = millis() / 1000;

// //       if (isRunning && !rec->wasRunning) {
// //         rec->runStartTime = now;
// //         rec->wasRunning = true;
// //       } else if (!isRunning && rec->wasRunning) {
// //         if (rec->runStartTime > 0) {
// //           rec->totalRunTime += (now - rec->runStartTime);
// //         }
// //         rec->wasRunning = false;
// //         rec->runStartTime = 0;
// //       }
// //     }

// //     Serial.println("✓ Updated slave " + sid);
// //   }

// //   // No per-submit Google Sheets call here; sheet logging is done elsewhere.
// //   String gsStatus = "NOT SENT";
// //   if (rec) rec->gs_status = gsStatus;

// //   StaticJsonDocument<256> resp;
// //   resp["status"] = "received";
// //   resp["slave"] = sid;
// //   String respStr;
// //   serializeJson(resp, respStr);
// //   server.send(200, "application/json", respStr);
// // }


// // // ---------- Handle Settings Update ----------
// // void handleSettings() {
// //   if (!server.hasArg("id") || !server.hasArg("serial") || !server.hasArg("motor") || !server.hasArg("hp")) {
// //     server.send(400, "text/plain", "Missing parameters");
// //     return;
// //   }
  
// //   String sid = server.arg("id");
// //   String serial = server.arg("serial");
// //   String motor = server.arg("motor");
// //   String hp = server.arg("hp");
  
// //   for (auto &s : slaves) {
// //     if (s.id == sid) {
// //       s.serialNumber = serial;
// //       s.motorType = motor;
// //       s.motorHP = hp;
// //       // Serial.println("Settings updated for " + sid);
// //       server.send(200, "text/plain", "OK");
// //       return;
// //     }
// //   }
// //   server.send(404, "text/plain", "Not found");
// // }

// // void handleSendMotorConfig() {
// //   if (!server.hasArg("id") || !server.hasArg("motor") || !server.hasArg("hp")) {
// //     server.send(400, "text/plain", "Missing parameters");
// //     return;
// //   }
  
// //   String sid = server.arg("id");
// //   String motor = server.arg("motor");
// //   String hp = server.arg("hp");
  
// //   // Serial.println("\n=== Send Motor Config ===");
// //   // Serial.println("Slave ID: " + sid);
  
// //   String slaveIP = "";
// //   for (auto &s : slaves) {
// //     if (s.id == sid && s.ip.length() > 0) {
// //       slaveIP = s.ip;
// //       s.motorType = motor;
// //       s.motorHP = hp;
// //       Serial.println("Found slave IP: " + slaveIP);
// //       break;
// //     }
// //   }
  
// //   if (slaveIP.length() == 0) {
// //     Serial.println("ERROR: Slave not found or offline");
// //     server.send(404, "text/plain", "Slave offline or not found");
// //     return;
// //   }
  
// //   HTTPClient http;
// //   String url = "http://" + slaveIP + "/setmotor?motor=" + encodeURIComponent(motor) + "&hp=" + hp;
// //   // Serial.println("Sending to: " + url);
  
// //   http.begin(url);
// //   http.setTimeout(5000);
  
// //   // Serial.println("Waiting for response...");
// //   int code = http.GET();
// //   // Serial.println("HTTP Code: " + String(code));
  
// //   String response = "";
// //   if (code > 0) {
// //     response = http.getString();
// //     // Serial.println("Response: " + response);
// //   } else {
// //     // Serial.println("HTTP Error: " + http.errorToString(code));
// //     return;
// //   }
  
// //   http.end();
  
// //   if (code == 200) {
// //     server.send(200, "text/plain", "response");
// //   } else {
// //     server.send(500, "text/plain", "Failed: HTTP " + String(code) + " - " + http.errorToString(code));
// //   }
// // }


// // // Helper function to URL encode
// // String encodeURIComponent(String str) {
// //   String encoded = "";
// //   char c;
// //   for (int i = 0; i < str.length(); i++) {
// //     c = str.charAt(i);
// //     if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
// //       encoded += c;
// //     } else if (c == ' ') {
// //       encoded += "%20";
// //     } else {
// //       char buf[4];
// //       sprintf(buf, "%%%02X", c);
// //       encoded += buf;
// //     }
// //   }
// //   return encoded;
// // }

// // // ---------- Handle Read Motor Params from Slave ----------
// // void handleReadMotorParams() {
// //   if (!server.hasArg("id")) {
// //     server.send(400, "application/json", "{\"error\":\"Missing id\"}");
// //     return;
// //   }
  
// //   String sid = server.arg("id");
  
// //   String slaveIP = "";
// //   SlaveData* slaveData = nullptr;
  
// //   for (auto &s : slaves) {
// //     if (s.id == sid && s.ip.length() > 0) {
// //       slaveIP = s.ip;
// //       slaveData = &s;
// //       break;
// //     }
// //   }
  
// //   if (slaveIP.length() == 0) {
// //     server.send(404, "application/json", "{\"error\":\"Slave offline\"}");
// //     return;
// //   }
  
// //   HTTPClient http;
// //   String url = "http://" + slaveIP + "/getparams";
// //   // Serial.println("Reading motor params from: " + url);
// //   http.begin(url);
// //   // http.setTimeout(3000);
// //   http.setTimeout(3000);
// //   int code = http.GET();
// //   String response = http.getString();
// //   http.end();
  
// //   // Serial.println("Response code: " + String(code));
// //   // Serial.println("Response body: " + response);
  
// //   if (code == 200 && slaveData) {
// //     // Parse and store the parameters
// //     StaticJsonDocument<1024> doc;
// //     DeserializationError err = deserializeJson(doc, response);
    
// //     if (!err && doc.containsKey("success") && doc["success"]) {
// //       slaveData->freqMax = doc["freqMax"] | 0;
// //       slaveData->controlType = doc["controlType"] | 0;
// //       slaveData->ratedVoltage = doc["ratedVoltage"] | 0;
// //       slaveData->paramsValid = true;
      
// //       // Serial.println("✓ STORED PARAMS for " + sid + ":");
// //       // Serial.println("  freqMax: " + String(slaveData->freqMax));
// //       // Serial.println("  controlType: " + String(slaveData->controlType));
// //       // Serial.println("  ratedVoltage: " + String(slaveData->ratedVoltage));
// //       // Serial.println("  paramsValid: TRUE");
// //     } else {
// //       // Serial.println("✗ Failed to parse JSON or success=false");
// //       return;
// //     }
    
// //     server.send(200, "application/json", response);
// //   } else {
// //     // Serial.println("✗ HTTP request failed");
// //     server.send(500, "application/json", "{\"error\":\"Failed to read\"}");
// //   }
// // }


// // // ---------- Send Command to Slave ----------
// // void handleCommand(const String &cmd) {
// //   if (!server.hasArg("id")) {
// //     server.send(400, "text/plain", "Missing ID");
// //     return;
// //   }
// //   String sid = server.arg("id");

// //   for (auto &s : slaves) {
// //     if (s.id == sid && s.ip.length() > 0) {
// //       HTTPClient http;
// //       String url = "http://" + s.ip + "/" + cmd;
// //       http.begin(url);
// //       int code = http.GET();
// //       http.end();
// //       server.send(200, "text/plain", "OK");
// //       return;
// //     }
// //   }
// //   server.send(404, "text/plain", "Not found");
// // }

// // // void handleTrigger() { handleCommand("trigger"); }
// // void handleStart()   { handleCommand("start"); }
// // void handleStop()    { handleCommand("stop"); }

// // void handleReset() {
// //   if (!server.hasArg("id")) {
// //     server.send(400, "text/plain", "Missing id");
// //     return;
// //   }

// //   String sid = server.arg("id");
// //   // Serial.println("=== RESET RUNTIME ===");
// //   // Serial.println("Slave ID: " + sid);

// //   // Find slave and reset runtime
// //   bool found = false;
// //   for (auto &s : slaves) {
// //     if (s.id == sid) {
// //       // Reset runtime counters
// //       s.totalRunTime = 0;
// //       s.runStartTime = 0;
// //       s.wasRunning = false;
// //       // Serial.println("✓ Runtime reset to 00:00 for slave " + sid);
// //       found = true;
// //       break;
// //     }
// //   }

// //   if (found) {
// //     server.send(200, "text/plain", "Runtime reset");
// //   } else {
// //     // Serial.println("✗ Slave not found");
// //     server.send(404, "text/plain", "Slave not found");
// //   }
  
// //   // Serial.println("=============================");
// // }

// // String buildIndexPage() {
// //   String html = "<!doctype html><html><head><meta charset='utf-8'><title>ESP32 Master</title>";
// //   html += R"rawliteral(
// // <style>
// // @import url('https://fonts.googleapis.com/css2?family=Rajdhani:wght@500;700&display=swap');


// // :root{
// //   --panel-bg:#7fa9b8; --display-bg:#000080; --led-color:#ffff00; --led-glow:#ff4400;
// //   --label-bg:rgba(255,255,255,0.85); --label-text:#000080; --card-bg:#a8c5d1;
// //   --border-metal:#2c3e50; --fault-color:#ff0000
// // }

// // body{font-family:'Segoe UI',Arial,sans-serif;background:linear-gradient(135deg,#6b8e9f 0%,#7fa9b8 100%);margin:0;padding:20px;display:flex;flex-direction:column;align-items:center;min-height:100vh}
// // .panel{width:95%;max-width:1400px}
// // h1{text-align:center;color:#1a3a4a;text-shadow:2px 2px 4px rgba(0,0,0,0.2);font-size:28px;margin-bottom:12px}

// // /* Collapsible toolbars */
// // .toolbar-wrap{
// //   width:100%; box-sizing:border-box; margin:8px 0 12px 0;
// //   border:3px solid #06c; border-radius:12px; overflow:hidden;
// //   background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);
// //   box-shadow:0 6px 22px rgba(0,102,204,0.18)
// // }
// // .toolbar-head{ display:flex; align-items:center; justify-content:space-between; padding:8px 12px; background:#e9f2ff; border-bottom:1px solid #cfe3ff }
// // .toolbar-title{ font-weight:900; color:#06c; margin:0 }
// // .toolbar-toggle{
// //   background:#06c; color:#fff; border:none; border-radius:6px;
// //   font-size:12px; font-weight:800; cursor:pointer; padding:6px 10px
// // }
// // .toolbar-body{ padding:12px 14px }
// // .toolbar-body.hidden{ display:none }

// // /* Toolbar content elements */
// // .toolbar-row{display:flex;gap:10px;flex-wrap:wrap;align-items:flex-end}
// // .tfield{display:flex;flex-direction:column;gap:4px}
// // .tlabel{font-size:13px;font-weight:900;color:#495057;text-transform:uppercase;letter-spacing: 0.06em;}
// // .tselect,.tinput{padding:6px 8px;border:2px solid #ced4da;border-radius:6px;font-size:13px;min-width:100px}
// // .tgenerated{
// //   background:#e9ecef; font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif;font-size:26px;font-weight:900;color:#06c;
// //   letter-spacing:2px;text-align:center;border:2px solid #ced4da;border-radius:8px;padding:8px 10px;min-width:260px
// // }
// // .tbtn{padding: 8px 12px;border:none;border-radius:8px;font-size:12px;font-weight:900;color:#fff;cursor:pointer;letter-spacing: 0.04em}
// // .tbtn-assign{background:#28a745}
// // .tbtn-motor{background:#ff8c00}

// // /* Grid and Cards */
// // .grid{display:block;padding:8px 10px}
// // .slave-card{
// //   position:relative;width:100%;margin:14px 0;border:2px solid var(--border-metal);border-radius:8px;
// //   background:linear-gradient(180deg, rgba(168,197,209,0.55) 0%, rgba(168,197,209,0.35) 100%);
// //   padding:18px 18px 18px 82px; box-sizing:border-box;
// //   box-shadow: inset 0 1px 0 rgba(255,255,255,0.35), 0 2px 8px rgba(0,0,0,0.08)
// // }
// // .slave-card::before{
// //   content: attr(data-slave-id); position:absolute; left:18px; top:14px;
// //   width:36px;height:20px;border:2px solid var(--border-metal);border-radius:4px;
// //   display:flex;align-items:center;justify-content:center;font-weight:700;font-size:11px;color:#1a3a4a;background:#fff
// // }

// // /* When excluded, show wrong mark instead of ID */
// // .slave-card.excluded::before {
// //   content: "✖";          /* or "X" or "❌" */
// //   background: #ffdddd;
// //   color: #a22;
// // }
// // .row-inner{border:2px solid var(--border-metal); border-radius:10px;background:#eaf3ff; padding:10px 12px;box-shadow: inset 0 1px 0 rgba(255,255,255,0.6)}

// // /* Single-line metrics */
// // .meter-strip{
// //   background:linear-gradient(180deg,#000080 0%, #001b8a 100%);
// //   border:2px solid var(--border-metal); border-radius:10px;
// //   padding:6px 8px; display:flex; align-items:center; gap:8px; flex-wrap:nowrap; justify-content:space-between;
// //   box-shadow: inset 0 0 12px rgba(0,0,0,0.45); margin-bottom:10px
// // }
// // .meter-pill{
// //   background:linear-gradient(180deg,#0013c0 0%, #00108f 100%);
// //   border:2px solid var(--border-metal); border-radius:8px;
// //   padding:6px 8px; flex: 1 1 0; min-width: 0; max-width: 20%; color:#fff;
// //   display:flex; flex-direction:column; align-items:center; box-shadow: inset 0 0 10px rgba(0,0,0,0.35)
// // }
// // .pill-title{ font-size:10px; font-weight:900; text-transform:uppercase; letter-spacing:0.5px }
// // .pill-row{ display:flex; gap:4px; align-items:baseline; margin-top:1px }
// // .pill-val{
// //   font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif; font-size:26px; font-weight:700; color:var(--led-color); letter-spacing: 0.04em; line-height: 1;
// //   text-shadow:none, 0 0 1px #fff3
// // }
// // .pill-unit{ font-size:16px; font-weight:900; opacity:0.9 }

// // /* Info + buttons */
// // .row-info{ display:grid; grid-template-columns:1.2fr 1fr; gap:14px; align-items:start }
// // .info-grid{ display:grid; grid-template-columns:1fr 1fr; gap:8px }

// // /* Compact inline meta row */
// // .info-inline{
// //   background:rgba(255,255,255,0.6);
// //   border:1px solid #b8c6d0;
// //   border-radius:6px;
// //   padding:6px 8px;
// //   display:flex;
// //   align-items:center;
// //   gap:10px;
// //   font-size:12px;
// //   font-weight:700;
// //   color:#1a3a4a;
// // }
// // .info-inline .meta{ display:flex; align-items:baseline; gap:6px; white-space:nowrap }
// // .info-inline .sep{ opacity:0.6 }

// // /* Micro buttons */
// // .micro-buttons{ display:flex; gap:8px; flex-wrap:wrap; justify-content:flex-end }
// // .micro{
// //   padding:6px 10px; font-size:11px; font-weight:900; border-radius:6px; border:2px solid var(--border-metal);
// //   color:#fff; cursor:pointer; box-shadow: inset 0 1px 0 rgba(255,255,255,0.25), 0 2px 6px rgba(0,0,0,0.15)
// // }
// // .micro-start{ background:#28a745 } .micro-stop{ background:#ff8c00 } .micro-reset{ background:#06c } .micro-settings{ background:#6c757d }
// // .micro:hover{ transform:translateY(-1px) } .micro:active{ transform:translateY(1px) }

// // /* Overlays, toasts, state */
// // .fault-overlay,.stop-overlay{
// //   position:absolute; z-index:110; left:0; right:0; top:0; bottom:0; border-radius:10px;   padding:12px; border-radius:10px;
// //   display:none;
// //   overflow:auto;           /* scroll if content is taller than card */
// // }
// // .fault-overlay{ background:linear-gradient(135deg,#ff5555 0%,#ff0000 100%); border:3px solid #8b0000; display:none; overflow:auto; box-shadow:0 8px 25px rgba(255,0,0,0.6) }
// // .fault-overlay.show{display:flex;flex-direction:column;align-items:center;justify-content:center}
// // .fault-header{text-align:center;margin-bottom:10px} .fault-icon{font-size:40px;margin-bottom:8px}
// // .fault-title{font-size:18px;font-weight:bold;color:#fff;text-transform:uppercase;text-shadow:2px 2px 4px rgba(0,0,0,0.3)}
// // .fault-details{background:rgba(255,255,255,0.95);border-radius:8px;padding:12px;margin:10px 0;width:100%;max-width:520px}
// // .fault-info{display:flex;justify-content:space-between;margin:8px 0;font-size:14px}
// // .fault-label{font-weight:bold;color:#333} .fault-value{color:#f00;font-weight:900;font-size:16px}
// // .fault-ack-btn{width:100%;max-width:520px;padding:10px;background:#fff;color:#f00;border:3px solid #f00;border-radius:8px;font-weight:bold;font-size:14px;cursor:pointer;margin-top:10px;text-transform:uppercase}

// // .stop-overlay{ background:rgba(0,0,0,0.55); backdrop-filter:blur(2px); border:2px solid #ff8c00; display:none; align-items:center; justify-content:center }
// // .stop-overlay.show{ display:flex }
// // .stop-overlay-content{
// //   background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%); border:4px solid #ff8c00; border-radius:12px;
// //   padding:14px; width:100%; max-width:520px; box-shadow:0 10px 40px rgba(255,140,0,0.35)
// // }
// // .stop-overlay-title{ text-align:center; font-size:18px; font-weight:900; color:#ff8c00; margin-bottom:8px; text-transform:uppercase }
// // .stop-overlay-message{ text-align:center; font-size:13px; color:#333; margin-bottom:12px }
// // .stop-overlay-buttons{ display:flex; flex-direction:column; gap:8px }
// // .stop-overlay-btn{ width:100%; padding:10px; border:none; border-radius:8px; font-size:13px; font-weight:bold; cursor:pointer; text-transform:uppercase }
// // .stop-overlay-btn-sheet{ background:#28a745; color:#fff } .stop-overlay-btn-stop{ background:#ff8c00; color:#fff } .stop-overlay-btn-cancel{ background:#6c757d; color:#fff }

// // .inline-toast{
// //   position:absolute; z-index:120; left:90px; right:26px; top:8px;
// //   padding:8px 10px; border-radius:8px; display:none; text-align:center;
// //   border:2px solid transparent; font-weight:700; font-size:12px
// // }
// // .toast-info{background:#d1ecf1;color:#0c5460;border-color:#bee5eb}
// // .toast-ok{background:#d4edda;color:#155724;border-color:#c3e6cb}
// // .toast-warn{background:#fff3cd;color:#856404;border-color:#ffeeba}
// // .toast-error{background:#f8d7da;color:#721c24;border-color:#f5c6cb}

// // .slave-card.online{ border-color:#ffcc00 } .slave-card.running{ border-color:#0c4 } .slave-card.offline{ border-color:#c44 }
// // .offline-msg{ text-align:center; font-weight:bold; color:#900; font-size:16px; padding:12px; background:rgba(255,200,200,0.5); border-radius:8px }

// // /* Settings modal (unchanged structure) */
// // .settings-modal{display:none;position:fixed;z-index:2000;left:0;top:0;width:100%;height:100%;background:rgba(0,0,0,0.7);animation:fadeIn 0.3s;overflow-y:auto}
// // .settings-modal.show{display:flex;align-items:center;justify-content:center}
// // @keyframes fadeIn{from{opacity:0}to{opacity:1}}
// // .settings-content{background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);border:4px solid #06c;border-radius:15px;padding:30px;max-width:600px;width:90%;max-height:90vh;overflow-y:auto;box-shadow:0 10px 50px rgba(0,102,204,0.5)}
// // .settings-header{text-align:center;margin-bottom:20px}
// // .settings-title{font-size:28px;font-weight:900;color:#06c;margin:6px 0;text-transform:uppercase}
// // .settings-subtitle{font-size:18px;font-weight:700;color:#333;margin-bottom:6px}
// // .form-group{margin-bottom:20px}
// // .form-row{display:flex;gap:15px;margin-bottom:20px}
// // .form-group-half{flex:1}
// // .form-label{display:block;font-weight:bold;color:#333;margin-bottom:8px;font-size:14px}
// // .form-input,.form-select{width:100%;padding:10px;border:2px solid #ccc;border-radius:6px;font-size:14px;box-sizing:border-box}
// // .serial-builder{background:#f8f9fa;border:2px solid #dee2e6;border-radius:8px;padding:15px;margin:10px 0}
// // .serial-row{display:flex;gap:10px;margin-bottom:10px}
// // .serial-field{flex:1;display:flex;flex-direction:column}
// // .serial-sublabel{font-size:11px;font-weight:bold;color:#495057;margin-bottom:4px;text-transform:uppercase}
// // .form-select-sm,.form-input-sm{width:100%;padding:6px;border:1px solid #ced4da;border-radius:4px;font-size:13px}
// // .save-serial-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
// // .send-motor-btn{width:100%;padding:12px;background:#ff8c00;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;margin:20px 0}
// // .retrieve-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
// // .params-display-box{display:flex;align-items:center;justify-content:space-between;background:linear-gradient(135deg,#f8f9fa 0%, #e9ecef 100%);border:2px solid #06c;border-radius:10px;padding:15px 20px;margin:15px 0;box-shadow:0 4px 12px rgba(0, 102, 204, 0.15)}
// // .param-item{display:flex;align-items:baseline;gap:6px;flex:1;justify-content:center}
// // .param-label{font-size:12px;font-weight:bold;color:#495057;text-transform:uppercase}
// // .param-value{font-family:'Orbitron', monospace;font-size:22px;font-weight:900;color:#06c;min-width:50px;text-align:center}
// // .param-unit{font-size:14px;font-weight:bold;color:#6c757d}
// // .param-separator{font-size:24px;color:#dee2e6;font-weight:300;padding:0 10px}
// // .settings-buttons{display:flex;gap:10px;margin-top:10px}
// // .settings-btn{flex:1;padding:12px;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;background:#6c757d;color:#fff}


// // /* Base transition for smooth color changes */
// // .tbtn, .micro, .stop-overlay-btn, .save-serial-btn, .send-motor-btn, .retrieve-btn{
// //   transition: background-color 160ms ease, transform 80ms ease, box-shadow 160ms ease;
// // }

// // /* Hover and active (press) feedback */
// // .tbtn:hover, .micro:hover, .stop-overlay-btn:hover, .save-serial-btn:hover, .send-motor-btn:hover, .retrieve-btn:hover{
// //   filter: brightness(1.25);
// //   box-shadow: 0 2px 8px rgba(0,0,0,0.18);
// // }
// // .tbtn:active, .micro:active, .stop-overlay-btn:active, .save-serial-btn:active, .send-motor-btn:active, .retrieve-btn:active{
// //   transform: translateY(1px);
// //   filter: brightness(0.95);
// // }

// // /* Disabled state clarity */
// // .tbtn:disabled, .micro:disabled, .stop-overlay-btn:disabled, .save-serial-btn:disabled, .send-motor-btn:disabled, .retrieve-btn:disabled{
// //   opacity: 0.55;
// //   cursor: not-allowed;
// //   box-shadow: none;
// // }

// // .transformer-serial-bar {
// //   margin-top: 4px;
// // }

// // .transformer-serial {
// //   width: 170px;
// //   font-size: 13px;
// //   padding: 6px 10px;
// //   border-radius: 999px;
// //   border: 2px solid rgba(255,255,255,0.9);
// //   background: rgba(255,255,255,0.15);
// //   color: #013a63;
// //   outline: none;
// //   box-shadow: 0 2px 4px rgba(0,0,0,0.25);
// //   transition: border-color 120ms ease, box-shadow 120ms ease, background 120ms ease;
// // }

// // .transformer-serial::placeholder {
// //   color: rgba(1,42,74,0.65);
// //   font-style: italic;
// // }

// // .transformer-serial:focus {
// //   border-color: #06c;
// //   background: rgba(255,255,255,0.9);
// //   box-shadow: 0 0 0 2px rgba(0,102,204,0.25);
// // }


// // /* One-second flash utility colors */
// // .btn-flash-ok{ background-color:#28a745 !important; }   /* green flash */ 
// // .btn-flash-warn{ background-color:#ff8c00 !important; } /* orange flash */
// // .btn-flash-err{ background-color:#dc3545 !important; }  /* red flash */


// // /* Responsive */
// // @media (max-width:1100px){ .pill-val{ font-size:15px } }
// // @media (max-width:980px){
// //   .meter-strip{ gap:6px; padding:6px }
// //   .pill-title{ font-size:9px }
// //   .pill-val{ font-size:14px }
// //   .pill-unit{ font-size:14px }
// //   .row-info{ grid-template-columns:1fr; gap:10px }
// //   .micro-buttons{ justify-content:flex-start }
// // }
// // /* Optional compact view */
// // .compact .toolbar-wrap{ display:none }
// // .compact .info-inline{ display:none }
// // </style>
// // </head><body>
// // <div class='panel'>
// //   <h1>🔧 Master Control Panel 🔧</h1>
// //   <div class="viewbar">
// //     <label><input type="checkbox" id="compactToggle" onchange="document.body.classList.toggle('compact', this.checked)"> Compact view</label>
// //   </div>

// //   <!-- Collapsible Serial Number Builder -->
// //   <div class="toolbar-wrap" id="tb-serial">
// //     <div class="toolbar-head">
// //       <h3 class="toolbar-title">Serial Number Builder</h3>
// //       <button class="toolbar-toggle" onclick="toggleToolbar('tb-serial')">Hide/Show</button>
// //     </div>
// //     <div class="toolbar-body" id="tb-serial-body">
// //       <div class="toolbar-row">
// //         <div class="tfield"><label class="tlabel">Customer</label>
// //           <select id="g_serialCustomer" class="tselect" onchange="updateGlobalSerialField()">
// //             <option value="B">Regular (B)</option>
// //             <option value="P">Elcozen (P)</option>
// //           </select>
// //         </div>
// //         <div class="tfield"><label class="tlabel">Voltage</label>
// //           <select id="g_serialVoltage" class="tselect" onchange="updateGlobalSerialField()">
// //             <option value="20">20V</option><option value="45">45V</option><option value="46">46V</option>
// //             <option value="50">50V</option><option value="80">80V</option><option value="90">90V</option>
// //           </select>
// //         </div>
// //         <div class="tfield"><label class="tlabel">Current</label>
// //           <select id="g_serialCurrent" class="tselect" onchange="updateGlobalSerialField()">
// //             <option value="08">8A</option><option value="10">10A</option><option value="12">12A</option>
// //             <option value="15">15A</option><option value="20">20A</option>
// //           </select>
// //         </div>
// //         <div class="tfield"><label class="tlabel">User Serial (5 digits)</label>
// //           <input id="g_serialUserInput" class="tinput" maxlength="5" placeholder="00001" oninput="updateGlobalSerialField()">
// //         </div>
// //         <div class="tfield" style="flex:1;min-width:260px">
// //           <label class="tlabel">Generated Serial</label>
// //           <input id="g_serialNumber" class="tgenerated" readonly>
// //         </div>
// //         <button class="tbtn tbtn-assign" onclick="assignSerialsToOnline()">Assign to all online</button>
// //       </div>
// //     </div>
// //   </div>

// //   <!-- Collapsible PMSM Presets and Global Actions -->
// //   <div class="toolbar-wrap" id="tb-pmsm">
// //     <div class="toolbar-head">
// //       <h3 class="toolbar-title">Motor Config (All Online) — PMSM Presets</h3>
// //       <button class="toolbar-toggle" onclick="toggleToolbar('tb-pmsm')">Hide/Show</button>
// //     </div>
// //     <div class="toolbar-body" id="tb-pmsm-body">
// //       <div class="toolbar-row" style="gap:8px">
// //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('1', event)">  PMSM 1 HP</button>
// //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('3', event)">  PMSM 3 HP</button>
// //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('5', event)">  PMSM 5 HP</button>
// //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('7.5', event)">  PMSM 7.5 HP</button>
// //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('10', event)">  PMSM 10 HP</button>

// //         <button class="tbtn tbtn-assign" onclick="startAllOnline()">Start all online</button>
// //         <button class="tbtn tbtn-assign" onclick="stopAllOnline()">Stop all online</button>
// //         <button class="tbtn tbtn-assign" onclick="sendSheetThenStopAll()">Send to sheet + Stop (all online)</button>
// //         <button class="tbtn tbtn-assign" onclick="retrieveAllParamsMain()">Retrieve params (all online)</button>
// //       </div>
// //     </div>
// //   </div>

// //   <div class='grid' id='slaveGrid'>
// // )rawliteral";

// //   // Build device cards
// //   for (auto &s : slaves) {
// //     StaticJsonDocument<2048> doc;
// //     DeserializationError err = deserializeJson(doc, s.rawJson);
// //     bool online = (!err && s.rawJson.length() > 0);

// //     int faultState = 0;
// //     bool isRunning = false;
// //     if (online) {
// //       JsonObject d = doc["drive_data"];
// //       faultState = (int)d["fault_state"];
// //       isRunning = ((int)d["Motor_Run_Freq"] > 0);
// //     }

// //     unsigned long currentRunTime = s.totalRunTime;
// //     if (s.wasRunning && s.runStartTime > 0) {
// //       currentRunTime += ((millis() / 1000) - s.runStartTime);
// //     }
// //     String runtimeStr = formatRunTime(currentRunTime);

// //     String cardClass = "slave-card";
// //     if (online) {
// //       cardClass += " online";
// //       if (faultState > 0) cardClass += " fault";
// //       else if (isRunning) cardClass += " running";
// //     } else {
// //       cardClass += " offline";
// //     }

// //     html += "<div class='" + cardClass + "' id='slave-" + s.id + "' data-fault-code='" + String(faultState) + "' data-slave-id='" + s.id + "'>";

// //     // Fault overlay
// //     String faultClass = "fault-overlay";
// //     if (faultState > 0) faultClass += " show";
// //     html += "<div class='" + faultClass + "' id='faultAlert-" + s.id + "'>";
// //     // html += "  <div class='fault-header'><div class='fault-icon'>⚠️</div><div class='fault-title'>FAULT DETECTED!</div></div>";
// //     html += "  <div class='fault-details'>";
// //     // html += "    <div class='fault-info'><span class='fault-label'>Slave:</span><span class='fault-value'>" + s.id + "</span></div>";
// //     // html += "    <div class='fault-info'><span class='fault-label'>Code:</span><span class='fault-value' id='faultCode-" + s.id + "'>" + String(faultState) + "</span></div>";
// //     html += "    <div class='fault-info'><span class='fault-label'>Name:</span><span class='fault-value' id='faultName-" + s.id + "'>" + getFaultName(faultState) + "</span></div>";
// //     html += "  </div>";
// //     html += "  <button class='fault-ack-btn' onclick=\"acknowledgeFault('" + s.id + "')\">ACKNOWLEDGE</button>";
// //     html += "</div>";

// //     // Stop overlay
// //     html += "<div class='stop-overlay' id='stopOverlay-" + s.id + "'>";
// //     html += "  <div class='stop-overlay-content'>";
// //     // html += "    <div class='stop-overlay-title'>⏸ STOP DRIVE</div>";
// //     // html += "    <div class='stop-overlay-message'>Choose how to stop this drive:</div>";
// //     html += "    <div class='stop-overlay-buttons'>";
// //     html += "      <button class='stop-overlay-btn stop-overlay-btn-sheet' onclick=\"sendToSheetAndStop('" + s.id + "')\">📊 SEND TO SHEET & STOP</button>";
// //     html += "      <button class='stop-overlay-btn stop-overlay-btn-stop' onclick=\"instantStop('" + s.id + "')\">⏹ STOP IMMEDIATELY</button>";
// //     html += "      <button class='stop-overlay-btn stop-overlay-btn-cancel' onclick=\"closeStopOverlay('" + s.id + "')\">✖ CANCEL</button>";
// //     html += "    </div>";
// //     html += "  </div>";
// //     html += "</div>";

// //     html += "<div class='inline-toast' id='toast-" + s.id + "'></div>";

// //     // Inner panel
// //     html += "<div class='row-inner'>";
// //     html += "<div class='meter-strip'>";

// //     if (online) {
// //       JsonObject d = doc["drive_data"];
// //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='volt-" + s.id + "'>" + String((float)d["DC_volts"] / 10.0, 1) + "</div><div class='pill-unit'>V</div></div></div>";
// //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='freq-" + s.id + "'>" + String((int)d["Motor_Run_Freq"]) + "</div><div class='pill-unit'>Hz</div></div></div>";
// //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='curr-" + s.id + "'>" + String((float)d["motor_current"] / 100.0, 2) + "</div><div class='pill-unit'>A</div></div></div>";
// //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='temp-" + s.id + "'>" + String((float)d["device_temperature"] / 10.0, 1) + "</div><div class='pill-unit'>°C</div></div></div>";
// //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val runtime-digits' id='runtime-" + s.id + "'>" + runtimeStr + "</div><div class='pill-unit'>MM:SS</div></div></div>";
// //     } else {
// //       html += "  <div class='meter-pill'><div class='pill-title'>OFFLINE</div><div class='pill-row'><div class='pill-val'>--</div></div></div>";
// //     }

// //     html += "</div>"; // meter-strip

// //     html += "  <div class='row-info'>";
// //     html += "    <div class='info-grid'>";

// //     // Motor type and HP remain in grid for visibility
// //     html += "      <div class='info-inline'>";
// //     html += "        <span id='freqmax-" + s.id + "'>--</span></span>";
// //     html += "        <span class='sep'>|</span>";
// //     html += "        <span id='ratedvolt-" + s.id + "'>--</span></span>";
// //     html += "        <span class='sep'>|</span>";
// //     html += "        <span id='serial-" + s.id + "'>" + (s.DriveSerialNumber.length() ? s.DriveSerialNumber : "--") + "</span></span>";
// //     html += "      </div>";
// //     // html += "      <div class='info-inline'>";
// //     // html += "        <span class='meta'><span>MOTOR:</span><span id='motortype-" + s.id + "'>" + (s.motorType.length() ? getMotorTypeName(s.motorType) : "Not Set") + "</span></span>";
// //     // html += "        <span class='sep'>|</span>";
// //     // html += "        <span class='meta'><span>HP:</span><span id='motorhp-" + s.id + "'>" + (s.motorHP.length() ? s.motorHP + " HP" : "Not Set") + "</span></span>";
// //     // html += "      </div>";

// //         // html += "<div class='sheet-exclude-bar'>";
// //         // html += "  <label style='font-size:11px;color:#a22'>";
// //         // html += "    <input type='checkbox' class='sheet-exclude' data-id='" + s.id + "'>";
// //         // html += "    Exclude from Sheet";
// //         // html += "  </label>";
// //         // html += "</div>";

// //     html += "<div class='transformer-serial-bar'>";
// //     html += "  <input type='text' class='transformer-serial'  placeholder='Transformer Serial'  data-id='" + s.id + "'>";
// //     html += "</div>";


// //     // =====================================
// //     html += "    </div>";
// //     html += "    <div class='micro-buttons'>";
// //     html += "      <button class='micro micro-start' onclick=\"fetch('/start?id=" + s.id + "')\">START</button>";
// //     html += "      <button class='micro micro-stop' onclick=\"openStopOverlay('" + s.id + "')\">STOP</button>";
// //     html += "      <button class='micro micro-reset' onclick=\"fetch('/reset?id=" + s.id + "')\">RESET</button>";
// //     html += "      <button class='micro micro-settings' onclick=\"openSettings('" + s.id + "','" + s.DriveSerialNumber + "','" + s.motorType + "','" + s.motorHP + "')\">SETTINGS</button>";
// //     html += "    </div>";
// //     html += "  </div>"; // row-info

// //     html += "</div>"; // row-inner
// //     html += "</div>"; // slave-card
// //   }

// //   html += "</div></div>";
// //   html += R"rawliteral(
// // <!-- Settings modal (single-device config preserved) -->
// // <div id="settingsModal" class="settings-modal">
// //   <div class="settings-content">
// //     <div class="settings-header">
// //       <div class="settings-title" id="settingsTitle">⚙ SETTINGS</div>
// //       <div class="settings-subtitle" id="settingsSubtitle"></div>
// //     </div>
// //     <form id="settingsForm">
// //       <input type="hidden" id="settingsSlaveId">

// //       <!-- Serial Builder (unchanged) -->
// //       <div class="form-group">
// //         <div class="serial-builder">
// //           <div class="serial-row">
// //             <div class="serial-field">
// //               <label class="serial-sublabel">Customer:</label>
// //               <select id="serialCustomer" class="form-select-sm" onchange="updateSerialField()">
// //                 <option value="B">Regular (B)</option>
// //                 <option value="P">Elcozen (P)</option>
// //               </select>
// //             </div>
// //             <div class="serial-field">
// //               <label class="serial-sublabel">Voltage:</label>
// //               <select id="serialVoltage" class="form-select-sm" onchange="updateSerialField()">
// //                 <option value="20">20V</option>
// //                 <option value="45">45V</option>
// //                 <option value="46">46V</option>
// //                 <option value="50">50V</option>
// //                 <option value="80">80V</option>
// //                 <option value="90">90V</option>
// //               </select>
// //             </div>
// //             <div class="serial-field">
// //               <label class="serial-sublabel">Current:</label>
// //               <select id="serialCurrent" class="form-select-sm" onchange="updateSerialField()">
// //                 <option value="08">8A</option>
// //                 <option value="10">10A</option>
// //                 <option value="12">12A</option>
// //                 <option value="15">15A</option>
// //                 <option value="20">20A</option>
// //               </select>
// //             </div>
// //             <div class="serial-field">
// //               <label class="serial-sublabel">User Serial (5 digits):</label>
// //               <input type="text" id="serialUserInput" class="form-input-sm" placeholder="00001" maxlength="5" oninput="updateSerialField()">
// //             </div>
// //           </div>
// //         </div>
// //         <input type="text" id="serialNumber" class="form-input" readonly style="background:#e9ecef;font-family:'Orbitron',monospace;font-size:18px;font-weight:900;color:#06c;letter-spacing:2px;text-align:center">
// //         <button type="button" class="save-serial-btn" onclick="saveSerial()">💾 SAVE SERIAL NUMBER</button>
// //       </div>

// //       <!-- PMSM presets for single device -->
// //       <div class="form-group">
// //         <label class="form-label">PMSM (Single Device)</label>
// //         <div class="toolbar-row" style="gap:8px">
// //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('1', event)"> PMSM 1 HP</button>
// //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('3', event)"> PMSM 3 HP</button>
// //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('5', event)"> PMSM 5 HP</button>
// //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('7.5', event)"> PMSM 7.5 HP</button>
// //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('10', event)"> PMSM 10 HP</button>
// //         </div>
// //       </div>

// //     <hr style="margin:20px 0;border:1px solid #ccc">
// //     <h4 style="text-align:center;color:#06c;margin-bottom:15px">READ PARAMETERS FROM DRIVE</h4>
// //     <div class="params-display-box">
// //       <div class="param-item">
// //         <span class="param-value" id="freqMaxRead">--</span>
// //         <span class="param-unit">Hz</span>
// //       </div>
// //       <div class="param-separator">|</div>
// //       <div class="param-item">
// //         <span class="param-value" id="controlTypeRead">--</span>
// //       </div>
// //       <div class="param-separator">|</div>
// //       <div class="param-item">
// //         <span class="param-value" id="ratedVoltageRead">--</span>
// //         <span class="param-unit">V</span>
// //       </div>
// //     </div>
// //     <button type="button" class="retrieve-btn" onclick="retrieveParams()">📥 RETRIEVE FROM DRIVE</button>
// //     <div class="settings-buttons"><button type="button" class="settings-btn settings-btn-close" onclick="closeSettings()">CLOSE</button></div>
// //     </form></div></div>

// // <script>
// // // Fault names
// // const faultNames={0:"NO Fault",1:"DC UV Fault",2:"DC OV Fault",3:"OC in Run",4:"Inverse OL",5:"Over Temp",6:"Output SC",7:"Earth Fault",8:"Unbalance",9:"EXT 1 FLT",10:"Phase Fail",11:"COMM Fail",12:"SURGE PV",13:"Drive OFF",14:"Motor Stall",15:"Over Speed",16:"EXT 2 FLT",17:"Load DisCntd",18:"DRY RUN!",19:"WATER Level",20:"CONTROL Err",21:"DC LOW",22:"DC HIGH"};
// // let prevFaults={}; let acknowledgedFaults={};

// // // Collapsible toolbar logic
// // function toggleToolbar(id){
// //   const body=document.getElementById(id+'-body'); if(!body) return;
// //   const key='toolbar.'+id;
// //   const collapsed=body.classList.toggle('hidden');
// //   try{ localStorage.setItem(key,collapsed?'collapsed':'expanded'); }catch(e){}
// // }
// // function restoreToolbar(id){
// //   const body=document.getElementById(id+'-body'); if(!body) return;
// //   const key='toolbar.'+id;
// //   let state=null; try{ state=localStorage.getItem(key);}catch(e){}
// //   if(state==='collapsed'){ body.classList.add('hidden'); }
// // }

// // function flashButton(el, cls='btn-flash-ok', ms=1000){
// //   if(!el) return;
// //   el.classList.add(cls);
// //   clearTimeout(el._flashTimer);
// //   el._flashTimer = setTimeout(()=> el.classList.remove(cls), ms);
// // }

// // function sendPMSMPresetSingle(hp, ev){
// //   const id=document.getElementById('settingsSlaveId')?.value;
// //   const motor='MOTOR 1';
// //   const btn = ev?.currentTarget || document.querySelector('.send-motor-btn');
// //   fetch('/sendmotor?id='+id+'&motor='+encodeURIComponent(motor)+'&hp='+encodeURIComponent(hp))
// //     .then(r=>{
// //       if(r.ok){
// //         flashButton(btn,'btn-flash-ok');
// //         alert('✓ PMSM '+hp+' HP sent to drive!');
// //         setTimeout(()=>{ if(typeof retrieveParams==='function') retrieveParams(); },1200);
// //       }else{
// //         flashButton(btn,'btn-flash-err');
// //         alert('✗ Failed to send config');
// //       }
// //     })
// //     .catch(e=>{ flashButton(btn,'btn-flash-err'); alert('Network Error: '+e); });
// // }

// // function getTransformerSerials() {
// //   // Returns an object: { '01': 'TX123', '02': 'TX456', ... }
// //   const out = {};
// //   document.querySelectorAll('.transformer-serial').forEach(input => {
// //     out[input.getAttribute('data-id')] = input.value.trim();
// //   });
// //   return out;
// // }

// // // Serial builder (global)
// // function updateGlobalSerialField(){
// //   const customer=document.getElementById('g_serialCustomer').value;
// //   const voltage=document.getElementById('g_serialVoltage').value;
// //   const current=document.getElementById('g_serialCurrent').value;
// //   const userInput=(document.getElementById('g_serialUserInput').value||'').padStart(5,'0');
// //   const now=new Date(); const month=String(now.getMonth()+1).padStart(2,'0'); const year=String(now.getFullYear()).slice(-2);
// //   const fullSerial=customer+voltage+current+month+year+userInput;
// //   document.getElementById('g_serialNumber').value=fullSerial;
// // }
// // function initGlobalSerial(){ updateGlobalSerialField(); }

// // // Modal serial builder (existing)
// // function updateSerialField(){
// //   const customer=document.getElementById('serialCustomer').value;
// //   const voltage=document.getElementById('serialVoltage').value;
// //   const current=document.getElementById('serialCurrent').value;
// //   const userInput=(document.getElementById('serialUserInput').value||'').padStart(5,'0');
// //   const now=new Date(); const month=String(now.getMonth()+1).padStart(2,'0'); const year=String(now.getFullYear()).slice(-2);
// //   const fullSerial=customer+voltage+current+month+year+userInput;
// //   document.getElementById('serialNumber').value=fullSerial;
// // }
// // function initSerialBuilder(){ updateSerialField(); }

// // // Settings open/close
// // function openSettings(id,serial,motor,hp){
// //   document.getElementById('settingsSlaveId').value=id;
// //   const titleEl=document.getElementById('settingsTitle');
// //   const subEl=document.getElementById('settingsSubtitle');
// //   if(titleEl) titleEl.textContent='⚙ SETTINGS FOR PCB ' + id;
// //   if(subEl) subEl.textContent=(serial && serial.length)?('Drive Serial: ' + serial):'';
// //   document.getElementById('serialUserInput').value='';
// //   // preset UI no longer uses selects; values shown in card
// //   document.getElementById('freqMaxRead').textContent='--';
// //   document.getElementById('controlTypeRead').textContent='--';
// //   document.getElementById('ratedVoltageRead').textContent='--';
// //   document.querySelectorAll('.send-motor-btn').forEach(b=>b.disabled=false);
// //   document.querySelectorAll('.retrieve-btn').forEach(b=>b.disabled=false);
// //   initSerialBuilder();
// //   document.getElementById('settingsModal').classList.add('show');
// // }
// // function closeSettings(){ document.getElementById('settingsModal').classList.remove('show'); }

// // // Fault and stop helpers
// // function acknowledgeFault(id){ acknowledgedFaults[id]=true; const el=document.getElementById('faultAlert-'+id); if(el)el.classList.remove('show'); }
// // function openStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.add('show'); }
// // function closeStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.remove('show'); }
// // function showToast(id,msg,kind='info',duration=2500){
// //   const el=document.getElementById('toast-'+id); if(!el)return;
// //   el.classList.remove('toast-info','toast-ok','toast-warn','toast-error');
// //   if(kind==='ok') el.classList.add('toast-ok'); else if(kind==='warn') el.classList.add('toast-warn');
// //   else if(kind==='error') el.classList.add('toast-error'); else el.classList.add('toast-info');
// //   el.textContent=msg; el.style.display='block';
// //   clearTimeout(el._hideTimer); el._hideTimer=setTimeout(()=>{el.style.display='none';},duration);
// // }

// // function getExcludedIds() {
// //   return Array.from(document.querySelectorAll('.sheet-exclude:checked'))
// //             .map(cb => cb.getAttribute('data-id'));
// // }

// // async function sendSheetThenStopAll(){
// //   try{
// //     // Get current slave/device data from your backend API
// //     const d = await fetch('/data').then(r=>r.json());
// //     // Only include online and non-faulted
// //     const excluded = getExcludedIds();
// //     const xformSerials = getTransformerSerials();
// //     const validIds = (d||[])
// //       .filter(x=>x.online && x.fault==0 && !excluded.includes(String(x.id)))
// //       .map(x=>x.id);

// //     // Send only non-faulted IDs to the bulk sheet+stop API
// //     const r=await fetch('/sheet-then-stop-all-online',{
// //       method:'POST',
// //       headers:{'Content-Type':'application/json'},
// //       body:JSON.stringify({ 
// //         ids: validIds,
// //         transformerSerials: xformSerials
// //        })
// //     });
// //     if(!r.ok){ alert('✗ Sheet+Stop failed ('+r.status+')'); return; }
// //     const res=await r.json();
// //     const sent=(res && res.sentToSheet)?res.sentToSheet.length:0;
// //     const stopped=(res && res.stopped)?res.stopped.length:0;
// //     alert('✓ Sent to sheet, Stopped: '+stopped+' devices');
// //   }catch(e){ alert('Network Error: '+e); }
// // }

// // function instantStop(id){
// //   closeStopOverlay(id);
// //   fetch('/stop?id='+id)
// //     .then(r=>{ if(r.ok){ showToast(id,'Drive stopped','ok',2200); } else { showToast(id,'Stop failed','error',3000); } })
// //     .catch(()=> showToast(id,'Network error','error',3000));
// // }

// // // Serial save (single device)
// //  function saveSerial(){
// //    const id=document.getElementById('settingsSlaveId').value;
// //    const serial=document.getElementById('serialNumber').value;
// //    if(!serial || serial.length<14){ alert('Please complete all serial number fields'); return; }
// //    const userInput=document.getElementById('serialUserInput').value;
// //    if(!userInput || userInput.trim()===''){ alert('Please enter the 5-digit user serial number'); return; }
// //    fetch('/saveserial?id='+id+'&serial='+encodeURIComponent(serial))
// //      .then(r=>{ if(r.ok){ alert('✓ Serial number saved: '+serial); const sn=document.getElementById('serial-'+id); if(sn) sn.textContent=serial; } else { alert('✗ Failed to save serial number'); } })
// //      .catch(e=>{ alert('Network Error: '+e); });
// //  }

// // // Single device PMSM preset (modal)
// // async function sendPMSMPresetAll(hp, ev){
// //   const motor='MOTOR 1';
// //   const btn = ev?.currentTarget;
// //   try{
// //     const r=await fetch('/sendmotor-broadcast',{
// //       method:'POST', headers:{'Content-Type':'application/json'},
// //       body: JSON.stringify({motor, hp, target:'online'})
// //     });
// //     if(!r.ok){ flashButton(btn,'btn-flash-err'); alert('✗ Broadcast failed ('+r.status+')'); return; }
// //     const res=await r.json();
// //     flashButton(btn,'btn-flash-ok');
// //     alert('✓ PMSM '+hp+' HP sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices. Now reading…');
// //     await refreshAllParams((res && res.affectedIds)?res.affectedIds:[]);
// //   }catch(e){
// //     flashButton(btn,'btn-flash-err');
// //     alert('Network Error: '+e);
// //   }
// // }


// // function retrieveParams(){
// //   const id = document.getElementById('settingsSlaveId')?.value;
// //   const retrieveBtn = document.querySelector('.retrieve-btn');
// //   const sendBtn = document.querySelector('.send-motor-btn');

// //   if(retrieveBtn){ retrieveBtn.textContent='⏳ READING...'; retrieveBtn.disabled=true; }
// //   if(sendBtn){ sendBtn.disabled=true; }

// //   fetch('/readparams?id='+id)
// //     .then(r=>r.json())
// //     .then(data=>{
// //       if(data && data.success){
// //         document.getElementById('freqMaxRead').textContent=data.freqMax||'0';
// //         document.getElementById('controlTypeRead').textContent=data.controlType||'0';
// //         document.getElementById('ratedVoltageRead').textContent=data.ratedVoltage||'0';
// //         const fm=document.getElementById('freqmax-'+id);
// //         const rv=document.getElementById('ratedvolt-'+id);
// //         if(fm) fm.textContent=(data.freqMax||'0')+' Hz';
// //         if(rv) rv.textContent=(data.ratedVoltage||'0')+' V';
// //         alert('✓ Data retrieved successfully!');
// //       }else{
// //         alert('Failed: '+((data && (data.error||data.message))||'Unknown'));
// //       }
// //     })
// //     .catch(e=> alert('Network Error: '+e))
// //     .finally(()=>{
// //       if(retrieveBtn){ retrieveBtn.disabled=false; retrieveBtn.textContent='📥 RETRIEVE FROM DRIVE'; }
// //       if(sendBtn){ sendBtn.disabled=false; sendBtn.textContent='📤 SEND MOTOR CONFIG TO DRIVE'; }
// //     });
// // }

// // // PMSM preset for all online (main)
// // async function sendPMSMPresetAll(hp, ev){
// //   const motor='MOTOR 1';
// //   const btn = ev?.currentTarget;
// //   try{
// //     const r=await fetch('/sendmotor-broadcast',{
// //       method:'POST', headers:{'Content-Type':'application/json'},
// //       body: JSON.stringify({motor, hp, target:'online'})
// //     });
// //     if(!r.ok){ flashButton(btn,'btn-flash-err'); alert('✗ Broadcast failed ('+r.status+')'); return; }
// //     const res=await r.json();
// //     flashButton(btn,'btn-flash-ok');
// //     alert('✓ PMSM '+hp+' HP sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices. Now reading…');
// //     await refreshAllParams((res && res.affectedIds)?res.affectedIds:[]);
// //   }catch(e){
// //     flashButton(btn,'btn-flash-err');
// //     alert('Network Error: '+e);
// //   }
// // }


// // // Global actions
// // async function startAllOnline(){
// //   try{
// //     const r=await fetch('/start-all-online',{method:'POST'});
// //     if(!r.ok){ alert('✗ Start-all failed ('+r.status+')'); return; }
// //     const res=await r.json();
// //     alert('✓ Start sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
// //   }catch(e){ alert('Network Error: '+e); }
// // }
// // async function stopAllOnline(){
// //   try{
// //     const r=await fetch('/stop-all-online',{method:'POST'});
// //     if(!r.ok){ alert('✗ Stop-all failed ('+r.status+')'); return; }
// //     const res=await r.json();
// //     alert('✓ Stop sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
// //   }catch(e){ alert('Network Error: '+e); }
// // }


// // async function retrieveAllParamsMain(){
// //   try{
// //     const d=await fetch('/data').then(r=>r.json());
// //     const ids=(d||[]).filter(x=>x.online).map(x=>x.id);
// //     if(!ids.length){ alert('No online devices'); return; }
// //     alert('Reading parameters from '+ids.length+' devices...');
// //     await refreshAllParams(ids);
// //     alert('✓ Parameters updated for all online devices');
// //   }catch(e){ alert('Network Error: '+e); }
// // }

// // // ids: array of slave IDs to read
// // // maxRetries: how many times to retry failed ones (default 2)
// // async function refreshAllParams(ids, maxRetries = 2) {
// //   // If ids not given, build from /data (same as before)
// //   let targetIds = ids;
// //   if (!targetIds || !targetIds.length) {
// //     const d = await fetch('/data').then(r => r.json());
// //     targetIds = (d || []).filter(x => x.online).map(x => x.id);
// //   }

// //   let pending = [...targetIds];
// //   let attempt = 0;

// //   while (pending.length && attempt <= maxRetries) {
// //     const currentBatch = [...pending];
// //     const failed = [];

// //     await Promise.all(currentBatch.map(async id => {
// //       try {
// //         const data = await fetch('/readparams?id=' + id).then(r => r.json());
// //         if (data && data.success) {
// //           const fm = document.getElementById('freqmax-' + id);
// //           const rv = document.getElementById('ratedvolt-' + id);
// //           if (fm) fm.textContent = (data.freqMax || '0') + ' Hz';
// //           if (rv) rv.textContent = (data.ratedVoltage || '0') + ' V';
// //         } else {
// //           failed.push(id); // logical failure => retry
// //         }
// //       } catch (e) {
// //         failed.push(id);   // network/error => retry
// //       }
// //     }));

// //     pending = failed;
// //     attempt++;
// //   }

// //   // If still pending after retries, you can optionally notify:
// //   if (pending.length) {
// //     alert('Some devices could not provide params even after retry: ' + pending.join(', '));
// //   }
// // }

// // // Serial bulk assign
// // async function assignSerialsToOnline(){
// //   const startSerial=document.getElementById('g_serialNumber').value;
// //   if(!startSerial || startSerial.length<14){ alert('Please complete serial fields'); return; }
// //   try{
// //     const r=await fetch('/assign-serials-bulk',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({startSerial, policy:'online'})});
// //     if(!r.ok){ throw new Error('HTTP '+r.status); }
// //     const data=await r.json();
// //     if(data && data.map){
// //       Object.entries(data.map).forEach(([id,serial])=>{
// //         const el=document.getElementById('serial-'+id);
// //         if(el) el.textContent=serial;
// //       });
// //       alert('✓ Serial numbers assigned to '+Object.keys(data.map).length+' devices');
// //     }else{ alert('No devices updated'); }
// //   }catch(e){ alert('Network Error: '+e); }
// // }

// // // Periodic data refresh
// // function updateData(){
// //   fetch('/data').then(r=>r.json()).then(data=>{
// //     (data||[]).forEach(s=>{
// //       const card=document.getElementById('slave-'+s.id);
// //       if(!card)return;
// //       const mt=document.getElementById('motortype-'+s.id);
// //       const mh=document.getElementById('motorhp-'+s.id);
// //       const fm=document.getElementById('freqmax-'+s.id);
// //       const rv=document.getElementById('ratedvolt-'+s.id);
// //       const sn=document.getElementById('serial-'+s.id);
// //       if(mt)mt.textContent=s.motorType||'Not Set';
// //       if(mh)mh.textContent=s.motorHP?(s.motorHP+' HP'):'Not Set';
// //       if(fm)fm.textContent=(s.freqMax && s.freqMax!=='--')?(s.freqMax+' Hz'):'--';
// //       if(rv)rv.textContent=(s.ratedVolt && s.ratedVolt!=='--')?(s.ratedVolt+' V'):'--';
// //       if(sn)sn.textContent=s.DriveSerialNumber||'--';

// //       if(s.online){
// //         card.classList.remove('offline'); card.classList.add('online');
// //         card.classList.remove('fault','running');
// //         const faultAlert=document.getElementById('faultAlert-'+s.id);
// //         const faultCodeEl=document.getElementById('faultCode-'+s.id);
// //         const faultNameEl=document.getElementById('faultName-'+s.id);
// //         if(s.fault>0){
// //           card.classList.add('fault');
// //           if(faultCodeEl)faultCodeEl.textContent=s.fault;
// //           if(faultNameEl)faultNameEl.textContent=(faultNames[s.fault]||'Unknown');
// //           if(!acknowledgedFaults[s.id]&&faultAlert){ faultAlert.classList.add('show'); }
// //           prevFaults[s.id]=s.fault;
// //         }else{
// //           const fa=document.getElementById('faultAlert-'+s.id);
// //           if(fa)fa.classList.remove('show');
// //           acknowledgedFaults[s.id]=false;
// //           if(s.isRunning)card.classList.add('running');
// //           prevFaults[s.id]=0;
// //         }
// //         const f=document.getElementById('freq-'+s.id);
// //         const v=document.getElementById('volt-'+s.id);
// //         const t=document.getElementById('temp-'+s.id);
// //         const c=document.getElementById('curr-'+s.id);
// //         const r=document.getElementById('runtime-'+s.id);
// //         if(f)f.textContent=s.frequency;
// //         if(v)v.textContent=s.voltage;
// //         if(t)t.textContent=s.temperature;
// //         if(c)c.textContent=s.current;
// //         if(r)r.textContent=s.runtime;
// //       }else{
// //         card.classList.remove('online','fault','running'); card.classList.add('offline');
// //       }
// //     });
// //   });
// // }

// // // Initialize
// // restoreToolbar('tb-serial');
// // restoreToolbar('tb-pmsm');
// // initGlobalSerial();

// // let excludedIds = new Set();

// // // Toggle exclude state when clicking near the left badge area
// // document.addEventListener('click', (ev) => {
// //   const card = ev.target.closest('.slave-card');
// //   if (!card) return;

// //   const rect = card.getBoundingClientRect();
// //   const clickX = ev.clientX - rect.left;

// //   // Only treat clicks in the left 50px as "badge click"
// //   if (clickX > 50) return;

// //   const sid = card.getAttribute('data-slave-id');
// //   if (!sid) return;

// //   if (excludedIds.has(sid)) {
// //     excludedIds.delete(sid);
// //     card.classList.remove('excluded');
// //   } else {
// //     excludedIds.add(sid);
// //     card.classList.add('excluded');
// //   }
// // });

// // // Used in sendSheetThenStopAll()
// // function getExcludedIds() {
// //   return Array.from(excludedIds);
// // }

// // setInterval(updateData,600);
// // </script>
// // </body></html>
// // )rawliteral";
// //   return html;
// // }
// // // buildIndexPage() — Full code, conservative layout (no breaking overrides):
// // // - Keeps your original card/pill styles intact
// // // - Adds collapsible toolbars (Serial Builder + PMSM presets/global actions)
// // // - Adds PMSM preset buttons (bulk + single device)
// // // - Adds global actions: Start all, Stop all, Send to sheet + Stop, Retrieve params (all)
// // // - Adds compact inline info row (FMAX, R.VOLT, SERIAL)
// // // - Adds SAFE multi-column grid only on wide screens via #slaveGrid media queries
// // // - Optional Compact view toggle (hides toolbars and info rows)



// // void handleAssignSerialsBulk() {
// //   if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
// //   String body = server.arg("plain");
// //   StaticJsonDocument<512> doc;
// //   if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

// //   String startSerial = doc["startSerial"] | "";
// //   String policy = doc["policy"] | "online";
// //   if (startSerial.length() < 14) { server.send(400, "application/json", "{\"success\":false,\"error\":\"serial_too_short\"}"); return; }

// //   String prefix = startSerial.substring(0, startSerial.length() - 5);
// //   int base = startSerial.substring(startSerial.length() - 5).toInt();

// //   DynamicJsonDocument resp(2048);
// //   JsonObject map = resp.createNestedObject("map");

// //   int i = 0;
// //   for (auto &s : slaves) {
// //     if (policy == "online") {
// //       bool online = (s.rawJson.length() > 0);
// //       if (!online) continue;
// //     }
// //     char buf[6]; snprintf(buf, sizeof(buf), "%05d", base + i);
// //     String serial = prefix + String(buf);

// //     // Update your state
// //     s.serialNumber = serial;
// //     s.DriveSerialNumber = serial;

// //     map[s.id] = serial;
// //     i++;
// //   }
// //   resp["success"] = true;
// //   String out; serializeJson(resp, out);
// //   server.send(200, "application/json", out);
// // }

// // void handleSendMotorBroadcast() {
// //   if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
// //   String body = server.arg("plain");
// //   StaticJsonDocument<512> doc;
// //   if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

// //   String motor = doc["motor"] | "";
// //   String hp    = doc["hp"]    | "";
// //   String target= doc["target"]| "online";

// //   DynamicJsonDocument resp(2048);
// //   JsonArray affected = resp.createNestedArray("affectedIds");

// //   for (auto &s : slaves) {
// //     if (target == "online") {
// //       bool online = (s.rawJson.length() > 0);
// //       if (!online) continue;
// //     }
// //     // Update cached UI state
// //     s.motorType = motor;
// //     s.motorHP   = hp;

// //     // If pushing to slaves over IP/HTTP is required, do it here; otherwise master-only state is enough for UI
// //     // Example: if each slave has IP stored as s.ip:
// //     if (s.ip.length()) {
// //       HTTPClient http;
// //       String url = String("http://") + s.ip + "/setmotor?motor=" + urlEncode(motor) + "&hp=" + hp;
// //       http.begin(url);
// //       http.setTimeout(3000);
// //       http.GET(); // ignore response; we'll verify by readback
// //       http.end();
// //     }
// //     affected.add(s.id);
// //   }
// //   resp["success"] = true;
// //   String out; serializeJson(resp, out);
// //   server.send(200, "application/json", out);
// // }

// // // Utility for URL encoding (if not already present)
// // String urlEncode(const String &s) {
// //   String out;
// //   char c;
// //   char code0, code1, code2;
// //   for (int i = 0; i < (int)s.length(); i++) {
// //     c = s.charAt(i);
// //     if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += c;
// //     else if (c == ' ') out += '+';
// //     else {
// //       code1 = (c & 0xF) + '0';
// //       if ((c & 0xF) > 9) code1 = (c & 0xF) - 10 + 'A';
// //       code0 = (c >> 4) + '0';
// //       if ((c >> 4) > 9) code0 = (c >> 4) - 10 + 'A';
// //       code2 = '\0';
// //       out += '%'; out += code0; out += code1;
// //     }
// //   }
// //   return out;
// // }

// // void handleStartAllOnline() {
// //   DynamicJsonDocument resp(1024);
// //   JsonArray arr = resp.createNestedArray("affectedIds");
// //   for (auto &s : slaves) {
// //     bool online = (s.rawJson.length() > 0);
// //     if (!online) continue;
// //     // Reuse your existing start path:
// //     // If slaves accept master’s HTTP command by id:
// //     // http://<master-ip>/start?id=<id> is local; for direct-to-slave over IP, use s.ip
// //     if (s.ip.length()) {
// //       HTTPClient http;
// //       String url = String("http://") + s.ip + "/start";
// //       http.begin(url);
// //       http.setTimeout(1000);
// //       http.GET();
// //       http.end();
// //       arr.add(s.id);
// //     } else {
// //       // fallback: call internal command by id to your own route
// //       // build a synthetic request if you have a helper; otherwise skip
// //     }
// //   }
// //   resp["success"] = true;
// //   String out; serializeJson(resp, out);
// //   server.send(200, "application/json", out);
// // }

// // void handleStopAllOnline() {
// //   DynamicJsonDocument resp(1024);
// //   JsonArray arr = resp.createNestedArray("affectedIds");
// //   for (auto &s : slaves) {
// //     bool online = (s.rawJson.length() > 0);
// //     if (!online) continue;
// //     if (s.ip.length()) {
// //       HTTPClient http;
// //       String url = String("http://") + s.ip + "/stop";
// //       http.begin(url);
// //       http.setTimeout(1000);
// //       http.GET();
// //       http.end();
// //       arr.add(s.id);
// //     }
// //   }
// //   resp["success"] = true;
// //   String out; serializeJson(resp, out);
// //   server.send(200, "application/json", out);
// // }

// // void handleSheetThenStopAllOnline() {
// //   // Parse JSON body (increase buffer size for serials map)
// //   DynamicJsonDocument req(4096);
// //   deserializeJson(req, server.arg("plain"));
// //   JsonArray ids = req["ids"].as<JsonArray>();
// //   JsonObject transformerSerials = req["transformerSerials"].as<JsonObject>();

// //   // Helper: true if slaveId is in POSTed array
// //   auto is_selected = [&](String slaveId) {
// //     for (JsonVariant v : ids) {
// //       if (String(v.as<const char*>()) == slaveId) return true;
// //     }
// //     return false;
// //   };

// //   DynamicJsonDocument resp(8192);
// //   JsonArray sent = resp.createNestedArray("sentToSheet");
// //   JsonArray stopped = resp.createNestedArray("stopped");

// //   for (auto &s : slaves) {
// //     if (!is_selected(s.id)) continue;  // Only include checked-in client!
// //     bool online = (s.rawJson.length() > 0);
// //     if (!online) continue;

// //     // Get transformer serial for this slave from payload
// //     String t_serial = transformerSerials[s.id] | "";

// //     // Build JSON for sheet logging
// //     StaticJsonDocument<2048> payload;
// //     payload["action"] = "logDriveData";
// //     payload["slaveId"] = s.id;
// //     payload["serialNumber"] = s.DriveSerialNumber;
// //     payload["motorType"] = s.motorType;
// //     payload["motorHP"] = s.motorHP;
// //     payload["freqMax"] = s.freqMax;
// //     payload["ratedVoltage"] = s.ratedVoltage;

// //     if (s.rawJson.length()) {
// //       StaticJsonDocument<1024> doc;
// //       if (!deserializeJson(doc, s.rawJson)) {
// //         JsonObject d = doc["drive_data"];
// //         payload["currentFreq"] = (int)d["Motor_Run_Freq"];
// //         payload["current"] = String((float)d["motor_current"] / 100.0, 2);
// //         payload["voltage"] = String((float)d["DC_volts"] / 10.0, 1);
// //         payload["temperature"] = String((float)d["device_temperature"] / 10.0, 1);
// //         payload["actualHead"] = String((float)d["Actual_Head"] / 10.0, 1);
// //         payload["actualFlow"] = String((float)d["Actual_Flow"] / 10.0, 1);
// //         payload["totalRunHours"] = (int)d["Total_Run_Hours"];
// //         payload["kwh"] = String((float)d["KWH"] / 10.0, 2);
// //         payload["totalFlow"] = (int)d["Total_Flow"];
// //         payload["pvCurrent"] = String((float)d["PV_Current"] / 100.0, 2);
// //         payload["softwareVersion"] = (int)d["Software_version"];
// //         payload["softwareVersion"] = String((float)d["Software_version"] / 100.0, 2);
// //         payload["motorRPM"] = (int)d["Motor_RPM"];
// //         payload["motorVLL"] = String((float)d["motor_vll"] / 10.0, 1);
// //         payload["currentWPhase"] = String((float)d["motor_current_w_ph"] / 100.0, 2);
// //         payload["currentVPhase"] = String((float)d["motor_current_v_ph"] / 100.0, 2);
// //         payload["currentUPhase"] = String((float)d["motor_current_u_ph"] / 100.0, 2);
// //         payload["driveMode"] = (int)d["drive_mode"];
// //         payload["additionalStatus"] = (int)d["Additional_status"];
// //       }
// //     }

// //     payload["transformerSerial"] = t_serial;

// //     unsigned long currentRunTime = s.totalRunTime;
// //     if (s.wasRunning && s.runStartTime > 0) {
// //       currentRunTime += ((millis() / 1000) - s.runStartTime);
// //     }
// //     payload["runTime"] = currentRunTime;

// //     String jsonString; serializeJson(payload, jsonString);

// //     // Send to Google Sheets
// //     if (String(GOOGLE_SHEETS_URL).length() > 10) {
// //       HTTPClient http;
// //       String url = String(GOOGLE_SHEETS_URL) + "?action=logDriveData";
// //       http.begin(url);
// //       http.addHeader("Content-Type","application/json");
// //       http.setTimeout(100);
// //       int code = http.POST(jsonString);
// //       http.end();
// //       if (code >= 200 && code < 300) sent.add(s.id);
// //     }

// //     // Stop device after sending
// //     if (s.ip.length()) {
// //       HTTPClient http2;
// //       String url2 = String("http://") + s.ip + "/stop";
// //       http2.begin(url2);
// //       http2.setTimeout(2000);
// //       http2.GET();
// //       http2.end();
// //       stopped.add(s.id);
// //     }
// //   }

// //   resp["success"] = true;
// //   String out; serializeJson(resp, out);
// //   server.send(200, "application/json", out);
// // }




// // void handleSendToSheet() {
// //   if (!server.hasArg("id")) {
// //     server.send(400, "application/json", "{\"success\":false,\"message\":\"Missing slave ID\"}");
// //     return;
// //   }
  
// //   String sid = server.arg("id");
  
// //   // Serial.println("=============================");
// //   // Serial.println("SEND TO GOOGLE SHEETS");
// //   // Serial.println("=============================");
// //   // Serial.println("Slave ID: " + sid);
  
// //   // Find slave
// //   SlaveData* targetSlave = nullptr;
// //   for (auto &s : slaves) {
// //     if (s.id == sid) {
// //       targetSlave = &s;
// //       break;
// //     }
// //   }
  
// //   if (!targetSlave) {
// //     // Serial.println("✗ Slave not found");
// //     server.send(404, "application/json", "{\"success\":false,\"message\":\"Slave not found\"}");
// //     return;
// //   }
  
// //   // Parse current drive data
// //   StaticJsonDocument<2048> doc;
// //   DeserializationError err = deserializeJson(doc, targetSlave->rawJson);
  
// //   if (err) {
// //     // Serial.println("✗ Failed to parse slave data");
// //     server.send(500, "application/json", "{\"success\":false,\"message\":\"Invalid slave data\"}");
// //     return;
// //   }
  
// //   JsonObject d = doc["drive_data"];
  
// //   // Calculate current runtime including active session
// //   unsigned long currentRunTime = targetSlave->totalRunTime;
// //   if (targetSlave->wasRunning && targetSlave->runStartTime > 0) {
// //     currentRunTime += ((millis() / 1000) - targetSlave->runStartTime);
// //   }
  
// //   // Serial.println("Total Runtime: " + String(targetSlave->totalRunTime) + " seconds");
// //   // Serial.println("Current Runtime (with active): " + String(currentRunTime) + " seconds");
  
// //   // Build JSON payload
// //   StaticJsonDocument<2048> payload;
// //   payload["action"] = "logDriveData";
// //   payload["slaveId"] = targetSlave->id;
// //   payload["serialNumber"] = targetSlave->DriveSerialNumber;
// //   payload["motorType"] = targetSlave->motorType;
// //   payload["motorHP"] = targetSlave->motorHP;
// //   payload["freqMax"] = targetSlave->freqMax;
// //   payload["ratedVoltage"] = targetSlave->ratedVoltage;
// //   payload["currentFreq"] = (int)d["Motor_Run_Freq"];
// //   payload["current"] = String((float)d["motor_current"] / 100.0, 2);
// //   payload["voltage"] = String((float)d["DC_volts"] / 10.0, 1);
// //   payload["temperature"] = String((float)d["device_temperature"] / 10.0, 1);
// //   payload["runTime"] = currentRunTime;  // ← Use calculated runtime instead of stored
// //   payload["actualHead"] = String((float)d["Actual_Head"] / 10.0, 1);
// //   payload["actualFlow"] = String((float)d["Actual_Flow"] / 10.0, 1);
// //   payload["totalRunHours"] = (int)d["Total_Run_Hours"];
// //   payload["kwh"] = String((float)d["KWH"] / 10.0, 2);
// //   payload["totalFlow"] = (int)d["Total_Flow"];
// //   payload["pvCurrent"] = String((float)d["PV_Current"] / 100.0, 2);
// //   payload["softwareVersion"] = (int)d["Software_version"];
// //   payload["motorRPM"] = (int)d["Motor_RPM"];
// //   payload["motorVLL"] = String((float)d["motor_vll"] / 10.0, 1);
// //   payload["currentWPhase"] = String((float)d["motor_current_w_ph"] / 100.0, 2);
// //   payload["currentVPhase"] = String((float)d["motor_current_v_ph"] / 100.0, 2);
// //   payload["currentUPhase"] = String((float)d["motor_current_u_ph"] / 100.0, 2);
// //   payload["driveMode"] = (int)d["drive_mode"];
// //   payload["additionalStatus"] = (int)d["Additional_status"];
  
// //   String jsonString;
// //   serializeJson(payload, jsonString);
  
// //   // Serial.println("Sending to Google Sheets...");
// //   // Serial.println("JSON Payload: " + jsonString);
  
// //   // Send to Google Sheets as POST with JSON body
// //   HTTPClient http;
// //   http.begin(String(GOOGLE_SHEETS_URL) + "?action=logDriveData");
// //   http.addHeader("Content-Type", "application/json");
// //   http.setTimeout(100);
  
// //   int code = http.POST(jsonString);
// //   String response = http.getString();
// //   http.end();
  
// //   Serial.println("Response code: " + String(code));
// //   Serial.println("Response: " + response);
  
// //   if (code == 200 || code == 302) {
// //     // Serial.println("✓ Data sent to Google Sheets successfully");
// //     // Serial.println("=============================");
// //     server.send(200, "application/json", "{\"success\":true,\"message\":\"Data sent successfully\"}");
// //   } else {
// //     // Serial.println("✗ Failed to send to Google Sheets");
// //     // Serial.println("=============================");
// //     server.send(500, "application/json", "{\"success\":false,\"message\":\"Failed to send to Google Sheets\"}");
// //   }
// // }

// // // ========== Build JSON ==========
// // String buildDataJSON() {
// //   String json = "[";
// //   bool first = true;
  
// //   for (auto &s : slaves) {
// //     if (!first) json += ",";
// //     first = false;
    
// //     StaticJsonDocument<2048> doc;
// //     DeserializationError err = deserializeJson(doc, s.rawJson);
// //     bool online = (!err && s.rawJson.length() > 0);
    
// //     json += "{\"id\":\"" + s.id + "\",\"online\":" + String(online ? "true" : "false");
    
// //     // ALWAYS include motor config (even if offline)
// //     json += ",\"motorType\":\"" + getMotorTypeName(s.motorType) + "\"";
// //     json += ",\"motorHP\":\"" + s.motorHP + "\"";
// //     json += ",\"DriveSerialNumber\":\"" + s.DriveSerialNumber + "\"";
// //     json += ",\"freqMax\":\"" + (s.paramsValid ? String(s.freqMax) : "--") + "\"";
// //     json += ",\"ratedVolt\":\"" + (s.paramsValid ? String(s.ratedVoltage) : "--") + "\"";
    
// //     if (online) {
// //       JsonObject d = doc["drive_data"];
// //       int motorFreq = (int)d["Motor_Run_Freq"];
// //       bool isRunning = (motorFreq > 0);
// //       int faultCode = (int)d["fault_state"];
      
// //       unsigned long currentRunTime = s.totalRunTime;
// //       if (s.wasRunning && s.runStartTime > 0) {
// //         currentRunTime += ((millis() / 1000) - s.runStartTime);
// //       }
      
// //       json += ",\"frequency\":" + String(motorFreq);
// //       json += ",\"voltage\":\"" + String((float)d["DC_volts"] / 10.0, 1) + "\"";
// //       json += ",\"temperature\":\"" + String((float)d["device_temperature"] / 10.0, 1) + "\"";
// //       json += ",\"current\":\"" + String((float)d["motor_current"] / 100.0, 2) + "\"";
// //       json += ",\"fault\":" + String(faultCode);
// //       json += ",\"faultName\":\"" + getFaultName(faultCode) + "\"";
// //       json += ",\"isRunning\":" + String(isRunning ? "true" : "false");
// //       json += ",\"runtime\":\"" + formatRunTime(currentRunTime) + "\"";
// //     }
    
// //     json += "}";
// //   }
  
// //   json += "]";
  
// //   // DEBUG: Print the JSON
// //   // Serial.println("=== /data JSON ===");
// //   // Serial.println(json);
  
// //   return json;
// // }

// // // ---------- Setup ----------
// // // void setup() {
// // //   Serial.begin(115200);
// // //   delay(500);
// // //   // Serial.println("\n=== ESP32 MASTER START ===");

// // //   initializeSlaves();

// // //   WiFi.softAP(AP_SSID, AP_PASS);
// // //   Serial.print("AP IP: ");
// // //   Serial.println(WiFi.softAPIP());

// // //   WiFi.mode(WIFI_AP_STA);
// // //   WiFi.setHostname("master");
// // //   WiFi.begin(STA_SSID, STA_PASS);
// // //   Serial.print("Connecting");
// // //   unsigned long start = millis();
// // //   while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
// // //     delay(300);
// // //     Serial.print(".");
// // //   }
// // //   if (WiFi.status() == WL_CONNECTED) {
// // //     Serial.println("\nWiFi OK: " + WiFi.localIP().toString());
// // //     configTime(0, 0, "pool.ntp.org");
// // //   }


// // //   if (MDNS.begin("master")) {
// // //     MDNS.addService("http", "tcp", 80);
// // //     Serial.println("mDNS: http://master.local");
// // //   } else {
// // //     Serial.println("mDNS failed to start");
// // //   }
// // //   server.on("/submit", HTTP_POST, handleSubmit);
// // //   server.on("/", HTTP_GET, []() { 
// // //     // printSlaveStatus();
// // //     server.send(200, "text/html", buildIndexPage()); 
// // //   });
// // //   server.on("/data", HTTP_GET, []() { server.send(200, "application/json", buildDataJSON()); });
// // //   server.on("/settings", HTTP_GET, handleSettings);
// // //   server.on("/sendmotor", HTTP_GET, handleSendMotorConfig);
// // //   server.on("/readparams", HTTP_GET, handleReadMotorParams);
// // //   // server.on("/trigger", HTTP_GET, handleTrigger);
// // //   server.on("/start", HTTP_GET, handleStart);
// // //   server.on("/stop", HTTP_GET, handleStop);
// // //   server.on("/reset", HTTP_GET, handleReset);
// // //   server.on("/saveserial", handleSaveSerial); 
// // //   server.on("/sendtosheet", handleSendToSheet);
// // //   server.on("/assign-serials-bulk", HTTP_POST, handleAssignSerialsBulk);
// // //   server.on("/sendmotor-broadcast", HTTP_POST, handleSendMotorBroadcast);
// // //   server.on("/start-all-online", HTTP_POST, handleStartAllOnline);
// // //   server.on("/stop-all-online", HTTP_POST, handleStopAllOnline);
// // //   server.on("/sheet-then-stop-all-online", HTTP_POST, handleSheetThenStopAllOnline);
  
// // //   server.begin();
// // //   // Serial.println("Server started!");
// // // }

// // void setup() {
// //   Serial.begin(115200);
// //   delay(500);

// //   initializeSlaves();

// //   // FIXED: AP first with MAX 8 CLIENTS (was default 4)
// //   WiFi.mode(WIFI_AP_STA);
// //   WiFi.softAPConfig(IPAddress(192,168,4,1), IPAddress(192,168,4,1), IPAddress(255,255,255,0));
// //   WiFi.softAP(AP_SSID, AP_PASS, 1, 0, 10);  // ← CHANNEL 1, HIDDEN 0, MAX_CLIENTS 8
  
// //   Serial.print("AP IP: ");
// //   Serial.println(WiFi.softAPIP());

// //   // STA connection
// //   WiFi.setHostname("master");
// //   WiFi.begin(STA_SSID, STA_PASS);
// //   Serial.print("Connecting");
// //   unsigned long start = millis();
// //   while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
// //     delay(300);
// //     Serial.print(".");
// //   }
// //   if (WiFi.status() == WL_CONNECTED) {
// //     Serial.println("\nWiFi OK: " + WiFi.localIP().toString());
// //     configTime(0, 0, "pool.ntp.org");
// //   }

// //   if (MDNS.begin("master")) {
// //     MDNS.addService("http", "tcp", 80);
// //     Serial.println("mDNS: http://master.local");
// //   } else {
// //     Serial.println("mDNS failed to start");
// //   }

// //   // All your existing routes
// //   server.on("/submit", HTTP_POST, handleSubmit);
// //   server.on("/", HTTP_GET, []() { server.send(200, "text/html", buildIndexPage()); });
// //   server.on("/data", HTTP_GET, []() { server.send(200, "application/json", buildDataJSON()); });
// //   server.on("/settings", HTTP_GET, handleSettings);
// //   server.on("/sendmotor", HTTP_GET, handleSendMotorConfig);
// //   server.on("/readparams", HTTP_GET, handleReadMotorParams);
// //   server.on("/start", HTTP_GET, handleStart);
// //   server.on("/stop", HTTP_GET, handleStop);
// //   server.on("/reset", HTTP_GET, handleReset);
// //   server.on("/saveserial", handleSaveSerial); 
// //   server.on("/sendtosheet", handleSendToSheet);
// //   server.on("/assign-serials-bulk", HTTP_POST, handleAssignSerialsBulk);
// //   server.on("/sendmotor-broadcast", HTTP_POST, handleSendMotorBroadcast);
// //   server.on("/start-all-online", HTTP_POST, handleStartAllOnline);
// //   server.on("/stop-all-online", HTTP_POST, handleStopAllOnline);
// //   server.on("/sheet-then-stop-all-online", HTTP_POST, handleSheetThenStopAllOnline);
  
// //   server.begin();
// //   Serial.println("Server started! Max 8 slave connections.");
// // }


// // void debugPrintSlots() {
// //   static unsigned long lastPrint = 0;
// //   unsigned long now = millis();
// //   if (now - lastPrint < 1000) return;   // once per second
// //   lastPrint = now;

// //   Serial.println("---- SLOT SNAPSHOT ----");
// //   for (auto &s : slaves) {
// //     StaticJsonDocument<2048> doc;
// //     DeserializationError err = deserializeJson(doc, s.rawJson);
// //     bool online = (!err && s.rawJson.length() > 0);

// //     Serial.print("ID ");
// //     Serial.print(s.id);
// //     Serial.print(" | len=");
// //     Serial.print(s.rawJson.length());
// //     Serial.print(" | parse=");
// //     Serial.print(err.c_str());
// //     Serial.print(" | online=");
// //     Serial.println(online ? "YES" : "NO");
// //   }
// //   Serial.println("-----------------------");
// // }


// // void loop() {
// //   server.handleClient();
// //   debugPrintSlots();
// // }




// // // // ======================================================================================================

// // // #include <dummy.h>
// // // #include <WiFi.h>
// // // #include <WebServer.h>
// // // #include <HTTPClient.h>
// // // #include <ArduinoJson.h>
// // // #include <vector>
// // // #include <ESPmDNS.h>

// // // // --------- USER CONFIG ----------
// // // // const char* STA_SSID = "HEXMOTO_OFFICE2G";
// // // // const char* STA_PASS = "Hexmoto*Finance#1";

// // // const char* STA_SSID = "Hexmoto_EXT_1";
// // // const char* STA_PASS = "HEX@12345678";

// // // const char* AP_SSID  = "MasterAP";                
// // // const char* AP_PASS  = "masterap123";             

// // // // const char* GOOGLE_SHEETS_URL = "";
// // // const char* GOOGLE_SHEETS_URL = "https://script.google.com/macros/s/AKfycbwGfYebBCZoxZOrvvkVCgrW0WTG1WyFQLjJ8R_h39DHdGdpMt8ykG5gGxN3l92l0NwqBA/exec";

// // // WebServer server(80);

// // // // ---------- SLAVE IDS ----------
// // // const int TOTAL_SLAVES = 10;
// // // String SLAVE_IDS[] = {"01", "02", "03", "04", "05", "06", "07", "08", "09", "10"};

// // // // ---------- Fault Names Mapping ----------
// // // String getFaultName(int faultCode) {
// // //   switch(faultCode) {
// // //     case 0: return "NO Fault";
// // //     case 1: return "DC UV Fault";
// // //     case 2: return "DC OV Fault";
// // //     case 3: return "OC in Run";
// // //     case 4: return "Inverse OL";
// // //     case 5: return "Over Temp";
// // //     case 6: return "Output SC";
// // //     case 7: return "Earth Fault";
// // //     case 8: return "Unbalance";
// // //     case 9: return "EXT 1 FLT";
// // //     case 10: return "Phase Fail";
// // //     case 11: return "COMM Fail";
// // //     case 12: return "SURGE PV";
// // //     case 13: return "Drive OFF";
// // //     case 14: return "Motor Stall";
// // //     case 15: return "Over Speed";
// // //     case 16: return "EXT 2 FLT";
// // //     case 17: return "Load DisCntd";
// // //     case 18: return "DRY RUN!";
// // //     case 19: return "WATER Level";
// // //     case 20: return "CONTROL Err";
// // //     case 21: return "DC LOW";
// // //     case 22: return "DC HIGH";
// // //     default: return "Unknown Fault";
// // //   }
// // // }

// // // // ---------- Motor Type Name Mapping ----------
// // // String getMotorTypeName(const String &motorType) {
// // //   if (motorType == "MOTOR 1") return "PMSM";
// // //   if (motorType == "MOTOR 2") return "ACIM";
// // //   if (motorType == "MOTOR 3") return "CHOKE";
// // //   return motorType; // Return as-is if unknown
// // // }

// // // // ---------- Slave Data Structure ----------
// // // struct SlaveData {
// // //   String id;
// // //   String ip;
// // //   String DriveSerialNumber;          // ← Serial number stored here!
// // //   String lastUpdate;
// // //   String rawJson;
// // //   String gs_status;
// // //   unsigned long runStartTime;
// // //   unsigned long totalRunTime;
// // //   bool wasRunning;
// // //   String serialNumber;
// // //   String motorType;
// // //   String motorHP;
// // //   uint16_t freqMax;
// // //   uint16_t controlType;
// // //   uint16_t ratedVoltage;
// // //   bool paramsValid;
// // // };

// // // std::vector<SlaveData> slaves;

// // // // ---------- Initialize All Slaves ----------
// // // void initializeSlaves() {
// // //   for (int i = 0; i < TOTAL_SLAVES; i++) {
// // //     SlaveData s;
// // //     s.id = SLAVE_IDS[i];
// // //     s.ip = "";
// // //     s.lastUpdate = "";
// // //     s.rawJson = "";
// // //     s.gs_status = "N/A";
// // //     s.runStartTime = 0;
// // //     s.totalRunTime = 0;
// // //     s.wasRunning = false;
// // //     s.serialNumber = "";
// // //     s.DriveSerialNumber ="";
// // //     s.motorType = "MOTOR 1";
// // //     s.motorHP = "1";
// // //     s.freqMax = 0;
// // //     s.controlType = 0;
// // //     s.ratedVoltage = 0;
// // //     s.paramsValid = false;
// // //     slaves.push_back(s);
// // //   }
// // //   // Serial.println("Initialized " + String(TOTAL_SLAVES) + " slave placeholders");
// // // }


// // // // ---------- Find or Create Slave ----------
// // // SlaveData* findOrCreateSlave(const String &id, const String &ip = "") {
// // //   for (auto &s : slaves) {
// // //     if (s.id == id) {
// // //       if (ip.length() > 0) s.ip = ip;
// // //       return &s;
// // //     }
// // //   }
// // //   // Serial.println("WARNING: Slave ID '" + id + "' not found in predefined list!");
// // //   return nullptr;
// // // }

// // // // ---------- Debug: Print Slave Status ----------
// // // // void printSlaveStatus() {
// // // //   Serial.println("\n=== SLAVE STATUS ===");
// // // //   for (auto &s : slaves) {
// // // //     Serial.print("Slave ID: " + s.id);
// // // //     Serial.print(" | IP: " + (s.ip.length() > 0 ? s.ip : "None"));
// // // //     Serial.print(" | Last Update: " + (s.lastUpdate.length() > 0 ? s.lastUpdate : "Never"));
// // // //     Serial.print(" | Has Data: " + String(s.rawJson.length() > 0 ? "YES" : "NO"));
// // // //     Serial.println(" | JSON Length: " + String(s.rawJson.length()));
// // // //   }
// // // //   Serial.println("====================\n");
// // // // }

// // // // ---------- Time Utility ----------
// // // String nowISO() {
// // //   time_t t = time(nullptr);
// // //   struct tm *tm = localtime(&t);
// // //   char buf[64];
// // //   if (tm) strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
// // //   else strcpy(buf, "unknown");
// // //   return String(buf);
// // // }

// // // // ---------- Format Run Time (MM:SS) ----------
// // // String formatRunTime(unsigned long seconds) {
// // //   unsigned long minutes = seconds / 60;
// // //   unsigned long secs = seconds % 60;
// // //   char buf[8];
// // //   sprintf(buf, "%02lu:%02lu", minutes, secs);
// // //   return String(buf);
// // // }

// // // // ---------- Flatten JSON ----------
// // // String flattenJSON(const String &input) {
// // //   StaticJsonDocument<2048> inDoc;
// // //   DeserializationError err = deserializeJson(inDoc, input);
// // //   if (err) return input;

// // //   StaticJsonDocument<2048> flat;
// // //   for (JsonPair kv : inDoc.as<JsonObject>()) {
// // //     if (String(kv.key().c_str()) != "drive_data") {
// // //       flat[kv.key()] = kv.value();
// // //     }
// // //   }

// // //   if (inDoc.containsKey("drive_data")) {
// // //     JsonObject data = inDoc["drive_data"].as<JsonObject>();
// // //     for (JsonPair kv : data) {
// // //       flat[kv.key()] = kv.value();
// // //     }
// // //   }

// // //   String output;
// // //   serializeJson(flat, output);
// // //   return output;
// // // }


// // // void handleSaveSerial() {
// // //   if (!server.hasArg("id") || !server.hasArg("serial")) {
// // //     // Serial.println("✗ Missing parameters");
// // //     server.send(400, "text/plain", "Missing parameters");
// // //     return;
// // //   }
  
// // //   String sid = server.arg("id");
// // //   String serial = server.arg("serial");
  
// // //   // Serial.println("=============================");
// // //   // Serial.println("SERIAL NUMBER ASSIGNMENT");
// // //   // Serial.println("=============================");
// // //   // Serial.println("Slave ID: " + sid);
// // //   // Serial.println("Serial Number: " + serial);
// // //   // Serial.println("Format Breakdown:");
// // //   // if (serial.length() >= 14) {
// // //   //   Serial.println("  Customer: " + String(serial.charAt(0)) + " (" + (serial.charAt(0)=='P' ? "Elcozen" : "Regular") + ")");
// // //   //   Serial.println("  Voltage: " + serial.substring(1,3) + "V");
// // //   //   Serial.println("  Current: " + serial.substring(3,5) + "A");
// // //   //   Serial.println("  Month: " + serial.substring(5,7));
// // //   //   Serial.println("  Year: 20" + serial.substring(7,9));
// // //   //   Serial.println("  User Serial: " + serial.substring(9));
// // //   // }
  
// // //   // Store in master
// // //   bool found = false;
// // //   for (auto &s : slaves) {
// // //     if (s.id == sid) {
// // //       s.serialNumber = serial;
// // //       s.DriveSerialNumber = serial;
// // //       // Serial.println("Assined Serial number is : " + s.DriveSerialNumber);
// // //       // Serial.println("✓ Serial number saved successfully in master");
// // //       // Serial.println("=============================");
// // //       found = true;
// // //       break;
// // //     }
// // //   }
  
// // //   if (!found) {
// // //     // Serial.println("✗ Slave not found in list");
// // //     // Serial.println("=============================");
// // //     server.send(404, "text/plain", "Slave not found");
// // //     return;
// // //   }
  
// // //   server.send(200, "text/plain", "Serial number saved");
// // // }

// // // // // ---------- Handle POST from Slave ----------
// // // // void handleSubmit() {
// // // //   if (server.method() != HTTP_POST) {
// // // //     server.send(405, "text/plain", "Method Not Allowed");
// // // //     return;
// // // //   }

// // // //   String body = server.arg("plain");
// // // //   if (body.isEmpty()) {
// // // //     server.send(400, "text/plain", "Empty body");
// // // //     return;
// // // //   }

// // // //   StaticJsonDocument<1024> doc;
// // // //   DeserializationError err = deserializeJson(doc, body);
// // // //   String sid;
  
// // // //   if (!err && doc.containsKey("slave_id")) {
// // // //     sid = String((const char*)doc["slave_id"]);
    
// // // //     if (sid.startsWith("slave-")) {
// // // //       String numPart = sid.substring(6);
// // // //       int num = numPart.toInt();
// // // //       sid = (num < 10) ? "0" + String(num) : String(num);
// // // //     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
// // // //       sid = "0" + sid;
// // // //     }
// // // //   } else {
// // // //     sid = server.client().remoteIP().toString();
// // // //   }

// // // //   // Serial.println("\n=== Received data from Slave: " + sid + " ===");

// // // //   String slaveIP = server.client().remoteIP().toString();
// // // //   SlaveData* rec = findOrCreateSlave(sid, slaveIP);
  
// // // //   if (rec) {
// // // //     rec->lastUpdate = nowISO();
// // // //     rec->rawJson = body;
    
// // // //     if (!err) {
// // // //       JsonObject d = doc["drive_data"];
// // // //       int motorFreq = (int)d["Motor_Run_Freq"];
// // // //       bool isRunning = (motorFreq > 0);
      
// // // //       unsigned long now = millis() / 1000;
      
// // // //       if (isRunning && !rec->wasRunning) {
// // // //         rec->runStartTime = now;
// // // //         rec->wasRunning = true;
// // // //       } else if (!isRunning && rec->wasRunning) {
// // // //         if (rec->runStartTime > 0) {
// // // //           rec->totalRunTime += (now - rec->runStartTime);
// // // //         }
// // // //         rec->wasRunning = false;
// // // //         rec->runStartTime = 0;
// // // //       }
// // // //     }
    
// // // //     // Serial.println("✓ Updated slave " + sid);
// // // //   }

// // // //   String flatJson = flattenJSON(body);

// // // //   String gsStatus = "NOT SENT";
// // // //   if (String(GOOGLE_SHEETS_URL).length() > 10) {
// // // //     HTTPClient http;
// // // //     http.begin(GOOGLE_SHEETS_URL);
// // // //     http.addHeader("Content-Type", "application/json");
// // // //     int httpCode = http.POST(flatJson);
// // // //     if (httpCode > 0) {
// // // //       String payload = http.getString();
// // // //       gsStatus = (httpCode >= 200 && httpCode < 300) ? String("OK ") + String(httpCode) : String("ERR ") + String(httpCode);
// // // //     } else {
// // // //       gsStatus = String("HTTP_FAIL: ") + http.errorToString(httpCode);
// // // //     }
// // // //     http.end();
// // // //   }

// // // //   if (rec) rec->gs_status = gsStatus;

// // // //   StaticJsonDocument<256> resp;
// // // //   resp["status"] = "received";
// // // //   resp["slave"] = sid;
// // // //   String respStr;
// // // //   serializeJson(resp, respStr);
// // // //   server.send(200, "application/json", respStr);
// // // // }

// // // // ---------- Handle POST from Slave ----------
// // // // void handleSubmit() {
// // // //   if (server.method() != HTTP_POST) {
// // // //     server.send(405, "text/plain", "Method Not Allowed");
// // // //     return;
// // // //   }

// // // //   String body = server.arg("plain");
// // // //   if (body.isEmpty()) {
// // // //     server.send(400, "text/plain", "Empty body");
// // // //     return;
// // // //   }

// // // //   // Bigger doc to avoid overflow when 5+ slaves or more fields
// // // //   StaticJsonDocument<2048> doc;
// // // //   DeserializationError err = deserializeJson(doc, body);

// // // //   String sid;

// // // //   if (!err && doc.containsKey("slave_id")) {
// // // //     sid = String((const char*)doc["slave_id"]);

// // // //     // Debug: see what is coming
// // // //     Serial.println("\n=== HANDLE SUBMIT ===");
// // // //       Serial.print("Body: ");
// // // //       Serial.println(body);  
// // // //     // Serial.print("Raw slave_id: ");
// // // //     // Serial.println(sid);

// // // //     // Normalization for forms like "slave-1", "1"
// // // //     if (sid.startsWith("slave-")) {
// // // //       String numPart = sid.substring(6);
// // // //       int num = numPart.toInt();
// // // //       sid = (num < 10) ? "0" + String(num) : String(num);
// // // //     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
// // // //       sid = "0" + sid;
// // // //     }
// // // //   } else {
// // // //     if (err) {
// // // //       Serial.print("JSON ERROR in handleSubmit: ");
// // // //       Serial.println(err.c_str());
// // // //     }
// // // //     sid = server.client().remoteIP().toString();
// // // //   }



// // // //   Serial.print("Normalized SID: ");
// // // //   Serial.println(sid);

// // // //   String slaveIP = server.client().remoteIP().toString();
// // // //   SlaveData* rec = findOrCreateSlave(sid, slaveIP);

// // // //   if (!rec) {
// // // //     Serial.println("WARNING: Slave ID not found in predefined list!");
// // // //   }

// // // //   if (rec) {
// // // //     rec->lastUpdate = nowISO();
// // // //     rec->rawJson = body;

// // // //   Serial.print("Slot ");
// // // //   Serial.print(rec->id);
// // // //   Serial.print(" rawJson len = ");
// // // //   Serial.println(rec->rawJson.length());

// // // //     if (!err) {
// // // //       JsonObject d = doc["drive_data"];
// // // //       int motorFreq = (int)d["Motor_Run_Freq"];
// // // //       bool isRunning = (motorFreq > 0);

// // // //       unsigned long now = millis() / 1000;

// // // //       if (isRunning && !rec->wasRunning) {
// // // //         rec->runStartTime = now;
// // // //         rec->wasRunning = true;
// // // //       } else if (!isRunning && rec->wasRunning) {
// // // //         if (rec->runStartTime > 0) {
// // // //           rec->totalRunTime += (now - rec->runStartTime);
// // // //         }
// // // //         rec->wasRunning = false;
// // // //         rec->runStartTime = 0;
// // // //       }
// // // //     }

// // // //     Serial.println("✓ Updated slave " + sid);
// // // //   }

// // // //   // --------- IMPORTANT CHANGE ----------
// // // //   // Remove per-submit Google Sheets POST to avoid blocking other slaves.
// // // //   // All sheet logging should be done from your explicit "Send to Sheet"
// // // //   // or "/sheet-then-stop-all-online" endpoint using stored rec->rawJson.

// // // //   String gsStatus = "NOT SENT";
// // // //   if (rec) rec->gs_status = gsStatus;
// // // //   // -------------------------------------

// // // //   StaticJsonDocument<512> resp;
// // // //   resp["status"] = "received";
// // // //   resp["slave"] = sid;
// // // //   String respStr;
// // // //   serializeJson(resp, respStr);
// // // //   server.send(200, "application/json", respStr);
// // // // }

// // // // ---------- Handle POST from Slave ----------
// // // void handleSubmit() {
// // //   if (server.method() != HTTP_POST) {
// // //     server.send(405, "text/plain", "Method Not Allowed");
// // //     return;
// // //   }

// // //   String body = server.arg("plain");
// // //   if (body.isEmpty()) {
// // //     server.send(400, "text/plain", "Empty body");
// // //     return;
// // //   }

// // //   Serial.println("\n=== HANDLE SUBMIT ===");
// // //   Serial.print("Body: ");
// // //   Serial.println(body);

// // //   // Bigger doc to avoid overflow when many fields
// // //   StaticJsonDocument<2048> doc;
// // //   DeserializationError err = deserializeJson(doc, body);

// // //   String sid;

// // //   if (!err && doc.containsKey("slave_id")) {
// // //     sid = String((const char*)doc["slave_id"]);

// // //     Serial.print("Raw slave_id: ");
// // //     Serial.println(sid);

// // //     // Normalize forms like "slave-1" or "1" to "01"
// // //     if (sid.startsWith("slave-")) {
// // //       String numPart = sid.substring(6);
// // //       int num = numPart.toInt();
// // //       sid = (num < 10) ? "0" + String(num) : String(num);
// // //     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
// // //       sid = "0" + sid;
// // //     }
// // //   } else {
// // //     if (err) {
// // //       Serial.print("JSON ERROR in handleSubmit: ");
// // //       Serial.println(err.c_str());
// // //     }
// // //     sid = server.client().remoteIP().toString();
// // //   }

// // //   Serial.print("Normalized SID: ");
// // //   Serial.println(sid);

// // //   String slaveIP = server.client().remoteIP().toString();
// // //   SlaveData* rec = findOrCreateSlave(sid, slaveIP);

// // //   if (!rec) {
// // //     Serial.println("WARNING: Slave ID not found in predefined list!");
// // //   }

// // //   if (rec) {
// // //     rec->lastUpdate = nowISO();
// // //     rec->rawJson = body;

// // //     Serial.print("Slot ");
// // //     Serial.print(rec->id);
// // //     Serial.print(" rawJson len = ");
// // //     Serial.println(rec->rawJson.length());

// // //     if (!err) {
// // //       JsonObject d = doc["drive_data"];
// // //       int motorFreq = (int)d["Motor_Run_Freq"];
// // //       bool isRunning = (motorFreq > 0);

// // //       unsigned long now = millis() / 1000;

// // //       if (isRunning && !rec->wasRunning) {
// // //         rec->runStartTime = now;
// // //         rec->wasRunning = true;
// // //       } else if (!isRunning && rec->wasRunning) {
// // //         if (rec->runStartTime > 0) {
// // //           rec->totalRunTime += (now - rec->runStartTime);
// // //         }
// // //         rec->wasRunning = false;
// // //         rec->runStartTime = 0;
// // //       }
// // //     }

// // //     Serial.println("✓ Updated slave " + sid);
// // //   }

// // //   // No per-submit Google Sheets call here; sheet logging is done elsewhere.
// // //   String gsStatus = "NOT SENT";
// // //   if (rec) rec->gs_status = gsStatus;

// // //   StaticJsonDocument<256> resp;
// // //   resp["status"] = "received";
// // //   resp["slave"] = sid;
// // //   String respStr;
// // //   serializeJson(resp, respStr);
// // //   server.send(200, "application/json", respStr);
// // // }


// // // // ---------- Handle Settings Update ----------
// // // void handleSettings() {
// // //   if (!server.hasArg("id") || !server.hasArg("serial") || !server.hasArg("motor") || !server.hasArg("hp")) {
// // //     server.send(400, "text/plain", "Missing parameters");
// // //     return;
// // //   }
  
// // //   String sid = server.arg("id");
// // //   String serial = server.arg("serial");
// // //   String motor = server.arg("motor");
// // //   String hp = server.arg("hp");
  
// // //   for (auto &s : slaves) {
// // //     if (s.id == sid) {
// // //       s.serialNumber = serial;
// // //       s.motorType = motor;
// // //       s.motorHP = hp;
// // //       // Serial.println("Settings updated for " + sid);
// // //       server.send(200, "text/plain", "OK");
// // //       return;
// // //     }
// // //   }
// // //   server.send(404, "text/plain", "Not found");
// // // }

// // // void handleSendMotorConfig() {
// // //   if (!server.hasArg("id") || !server.hasArg("motor") || !server.hasArg("hp")) {
// // //     server.send(400, "text/plain", "Missing parameters");
// // //     return;
// // //   }
  
// // //   String sid = server.arg("id");
// // //   String motor = server.arg("motor");
// // //   String hp = server.arg("hp");
  
// // //   // Serial.println("\n=== Send Motor Config ===");
// // //   // Serial.println("Slave ID: " + sid);
  
// // //   String slaveIP = "";
// // //   for (auto &s : slaves) {
// // //     if (s.id == sid && s.ip.length() > 0) {
// // //       slaveIP = s.ip;
// // //       s.motorType = motor;
// // //       s.motorHP = hp;
// // //       Serial.println("Found slave IP: " + slaveIP);
// // //       break;
// // //     }
// // //   }
  
// // //   if (slaveIP.length() == 0) {
// // //     Serial.println("ERROR: Slave not found or offline");
// // //     server.send(404, "text/plain", "Slave offline or not found");
// // //     return;
// // //   }
  
// // //   HTTPClient http;
// // //   String url = "http://" + slaveIP + "/setmotor?motor=" + encodeURIComponent(motor) + "&hp=" + hp;
// // //   // Serial.println("Sending to: " + url);
  
// // //   http.begin(url);
// // //   http.setTimeout(5000);
  
// // //   // Serial.println("Waiting for response...");
// // //   int code = http.GET();
// // //   // Serial.println("HTTP Code: " + String(code));
  
// // //   String response = "";
// // //   if (code > 0) {
// // //     response = http.getString();
// // //     // Serial.println("Response: " + response);
// // //   } else {
// // //     // Serial.println("HTTP Error: " + http.errorToString(code));
// // //     return;
// // //   }
  
// // //   http.end();
  
// // //   if (code == 200) {
// // //     server.send(200, "text/plain", "response");
// // //   } else {
// // //     server.send(500, "text/plain", "Failed: HTTP " + String(code) + " - " + http.errorToString(code));
// // //   }
// // // }


// // // // Helper function to URL encode
// // // String encodeURIComponent(String str) {
// // //   String encoded = "";
// // //   char c;
// // //   for (int i = 0; i < str.length(); i++) {
// // //     c = str.charAt(i);
// // //     if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
// // //       encoded += c;
// // //     } else if (c == ' ') {
// // //       encoded += "%20";
// // //     } else {
// // //       char buf[4];
// // //       sprintf(buf, "%%%02X", c);
// // //       encoded += buf;
// // //     }
// // //   }
// // //   return encoded;
// // // }

// // // // ---------- Handle Read Motor Params from Slave ----------
// // // void handleReadMotorParams() {
// // //   if (!server.hasArg("id")) {
// // //     server.send(400, "application/json", "{\"error\":\"Missing id\"}");
// // //     return;
// // //   }
  
// // //   String sid = server.arg("id");
  
// // //   String slaveIP = "";
// // //   SlaveData* slaveData = nullptr;
  
// // //   for (auto &s : slaves) {
// // //     if (s.id == sid && s.ip.length() > 0) {
// // //       slaveIP = s.ip;
// // //       slaveData = &s;
// // //       break;
// // //     }
// // //   }
  
// // //   if (slaveIP.length() == 0) {
// // //     server.send(404, "application/json", "{\"error\":\"Slave offline\"}");
// // //     return;
// // //   }
  
// // //   HTTPClient http;
// // //   String url = "http://" + slaveIP + "/getparams";
// // //   // Serial.println("Reading motor params from: " + url);
// // //   http.begin(url);
// // //   // http.setTimeout(3000);
// // //   http.setTimeout(3000);
// // //   int code = http.GET();
// // //   String response = http.getString();
// // //   http.end();
  
// // //   // Serial.println("Response code: " + String(code));
// // //   // Serial.println("Response body: " + response);
  
// // //   if (code == 200 && slaveData) {
// // //     // Parse and store the parameters
// // //     StaticJsonDocument<1024> doc;
// // //     DeserializationError err = deserializeJson(doc, response);
    
// // //     if (!err && doc.containsKey("success") && doc["success"]) {
// // //       slaveData->freqMax = doc["freqMax"] | 0;
// // //       slaveData->controlType = doc["controlType"] | 0;
// // //       slaveData->ratedVoltage = doc["ratedVoltage"] | 0;
// // //       slaveData->paramsValid = true;
      
// // //       // Serial.println("✓ STORED PARAMS for " + sid + ":");
// // //       // Serial.println("  freqMax: " + String(slaveData->freqMax));
// // //       // Serial.println("  controlType: " + String(slaveData->controlType));
// // //       // Serial.println("  ratedVoltage: " + String(slaveData->ratedVoltage));
// // //       // Serial.println("  paramsValid: TRUE");
// // //     } else {
// // //       // Serial.println("✗ Failed to parse JSON or success=false");
// // //       return;
// // //     }
    
// // //     server.send(200, "application/json", response);
// // //   } else {
// // //     // Serial.println("✗ HTTP request failed");
// // //     server.send(500, "application/json", "{\"error\":\"Failed to read\"}");
// // //   }
// // // }


// // // // ---------- Send Command to Slave ----------
// // // void handleCommand(const String &cmd) {
// // //   if (!server.hasArg("id")) {
// // //     server.send(400, "text/plain", "Missing ID");
// // //     return;
// // //   }
// // //   String sid = server.arg("id");

// // //   for (auto &s : slaves) {
// // //     if (s.id == sid && s.ip.length() > 0) {
// // //       HTTPClient http;
// // //       String url = "http://" + s.ip + "/" + cmd;
// // //       http.begin(url);
// // //       int code = http.GET();
// // //       http.end();
// // //       server.send(200, "text/plain", "OK");
// // //       return;
// // //     }
// // //   }
// // //   server.send(404, "text/plain", "Not found");
// // // }

// // // // void handleTrigger() { handleCommand("trigger"); }
// // // void handleStart()   { handleCommand("start"); }
// // // void handleStop()    { handleCommand("stop"); }

// // // void handleReset() {
// // //   if (!server.hasArg("id")) {
// // //     server.send(400, "text/plain", "Missing id");
// // //     return;
// // //   }

// // //   String sid = server.arg("id");
// // //   // Serial.println("=== RESET RUNTIME ===");
// // //   // Serial.println("Slave ID: " + sid);

// // //   // Find slave and reset runtime
// // //   bool found = false;
// // //   for (auto &s : slaves) {
// // //     if (s.id == sid) {
// // //       // Reset runtime counters
// // //       s.totalRunTime = 0;
// // //       s.runStartTime = 0;
// // //       s.wasRunning = false;
// // //       // Serial.println("✓ Runtime reset to 00:00 for slave " + sid);
// // //       found = true;
// // //       break;
// // //     }
// // //   }

// // //   if (found) {
// // //     server.send(200, "text/plain", "Runtime reset");
// // //   } else {
// // //     // Serial.println("✗ Slave not found");
// // //     server.send(404, "text/plain", "Slave not found");
// // //   }
  
// // //   // Serial.println("=============================");
// // // }

// // // String buildIndexPage() {
// // //   String html = "<!doctype html><html><head><meta charset='utf-8'><title>ESP32 Master</title>";
// // //   html += R"rawliteral(
// // // <style>
// // // @import url('https://fonts.googleapis.com/css2?family=Rajdhani:wght@500;700&display=swap');


// // // :root{
// // //   --panel-bg:#7fa9b8; --display-bg:#000080; --led-color:#ffff00; --led-glow:#ff4400;
// // //   --label-bg:rgba(255,255,255,0.85); --label-text:#000080; --card-bg:#a8c5d1;
// // //   --border-metal:#2c3e50; --fault-color:#ff0000
// // // }

// // // body{font-family:'Segoe UI',Arial,sans-serif;background:linear-gradient(135deg,#6b8e9f 0%,#7fa9b8 100%);margin:0;padding:20px;display:flex;flex-direction:column;align-items:center;min-height:100vh}
// // // .panel{width:95%;max-width:1400px}
// // // h1{text-align:center;color:#1a3a4a;text-shadow:2px 2px 4px rgba(0,0,0,0.2);font-size:28px;margin-bottom:12px}

// // // /* Collapsible toolbars */
// // // .toolbar-wrap{
// // //   width:100%; box-sizing:border-box; margin:8px 0 12px 0;
// // //   border:3px solid #06c; border-radius:12px; overflow:hidden;
// // //   background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);
// // //   box-shadow:0 6px 22px rgba(0,102,204,0.18)
// // // }
// // // .toolbar-head{ display:flex; align-items:center; justify-content:space-between; padding:8px 12px; background:#e9f2ff; border-bottom:1px solid #cfe3ff }
// // // .toolbar-title{ font-weight:900; color:#06c; margin:0 }
// // // .toolbar-toggle{
// // //   background:#06c; color:#fff; border:none; border-radius:6px;
// // //   font-size:12px; font-weight:800; cursor:pointer; padding:6px 10px
// // // }
// // // .toolbar-body{ padding:12px 14px }
// // // .toolbar-body.hidden{ display:none }

// // // /* Toolbar content elements */
// // // .toolbar-row{display:flex;gap:10px;flex-wrap:wrap;align-items:flex-end}
// // // .tfield{display:flex;flex-direction:column;gap:4px}
// // // .tlabel{font-size:13px;font-weight:900;color:#495057;text-transform:uppercase;letter-spacing: 0.06em;}
// // // .tselect,.tinput{padding:6px 8px;border:2px solid #ced4da;border-radius:6px;font-size:13px;min-width:100px}
// // // .tgenerated{
// // //   background:#e9ecef; font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif;font-size:26px;font-weight:900;color:#06c;
// // //   letter-spacing:2px;text-align:center;border:2px solid #ced4da;border-radius:8px;padding:8px 10px;min-width:260px
// // // }
// // // .tbtn{padding: 8px 12px;border:none;border-radius:8px;font-size:12px;font-weight:900;color:#fff;cursor:pointer;letter-spacing: 0.04em}
// // // .tbtn-assign{background:#28a745}
// // // .tbtn-motor{background:#ff8c00}

// // // /* Grid and Cards */
// // // .grid{display:block;padding:8px 10px}
// // // .slave-card{
// // //   position:relative;width:100%;margin:14px 0;border:2px solid var(--border-metal);border-radius:8px;
// // //   background:linear-gradient(180deg, rgba(168,197,209,0.55) 0%, rgba(168,197,209,0.35) 100%);
// // //   padding:18px 18px 18px 82px; box-sizing:border-box;
// // //   box-shadow: inset 0 1px 0 rgba(255,255,255,0.35), 0 2px 8px rgba(0,0,0,0.08)
// // // }
// // // .slave-card::before{
// // //   content: attr(data-slave-id); position:absolute; left:18px; top:14px;
// // //   width:36px;height:20px;border:2px solid var(--border-metal);border-radius:4px;
// // //   display:flex;align-items:center;justify-content:center;font-weight:700;font-size:11px;color:#1a3a4a;background:#fff
// // // }

// // // /* When excluded, show wrong mark instead of ID */
// // // .slave-card.excluded::before {
// // //   content: "✖";          /* or "X" or "❌" */
// // //   background: #ffdddd;
// // //   color: #a22;
// // // }
// // // .row-inner{border:2px solid var(--border-metal); border-radius:10px;background:#eaf3ff; padding:10px 12px;box-shadow: inset 0 1px 0 rgba(255,255,255,0.6)}

// // // /* Single-line metrics */
// // // .meter-strip{
// // //   background:linear-gradient(180deg,#000080 0%, #001b8a 100%);
// // //   border:2px solid var(--border-metal); border-radius:10px;
// // //   padding:6px 8px; display:flex; align-items:center; gap:8px; flex-wrap:nowrap; justify-content:space-between;
// // //   box-shadow: inset 0 0 12px rgba(0,0,0,0.45); margin-bottom:10px
// // // }
// // // .meter-pill{
// // //   background:linear-gradient(180deg,#0013c0 0%, #00108f 100%);
// // //   border:2px solid var(--border-metal); border-radius:8px;
// // //   padding:6px 8px; flex: 1 1 0; min-width: 0; max-width: 20%; color:#fff;
// // //   display:flex; flex-direction:column; align-items:center; box-shadow: inset 0 0 10px rgba(0,0,0,0.35)
// // // }
// // // .pill-title{ font-size:10px; font-weight:900; text-transform:uppercase; letter-spacing:0.5px }
// // // .pill-row{ display:flex; gap:4px; align-items:baseline; margin-top:1px }
// // // .pill-val{
// // //   font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif; font-size:26px; font-weight:700; color:var(--led-color); letter-spacing: 0.04em; line-height: 1;
// // //   text-shadow:none, 0 0 1px #fff3
// // // }
// // // .pill-unit{ font-size:16px; font-weight:900; opacity:0.9 }

// // // /* Info + buttons */
// // // .row-info{ display:grid; grid-template-columns:1.2fr 1fr; gap:14px; align-items:start }
// // // .info-grid{ display:grid; grid-template-columns:1fr 1fr; gap:8px }

// // // /* Compact inline meta row */
// // // .info-inline{
// // //   background:rgba(255,255,255,0.6);
// // //   border:1px solid #b8c6d0;
// // //   border-radius:6px;
// // //   padding:6px 8px;
// // //   display:flex;
// // //   align-items:center;
// // //   gap:10px;
// // //   font-size:12px;
// // //   font-weight:700;
// // //   color:#1a3a4a;
// // // }
// // // .info-inline .meta{ display:flex; align-items:baseline; gap:6px; white-space:nowrap }
// // // .info-inline .sep{ opacity:0.6 }

// // // /* Micro buttons */
// // // .micro-buttons{ display:flex; gap:8px; flex-wrap:wrap; justify-content:flex-end }
// // // .micro{
// // //   padding:6px 10px; font-size:11px; font-weight:900; border-radius:6px; border:2px solid var(--border-metal);
// // //   color:#fff; cursor:pointer; box-shadow: inset 0 1px 0 rgba(255,255,255,0.25), 0 2px 6px rgba(0,0,0,0.15)
// // // }
// // // .micro-start{ background:#28a745 } .micro-stop{ background:#ff8c00 } .micro-reset{ background:#06c } .micro-settings{ background:#6c757d }
// // // .micro:hover{ transform:translateY(-1px) } .micro:active{ transform:translateY(1px) }

// // // /* Overlays, toasts, state */
// // // .fault-overlay,.stop-overlay{
// // //   position:absolute; z-index:110; left:0; right:0; top:0; bottom:0; border-radius:10px;   padding:12px; border-radius:10px;
// // //   display:none;
// // //   overflow:auto;           /* scroll if content is taller than card */
// // // }
// // // .fault-overlay{ background:linear-gradient(135deg,#ff5555 0%,#ff0000 100%); border:3px solid #8b0000; display:none; overflow:auto; box-shadow:0 8px 25px rgba(255,0,0,0.6) }
// // // .fault-overlay.show{display:flex;flex-direction:column;align-items:center;justify-content:center}
// // // .fault-header{text-align:center;margin-bottom:10px} .fault-icon{font-size:40px;margin-bottom:8px}
// // // .fault-title{font-size:18px;font-weight:bold;color:#fff;text-transform:uppercase;text-shadow:2px 2px 4px rgba(0,0,0,0.3)}
// // // .fault-details{background:rgba(255,255,255,0.95);border-radius:8px;padding:12px;margin:10px 0;width:100%;max-width:520px}
// // // .fault-info{display:flex;justify-content:space-between;margin:8px 0;font-size:14px}
// // // .fault-label{font-weight:bold;color:#333} .fault-value{color:#f00;font-weight:900;font-size:16px}
// // // .fault-ack-btn{width:100%;max-width:520px;padding:10px;background:#fff;color:#f00;border:3px solid #f00;border-radius:8px;font-weight:bold;font-size:14px;cursor:pointer;margin-top:10px;text-transform:uppercase}

// // // .stop-overlay{ background:rgba(0,0,0,0.55); backdrop-filter:blur(2px); border:2px solid #ff8c00; display:none; align-items:center; justify-content:center }
// // // .stop-overlay.show{ display:flex }
// // // .stop-overlay-content{
// // //   background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%); border:4px solid #ff8c00; border-radius:12px;
// // //   padding:14px; width:100%; max-width:520px; box-shadow:0 10px 40px rgba(255,140,0,0.35)
// // // }
// // // .stop-overlay-title{ text-align:center; font-size:18px; font-weight:900; color:#ff8c00; margin-bottom:8px; text-transform:uppercase }
// // // .stop-overlay-message{ text-align:center; font-size:13px; color:#333; margin-bottom:12px }
// // // .stop-overlay-buttons{ display:flex; flex-direction:column; gap:8px }
// // // .stop-overlay-btn{ width:100%; padding:10px; border:none; border-radius:8px; font-size:13px; font-weight:bold; cursor:pointer; text-transform:uppercase }
// // // .stop-overlay-btn-sheet{ background:#28a745; color:#fff } .stop-overlay-btn-stop{ background:#ff8c00; color:#fff } .stop-overlay-btn-cancel{ background:#6c757d; color:#fff }

// // // .inline-toast{
// // //   position:absolute; z-index:120; left:90px; right:26px; top:8px;
// // //   padding:8px 10px; border-radius:8px; display:none; text-align:center;
// // //   border:2px solid transparent; font-weight:700; font-size:12px
// // // }
// // // .toast-info{background:#d1ecf1;color:#0c5460;border-color:#bee5eb}
// // // .toast-ok{background:#d4edda;color:#155724;border-color:#c3e6cb}
// // // .toast-warn{background:#fff3cd;color:#856404;border-color:#ffeeba}
// // // .toast-error{background:#f8d7da;color:#721c24;border-color:#f5c6cb}

// // // .slave-card.online{ border-color:#ffcc00 } .slave-card.running{ border-color:#0c4 } .slave-card.offline{ border-color:#c44 }
// // // .offline-msg{ text-align:center; font-weight:bold; color:#900; font-size:16px; padding:12px; background:rgba(255,200,200,0.5); border-radius:8px }

// // // /* Settings modal (unchanged structure) */
// // // .settings-modal{display:none;position:fixed;z-index:2000;left:0;top:0;width:100%;height:100%;background:rgba(0,0,0,0.7);animation:fadeIn 0.3s;overflow-y:auto}
// // // .settings-modal.show{display:flex;align-items:center;justify-content:center}
// // // @keyframes fadeIn{from{opacity:0}to{opacity:1}}
// // // .settings-content{background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);border:4px solid #06c;border-radius:15px;padding:30px;max-width:600px;width:90%;max-height:90vh;overflow-y:auto;box-shadow:0 10px 50px rgba(0,102,204,0.5)}
// // // .settings-header{text-align:center;margin-bottom:20px}
// // // .settings-title{font-size:28px;font-weight:900;color:#06c;margin:6px 0;text-transform:uppercase}
// // // .settings-subtitle{font-size:18px;font-weight:700;color:#333;margin-bottom:6px}
// // // .form-group{margin-bottom:20px}
// // // .form-row{display:flex;gap:15px;margin-bottom:20px}
// // // .form-group-half{flex:1}
// // // .form-label{display:block;font-weight:bold;color:#333;margin-bottom:8px;font-size:14px}
// // // .form-input,.form-select{width:100%;padding:10px;border:2px solid #ccc;border-radius:6px;font-size:14px;box-sizing:border-box}
// // // .serial-builder{background:#f8f9fa;border:2px solid #dee2e6;border-radius:8px;padding:15px;margin:10px 0}
// // // .serial-row{display:flex;gap:10px;margin-bottom:10px}
// // // .serial-field{flex:1;display:flex;flex-direction:column}
// // // .serial-sublabel{font-size:11px;font-weight:bold;color:#495057;margin-bottom:4px;text-transform:uppercase}
// // // .form-select-sm,.form-input-sm{width:100%;padding:6px;border:1px solid #ced4da;border-radius:4px;font-size:13px}
// // // .save-serial-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
// // // .send-motor-btn{width:100%;padding:12px;background:#ff8c00;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;margin:20px 0}
// // // .retrieve-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
// // // .params-display-box{display:flex;align-items:center;justify-content:space-between;background:linear-gradient(135deg,#f8f9fa 0%, #e9ecef 100%);border:2px solid #06c;border-radius:10px;padding:15px 20px;margin:15px 0;box-shadow:0 4px 12px rgba(0, 102, 204, 0.15)}
// // // .param-item{display:flex;align-items:baseline;gap:6px;flex:1;justify-content:center}
// // // .param-label{font-size:12px;font-weight:bold;color:#495057;text-transform:uppercase}
// // // .param-value{font-family:'Orbitron', monospace;font-size:22px;font-weight:900;color:#06c;min-width:50px;text-align:center}
// // // .param-unit{font-size:14px;font-weight:bold;color:#6c757d}
// // // .param-separator{font-size:24px;color:#dee2e6;font-weight:300;padding:0 10px}
// // // .settings-buttons{display:flex;gap:10px;margin-top:10px}
// // // .settings-btn{flex:1;padding:12px;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;background:#6c757d;color:#fff}


// // // /* Base transition for smooth color changes */
// // // .tbtn, .micro, .stop-overlay-btn, .save-serial-btn, .send-motor-btn, .retrieve-btn{
// // //   transition: background-color 160ms ease, transform 80ms ease, box-shadow 160ms ease;
// // // }

// // // /* Hover and active (press) feedback */
// // // .tbtn:hover, .micro:hover, .stop-overlay-btn:hover, .save-serial-btn:hover, .send-motor-btn:hover, .retrieve-btn:hover{
// // //   filter: brightness(1.25);
// // //   box-shadow: 0 2px 8px rgba(0,0,0,0.18);
// // // }
// // // .tbtn:active, .micro:active, .stop-overlay-btn:active, .save-serial-btn:active, .send-motor-btn:active, .retrieve-btn:active{
// // //   transform: translateY(1px);
// // //   filter: brightness(0.95);
// // // }

// // // /* Disabled state clarity */
// // // .tbtn:disabled, .micro:disabled, .stop-overlay-btn:disabled, .save-serial-btn:disabled, .send-motor-btn:disabled, .retrieve-btn:disabled{
// // //   opacity: 0.55;
// // //   cursor: not-allowed;
// // //   box-shadow: none;
// // // }

// // // .transformer-serial-bar {
// // //   margin-top: 4px;
// // // }

// // // .transformer-serial {
// // //   width: 170px;
// // //   font-size: 13px;
// // //   padding: 6px 10px;
// // //   border-radius: 999px;
// // //   border: 2px solid rgba(255,255,255,0.9);
// // //   background: rgba(255,255,255,0.15);
// // //   color: #013a63;
// // //   outline: none;
// // //   box-shadow: 0 2px 4px rgba(0,0,0,0.25);
// // //   transition: border-color 120ms ease, box-shadow 120ms ease, background 120ms ease;
// // // }

// // // .transformer-serial::placeholder {
// // //   color: rgba(1,42,74,0.65);
// // //   font-style: italic;
// // // }

// // // .transformer-serial:focus {
// // //   border-color: #06c;
// // //   background: rgba(255,255,255,0.9);
// // //   box-shadow: 0 0 0 2px rgba(0,102,204,0.25);
// // // }


// // // /* One-second flash utility colors */
// // // .btn-flash-ok{ background-color:#28a745 !important; }   /* green flash */ 
// // // .btn-flash-warn{ background-color:#ff8c00 !important; } /* orange flash */
// // // .btn-flash-err{ background-color:#dc3545 !important; }  /* red flash */

// // // .tbtn[onclick*="appendToLocalSheet"] { background: #28a745 !important; }  /* Green like "Send to Sheet" */
// // // .tbtn[onclick*="downloadCurrentLog"] { background: #17a2b8 !important; }
// // // .tbtn[onclick*="clearLog"] { background: #6c757d !important; font-size: 11px; }

// // // /* Responsive */
// // // @media (max-width:1100px){ .pill-val{ font-size:15px } }
// // // @media (max-width:980px){
// // //   .meter-strip{ gap:6px; padding:6px }
// // //   .pill-title{ font-size:9px }
// // //   .pill-val{ font-size:14px }
// // //   .pill-unit{ font-size:14px }
// // //   .row-info{ grid-template-columns:1fr; gap:10px }
// // //   .micro-buttons{ justify-content:flex-start }
// // // }
// // // /* Optional compact view */
// // // .compact .toolbar-wrap{ display:none }
// // // .compact .info-inline{ display:none }
// // // </style>
// // // </head><body>
// // // <div class='panel'>
// // //   <h1>🔧 Master Control Panel 🔧</h1>
// // //   <div class="viewbar">
// // //     <label><input type="checkbox" id="compactToggle" onchange="document.body.classList.toggle('compact', this.checked)"> Compact view</label>
// // //   </div>

// // //   <!-- Collapsible Serial Number Builder -->
// // //   <div class="toolbar-wrap" id="tb-serial">
// // //     <div class="toolbar-head">
// // //       <h3 class="toolbar-title">Serial Number Builder</h3>
// // //       <button class="toolbar-toggle" onclick="toggleToolbar('tb-serial')">Hide/Show</button>
// // //     </div>
// // //     <div class="toolbar-body" id="tb-serial-body">
// // //       <div class="toolbar-row">
// // //         <div class="tfield"><label class="tlabel">Customer</label>
// // //           <select id="g_serialCustomer" class="tselect" onchange="updateGlobalSerialField()">
// // //             <option value="B">Regular (B)</option>
// // //             <option value="P">Elcozen (P)</option>
// // //           </select>
// // //         </div>
// // //         <div class="tfield"><label class="tlabel">Voltage</label>
// // //           <select id="g_serialVoltage" class="tselect" onchange="updateGlobalSerialField()">
// // //             <option value="20">20V</option><option value="45">45V</option><option value="46">46V</option>
// // //             <option value="50">50V</option><option value="80">80V</option><option value="90">90V</option>
// // //           </select>
// // //         </div>
// // //         <div class="tfield"><label class="tlabel">Current</label>
// // //           <select id="g_serialCurrent" class="tselect" onchange="updateGlobalSerialField()">
// // //             <option value="08">8A</option><option value="10">10A</option><option value="12">12A</option>
// // //             <option value="15">15A</option><option value="20">20A</option>
// // //           </select>
// // //         </div>
// // //         <div class="tfield"><label class="tlabel">User Serial (5 digits)</label>
// // //           <input id="g_serialUserInput" class="tinput" maxlength="5" placeholder="00001" oninput="updateGlobalSerialField()">
// // //         </div>
// // //         <div class="tfield" style="flex:1;min-width:260px">
// // //           <label class="tlabel">Generated Serial</label>
// // //           <input id="g_serialNumber" class="tgenerated" readonly>
// // //         </div>
// // //         <button class="tbtn tbtn-assign" onclick="assignSerialsToOnline()">Assign to all online</button>
// // //       </div>
// // //     </div>
// // //   </div>

// // //   <!-- Collapsible PMSM Presets and Global Actions -->
// // //   <div class="toolbar-wrap" id="tb-pmsm">
// // //     <div class="toolbar-head">
// // //       <h3 class="toolbar-title">Motor Config (All Online) — PMSM Presets</h3>
// // //       <button class="toolbar-toggle" onclick="toggleToolbar('tb-pmsm')">Hide/Show</button>
// // //     </div>
// // //     <div class="toolbar-body" id="tb-pmsm-body">
// // //       <div class="toolbar-row" style="gap:8px">
// // //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('1', event)">  PMSM 1 HP</button>
// // //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('3', event)">  PMSM 3 HP</button>
// // //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('5', event)">  PMSM 5 HP</button>
// // //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('7.5', event)">  PMSM 7.5 HP</button>
// // //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('10', event)">  PMSM 10 HP</button>

// // //         <button class="tbtn tbtn-assign" onclick="startAllOnline()">Start all online</button>
// // //         <button class="tbtn tbtn-assign" onclick="stopAllOnline()">Stop all online</button>
// // //         <button class="tbtn tbtn-assign" onclick="sendSheetThenStopAll()">Send to sheet + Stop (all online)</button>
// // //         <button class="tbtn tbtn-assign" onclick="retrieveAllParamsMain()">Retrieve params (all online)</button>
// // //         <button class="tbtn tbtn-assign" onclick="appendToLocalSheet()">📊 Append to Local Sheet</button>
// // //         <button class="tbtn" onclick="downloadCurrentLog()" style="background:#17a2b8">💾 Download Log</button>
// // //       </div>
// // //     </div>
// // //   </div>

// // //   <div class='grid' id='slaveGrid'>
// // // )rawliteral";

// // //   // Build device cards
// // //   for (auto &s : slaves) {
// // //     StaticJsonDocument<2048> doc;
// // //     DeserializationError err = deserializeJson(doc, s.rawJson);
// // //     bool online = (!err && s.rawJson.length() > 0);

// // //     int faultState = 0;
// // //     bool isRunning = false;
// // //     if (online) {
// // //       JsonObject d = doc["drive_data"];
// // //       faultState = (int)d["fault_state"];
// // //       isRunning = ((int)d["Motor_Run_Freq"] > 0);
// // //     }

// // //     unsigned long currentRunTime = s.totalRunTime;
// // //     if (s.wasRunning && s.runStartTime > 0) {
// // //       currentRunTime += ((millis() / 1000) - s.runStartTime);
// // //     }
// // //     String runtimeStr = formatRunTime(currentRunTime);

// // //     String cardClass = "slave-card";
// // //     if (online) {
// // //       cardClass += " online";
// // //       if (faultState > 0) cardClass += " fault";
// // //       else if (isRunning) cardClass += " running";
// // //     } else {
// // //       cardClass += " offline";
// // //     }

// // //     html += "<div class='" + cardClass + "' id='slave-" + s.id + "' data-fault-code='" + String(faultState) + "' data-slave-id='" + s.id + "'>";

// // //     // Fault overlay
// // //     String faultClass = "fault-overlay";
// // //     if (faultState > 0) faultClass += " show";
// // //     html += "<div class='" + faultClass + "' id='faultAlert-" + s.id + "'>";
// // //     html += "  <div class='fault-header'><div class='fault-icon'>⚠️</div><div class='fault-title'>FAULT DETECTED!</div></div>";
// // //     html += "  <div class='fault-details'>";
// // //     // html += "    <div class='fault-info'><span class='fault-label'>Slave:</span><span class='fault-value'>" + s.id + "</span></div>";
// // //     // html += "    <div class='fault-info'><span class='fault-label'>Code:</span><span class='fault-value' id='faultCode-" + s.id + "'>" + String(faultState) + "</span></div>";
// // //     html += "    <div class='fault-info'><span class='fault-label'>Name:</span><span class='fault-value' id='faultName-" + s.id + "'>" + getFaultName(faultState) + "</span></div>";
// // //     html += "  </div>";
// // //     html += "  <button class='fault-ack-btn' onclick=\"acknowledgeFault('" + s.id + "')\">ACKNOWLEDGE</button>";
// // //     html += "</div>";

// // //     // Stop overlay
// // //     html += "<div class='stop-overlay' id='stopOverlay-" + s.id + "'>";
// // //     html += "  <div class='stop-overlay-content'>";
// // //     // html += "    <div class='stop-overlay-title'>⏸ STOP DRIVE</div>";
// // //     // html += "    <div class='stop-overlay-message'>Choose how to stop this drive:</div>";
// // //     html += "    <div class='stop-overlay-buttons'>";
// // //     html += "      <button class='stop-overlay-btn stop-overlay-btn-sheet' onclick=\"sendToSheetAndStop('" + s.id + "')\">📊 SEND TO SHEET & STOP</button>";
// // //     html += "      <button class='stop-overlay-btn stop-overlay-btn-stop' onclick=\"instantStop('" + s.id + "')\">⏹ STOP IMMEDIATELY</button>";
// // //     html += "      <button class='stop-overlay-btn stop-overlay-btn-cancel' onclick=\"closeStopOverlay('" + s.id + "')\">✖ CANCEL</button>";
// // //     html += "    </div>";
// // //     html += "  </div>";
// // //     html += "</div>";

// // //     html += "<div class='inline-toast' id='toast-" + s.id + "'></div>";

// // //     // Inner panel
// // //     html += "<div class='row-inner'>";
// // //     html += "<div class='meter-strip'>";

// // //     if (online) {
// // //       JsonObject d = doc["drive_data"];
// // //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='volt-" + s.id + "'>" + String((float)d["DC_volts"] / 10.0, 1) + "</div><div class='pill-unit'>V</div></div></div>";
// // //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='freq-" + s.id + "'>" + String((int)d["Motor_Run_Freq"]) + "</div><div class='pill-unit'>Hz</div></div></div>";
// // //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='curr-" + s.id + "'>" + String((float)d["motor_current"] / 100.0, 2) + "</div><div class='pill-unit'>A</div></div></div>";
// // //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='temp-" + s.id + "'>" + String((float)d["device_temperature"] / 10.0, 1) + "</div><div class='pill-unit'>°C</div></div></div>";
// // //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val runtime-digits' id='runtime-" + s.id + "'>" + runtimeStr + "</div><div class='pill-unit'>MM:SS</div></div></div>";
// // //     } else {
// // //       html += "  <div class='meter-pill'><div class='pill-title'>OFFLINE</div><div class='pill-row'><div class='pill-val'>--</div></div></div>";
// // //     }

// // //     html += "</div>"; // meter-strip

// // //     html += "  <div class='row-info'>";
// // //     html += "    <div class='info-grid'>";

// // //     // Motor type and HP remain in grid for visibility
// // //     html += "      <div class='info-inline'>";
// // //     html += "        <span class='meta'><span>FREQ MAX:</span><span id='freqmax-" + s.id + "'>--</span></span>";
// // //     html += "        <span class='sep'>|</span>";
// // //     html += "        <span class='meta'><span>RATED VOLTAGE:</span><span id='ratedvolt-" + s.id + "'>--</span></span>";
// // //     html += "        <span class='sep'>|</span>";
// // //     html += "        <span class='meta'><span>SERIAL:</span><span id='serial-" + s.id + "'>" + (s.DriveSerialNumber.length() ? s.DriveSerialNumber : "--") + "</span></span>";
// // //     html += "      </div>";
// // //     // html += "      <div class='info-inline'>";
// // //     // html += "        <span class='meta'><span>MOTOR:</span><span id='motortype-" + s.id + "'>" + (s.motorType.length() ? getMotorTypeName(s.motorType) : "Not Set") + "</span></span>";
// // //     // html += "        <span class='sep'>|</span>";
// // //     // html += "        <span class='meta'><span>HP:</span><span id='motorhp-" + s.id + "'>" + (s.motorHP.length() ? s.motorHP + " HP" : "Not Set") + "</span></span>";
// // //     // html += "      </div>";

// // //         // html += "<div class='sheet-exclude-bar'>";
// // //         // html += "  <label style='font-size:11px;color:#a22'>";
// // //         // html += "    <input type='checkbox' class='sheet-exclude' data-id='" + s.id + "'>";
// // //         // html += "    Exclude from Sheet";
// // //         // html += "  </label>";
// // //         // html += "</div>";

// // //     html += "<div class='transformer-serial-bar'>";
// // //     html += "  <input type='text' class='transformer-serial'  placeholder='Transformer Serial'  data-id='" + s.id + "'>";
// // //     // html += ";
// // //     // html += "         ;
// // //     html += "</div>";


// // //     // =====================================
// // //     html += "    </div>";
// // //     html += "    <div class='micro-buttons'>";
// // //     html += "      <button class='micro micro-start' onclick=\"fetch('/start?id=" + s.id + "')\">START</button>";
// // //     html += "      <button class='micro micro-stop' onclick=\"openStopOverlay('" + s.id + "')\">STOP</button>";
// // //     html += "      <button class='micro micro-reset' onclick=\"fetch('/reset?id=" + s.id + "')\">RESET</button>";
// // //     html += "      <button class='micro micro-settings' onclick=\"openSettings('" + s.id + "','" + s.DriveSerialNumber + "','" + s.motorType + "','" + s.motorHP + "')\">SETTINGS</button>";
// // //     html += "    </div>";
// // //     html += "  </div>"; // row-info

// // //     html += "</div>"; // row-inner
// // //     html += "</div>"; // slave-card
// // //   }

// // //   html += "</div></div>";
// // //   html += R"rawliteral(
// // // <!-- Settings modal (single-device config preserved) -->
// // // <div id="settingsModal" class="settings-modal">
// // //   <div class="settings-content">
// // //     <div class="settings-header">
// // //       <div class="settings-title" id="settingsTitle">⚙ SETTINGS</div>
// // //       <div class="settings-subtitle" id="settingsSubtitle"></div>
// // //     </div>
// // //     <form id="settingsForm">
// // //       <input type="hidden" id="settingsSlaveId">

// // //       <!-- Serial Builder (unchanged) -->
// // //       <div class="form-group">
// // //         <label class="form-label">Serial Number Builder:</label>
// // //         <div class="serial-builder">
// // //           <div class="serial-row">
// // //             <div class="serial-field">
// // //               <label class="serial-sublabel">Customer:</label>
// // //               <select id="serialCustomer" class="form-select-sm" onchange="updateSerialField()">
// // //                 <option value="B">Regular (B)</option>
// // //                 <option value="P">Elcozen (P)</option>
// // //               </select>
// // //             </div>
// // //             <div class="serial-field">
// // //               <label class="serial-sublabel">Voltage:</label>
// // //               <select id="serialVoltage" class="form-select-sm" onchange="updateSerialField()">
// // //                 <option value="20">20V</option>
// // //                 <option value="45">45V</option>
// // //                 <option value="46">46V</option>
// // //                 <option value="50">50V</option>
// // //                 <option value="80">80V</option>
// // //                 <option value="90">90V</option>
// // //               </select>
// // //             </div>
// // //             <div class="serial-field">
// // //               <label class="serial-sublabel">Current:</label>
// // //               <select id="serialCurrent" class="form-select-sm" onchange="updateSerialField()">
// // //                 <option value="08">8A</option>
// // //                 <option value="10">10A</option>
// // //                 <option value="12">12A</option>
// // //                 <option value="15">15A</option>
// // //                 <option value="20">20A</option>
// // //               </select>
// // //             </div>
// // //             <div class="serial-field">
// // //               <label class="serial-sublabel">User Serial (5 digits):</label>
// // //               <input type="text" id="serialUserInput" class="form-input-sm" placeholder="00001" maxlength="5" oninput="updateSerialField()">
// // //             </div>
// // //           </div>
// // //         </div>
// // //         <label class="form-label">Generated Serial Number:</label>
// // //         <input type="text" id="serialNumber" class="form-input" readonly style="background:#e9ecef;font-family:'Orbitron',monospace;font-size:18px;font-weight:900;color:#06c;letter-spacing:2px;text-align:center">
// // //         <button type="button" class="save-serial-btn" onclick="saveSerial()">💾 SAVE SERIAL NUMBER</button>
// // //       </div>

// // //       <!-- PMSM presets for single device -->
// // //       <div class="form-group">
// // //         <label class="form-label">PMSM (Single Device)</label>
// // //         <div class="toolbar-row" style="gap:8px">
// // //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('1', event)"> PMSM 1 HP</button>
// // //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('3', event)"> PMSM 3 HP</button>
// // //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('5', event)"> PMSM 5 HP</button>
// // //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('7.5', event)"> PMSM 7.5 HP</button>
// // //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('10', event)"> PMSM 10 HP</button>
// // //         </div>
// // //       </div>

// // //     <hr style="margin:20px 0;border:1px solid #ccc">
// // //     <h4 style="text-align:center;color:#06c;margin-bottom:15px">READ PARAMETERS FROM DRIVE</h4>
// // //     <div class="params-display-box">
// // //       <div class="param-item">
// // //         <span class="param-label">Freq Max:</span>
// // //         <span class="param-value" id="freqMaxRead">--</span>
// // //         <span class="param-unit">Hz</span>
// // //       </div>
// // //       <div class="param-separator">|</div>
// // //       <div class="param-item">
// // //         <span class="param-label">Control Type:</span>
// // //         <span class="param-value" id="controlTypeRead">--</span>
// // //       </div>
// // //       <div class="param-separator">|</div>
// // //       <div class="param-item">
// // //         <span class="param-label">Rated Voltage:</span>
// // //         <span class="param-value" id="ratedVoltageRead">--</span>
// // //         <span class="param-unit">V</span>
// // //       </div>
// // //     </div>
// // //     <button type="button" class="retrieve-btn" onclick="retrieveParams()">📥 RETRIEVE FROM DRIVE</button>
// // //     <div class="settings-buttons"><button type="button" class="settings-btn settings-btn-close" onclick="closeSettings()">CLOSE</button></div>
// // //     </form></div></div>

// // // <script>
// // // // Fault names
// // // const faultNames={0:"NO Fault",1:"DC UV Fault",2:"DC OV Fault",3:"OC in Run",4:"Inverse OL",5:"Over Temp",6:"Output SC",7:"Earth Fault",8:"Unbalance",9:"EXT 1 FLT",10:"Phase Fail",11:"COMM Fail",12:"SURGE PV",13:"Drive OFF",14:"Motor Stall",15:"Over Speed",16:"EXT 2 FLT",17:"Load DisCntd",18:"DRY RUN!",19:"WATER Level",20:"CONTROL Err",21:"DC LOW",22:"DC HIGH"};
// // // let prevFaults={}; let acknowledgedFaults={};

// // // let localSheetData = [];
// // // let logSessionId = Date.now();  // Unique session per browser restart

// // // async function appendToLocalSheet() {
// // //   try {
// // //     const data = await fetch('/data').then(r => r.json());
// // //     const now = new Date().toISOString();
    
// // //     // Get ONLY currently online slaves (like your sheet logic)
// // //     const onlineSlaves = (data || [])
// // //       .filter(s => s.online && s.fault === 0)  // Only healthy online
// // //       .map(s => ({
// // //       Timestamp: now,
// // //       "Slave ID": s.id,
// // //       "Serial Number": s.DriveSerialNumber || '--',
// // //       "Motor Type": s.motorType ? getMotorTypeName(s.motorType) : 'PMSM',
// // //       "Motor HP": s.motorHP || 'Not Set',
// // //       "Freq Max": s.freqMax || '--',
// // //       "Rated Voltage": s.ratedVoltage || '--',
// // //       Freq: s.frequency || 0,
// // //       Current: s.current || 0,
// // //       Voltage: s.voltage || 0,
// // //       Temperature: s.temperature || 0,
// // //        KWH: s.kwh || 0,
// // //       "PV Current": s.pvCurrent || 0,
// // //       "Current W Phase": s.currentWPhase || 0,
// // //       "Current V Phase": s.currentVPhase || 0,
// // //       "Current U Phase": s.currentUPhase || 0,
// // //       "Transformer Serial Number": getTransformerSerial(s.id) || '--' 
// // //       }));
    
// // //     if (onlineSlaves.length === 0) {
// // //       alert('No healthy online slaves to log');
// // //       return;
// // //     }
    
// // //     // Append to existing log
// // //     localSheetData.push(...onlineSlaves);
    
// // //     // Show confirmation (like your sheet success)
// // //     alert(`✓ Appended ${onlineSlaves.length} slaves to local sheet\nTotal entries: ${localSheetData.length}`);
    
// // //   } catch(e) {
// // //     alert('Failed to fetch data: ' + e);
// // //   }
// // // }

// // // function downloadLocalSheet() {
// // //   if (!localSheetData.length) {
// // //     alert('No data to download');
// // //     return;
// // //   }
  
// // //   // // ✅ CORRECT HEADERS (match your object keys exactly)
// // //   // // let csv = 'Timestamp,Slave ID,Serial Number,Motor Type,Motor HP,Freq Max,Rated Voltage,Freq,Current,Voltage,Temperature,KWH,PV Current,Current W Phase,Current V Phase,Current U Phase,Transformer Serial Number\n';
  
// // //   // localSheetData.forEach(row => {
// // //   //   // ✅ MATCH OBJECT KEYS (camelCase → proper names)
// // //   //   csv += `"${row.Timestamp}","${row['Slave ID']}","${row['Serial Number']}","${row['Motor Type']}","${row['Motor HP']}","${row['Freq Max']}","${row['Rated Voltage']}",${row.Freq},${row.Current},${row.Voltage},${row.Temperature},${row.KWH},${row['PV Current']},${row['Current W Phase']},${row['Current V Phase']},${row['Current U Phase']},"${row['Transformer Serial Number']}"\n`;
// // //   // });
  
// // //   const blob = new Blob([csv], { type: 'text/csv;charset=utf-8;' });
// // //   const url = URL.createObjectURL(blob);
// // //   const a = document.createElement('a');
// // //   a.href = url;
// // //   a.download = `master_log_${new Date().toISOString().slice(0,10)}.csv`;
// // //   a.click();
// // //   URL.revokeObjectURL(url);
// // // }


// // // // Clear log (reset for new session)
// // // function clearLog() {
// // //   if (confirm('Clear local sheet data? This cannot be undone.')) {
// // //     localSheetData = [];
// // //     logSessionId = Date.now();
// // //     alert('Local sheet cleared');
// // //   }
// // // }

// // // // Collapsible toolbar logic
// // // function toggleToolbar(id){
// // //   const body=document.getElementById(id+'-body'); if(!body) return;
// // //   const key='toolbar.'+id;
// // //   const collapsed=body.classList.toggle('hidden');
// // //   try{ localStorage.setItem(key,collapsed?'collapsed':'expanded'); }catch(e){}
// // // }
// // // function restoreToolbar(id){
// // //   const body=document.getElementById(id+'-body'); if(!body) return;
// // //   const key='toolbar.'+id;
// // //   let state=null; try{ state=localStorage.getItem(key);}catch(e){}
// // //   if(state==='collapsed'){ body.classList.add('hidden'); }
// // // }

// // // function flashButton(el, cls='btn-flash-ok', ms=1000){
// // //   if(!el) return;
// // //   el.classList.add(cls);
// // //   clearTimeout(el._flashTimer);
// // //   el._flashTimer = setTimeout(()=> el.classList.remove(cls), ms);
// // // }

// // // function sendPMSMPresetSingle(hp, ev){
// // //   const id=document.getElementById('settingsSlaveId')?.value;
// // //   const motor='MOTOR 1';
// // //   const btn = ev?.currentTarget || document.querySelector('.send-motor-btn');
// // //   fetch('/sendmotor?id='+id+'&motor='+encodeURIComponent(motor)+'&hp='+encodeURIComponent(hp))
// // //     .then(r=>{
// // //       if(r.ok){
// // //         flashButton(btn,'btn-flash-ok');
// // //         alert('✓ PMSM '+hp+' HP sent to drive!');
// // //         setTimeout(()=>{ if(typeof retrieveParams==='function') retrieveParams(); },1200);
// // //       }else{
// // //         flashButton(btn,'btn-flash-err');
// // //         alert('✗ Failed to send config');
// // //       }
// // //     })
// // //     .catch(e=>{ flashButton(btn,'btn-flash-err'); alert('Network Error: '+e); });
// // // }

// // // function getTransformerSerials() {
// // //   // Returns an object: { '01': 'TX123', '02': 'TX456', ... }
// // //   const out = {};
// // //   document.querySelectorAll('.transformer-serial').forEach(input => {
// // //     out[input.getAttribute('data-id')] = input.value.trim();
// // //   });
// // //   return out;
// // // }

// // // // Serial builder (global)
// // // function updateGlobalSerialField(){
// // //   const customer=document.getElementById('g_serialCustomer').value;
// // //   const voltage=document.getElementById('g_serialVoltage').value;
// // //   const current=document.getElementById('g_serialCurrent').value;
// // //   const userInput=(document.getElementById('g_serialUserInput').value||'').padStart(5,'0');
// // //   const now=new Date(); const month=String(now.getMonth()+1).padStart(2,'0'); const year=String(now.getFullYear()).slice(-2);
// // //   const fullSerial=customer+voltage+current+month+year+userInput;
// // //   document.getElementById('g_serialNumber').value=fullSerial;
// // // }
// // // function initGlobalSerial(){ updateGlobalSerialField(); }

// // // // Modal serial builder (existing)
// // // function updateSerialField(){
// // //   const customer=document.getElementById('serialCustomer').value;
// // //   const voltage=document.getElementById('serialVoltage').value;
// // //   const current=document.getElementById('serialCurrent').value;
// // //   const userInput=(document.getElementById('serialUserInput').value||'').padStart(5,'0');
// // //   const now=new Date(); const month=String(now.getMonth()+1).padStart(2,'0'); const year=String(now.getFullYear()).slice(-2);
// // //   const fullSerial=customer+voltage+current+month+year+userInput;
// // //   document.getElementById('serialNumber').value=fullSerial;
// // // }
// // // function initSerialBuilder(){ updateSerialField(); }

// // // // Settings open/close
// // // function openSettings(id,serial,motor,hp){
// // //   document.getElementById('settingsSlaveId').value=id;
// // //   const titleEl=document.getElementById('settingsTitle');
// // //   const subEl=document.getElementById('settingsSubtitle');
// // //   if(titleEl) titleEl.textContent='⚙ SETTINGS FOR PCB ' + id;
// // //   if(subEl) subEl.textContent=(serial && serial.length)?('Drive Serial: ' + serial):'';
// // //   document.getElementById('serialUserInput').value='';
// // //   // preset UI no longer uses selects; values shown in card
// // //   document.getElementById('freqMaxRead').textContent='--';
// // //   document.getElementById('controlTypeRead').textContent='--';
// // //   document.getElementById('ratedVoltageRead').textContent='--';
// // //   document.querySelectorAll('.send-motor-btn').forEach(b=>b.disabled=false);
// // //   document.querySelectorAll('.retrieve-btn').forEach(b=>b.disabled=false);
// // //   initSerialBuilder();
// // //   document.getElementById('settingsModal').classList.add('show');
// // // }
// // // function closeSettings(){ document.getElementById('settingsModal').classList.remove('show'); }

// // // // Fault and stop helpers
// // // function acknowledgeFault(id){ acknowledgedFaults[id]=true; const el=document.getElementById('faultAlert-'+id); if(el)el.classList.remove('show'); }
// // // function openStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.add('show'); }
// // // function closeStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.remove('show'); }
// // // function showToast(id,msg,kind='info',duration=2500){
// // //   const el=document.getElementById('toast-'+id); if(!el)return;
// // //   el.classList.remove('toast-info','toast-ok','toast-warn','toast-error');
// // //   if(kind==='ok') el.classList.add('toast-ok'); else if(kind==='warn') el.classList.add('toast-warn');
// // //   else if(kind==='error') el.classList.add('toast-error'); else el.classList.add('toast-info');
// // //   el.textContent=msg; el.style.display='block';
// // //   clearTimeout(el._hideTimer); el._hideTimer=setTimeout(()=>{el.style.display='none';},duration);
// // // }

// // // function getExcludedIds() {
// // //   return Array.from(document.querySelectorAll('.sheet-exclude:checked'))
// // //             .map(cb => cb.getAttribute('data-id'));
// // // }

// // // async function sendSheetThenStopAll(){
// // //   try{
// // //     // Get current slave/device data from your backend API
// // //     const d = await fetch('/data').then(r=>r.json());
// // //     // Only include online and non-faulted
// // //     const excluded = getExcludedIds();
// // //     const xformSerials = getTransformerSerials();
// // //     const validIds = (d||[])
// // //       .filter(x=>x.online && x.fault==0 && !excluded.includes(String(x.id)))
// // //       .map(x=>x.id);

// // //     // Send only non-faulted IDs to the bulk sheet+stop API
// // //     const r=await fetch('/sheet-then-stop-all-online',{
// // //       method:'POST',
// // //       headers:{'Content-Type':'application/json'},
// // //       body:JSON.stringify({ 
// // //         ids: validIds,
// // //         transformerSerials: xformSerials
// // //        })
// // //     });
// // //     if(!r.ok){ alert('✗ Sheet+Stop failed ('+r.status+')'); return; }
// // //     const res=await r.json();
// // //     const sent=(res && res.sentToSheet)?res.sentToSheet.length:0;
// // //     const stopped=(res && res.stopped)?res.stopped.length:0;
// // //     alert('✓ Sent to sheet, Stopped: '+stopped+' devices');
// // //   }catch(e){ alert('Network Error: '+e); }
// // // }

// // // function instantStop(id){
// // //   closeStopOverlay(id);
// // //   fetch('/stop?id='+id)
// // //     .then(r=>{ if(r.ok){ showToast(id,'Drive stopped','ok',2200); } else { showToast(id,'Stop failed','error',3000); } })
// // //     .catch(()=> showToast(id,'Network error','error',3000));
// // // }

// // // // Serial save (single device)
// // //  function saveSerial(){
// // //    const id=document.getElementById('settingsSlaveId').value;
// // //    const serial=document.getElementById('serialNumber').value;
// // //    if(!serial || serial.length<14){ alert('Please complete all serial number fields'); return; }
// // //    const userInput=document.getElementById('serialUserInput').value;
// // //    if(!userInput || userInput.trim()===''){ alert('Please enter the 5-digit user serial number'); return; }
// // //    fetch('/saveserial?id='+id+'&serial='+encodeURIComponent(serial))
// // //      .then(r=>{ if(r.ok){ alert('✓ Serial number saved: '+serial); const sn=document.getElementById('serial-'+id); if(sn) sn.textContent=serial; } else { alert('✗ Failed to save serial number'); } })
// // //      .catch(e=>{ alert('Network Error: '+e); });
// // //  }

// // // // Single device PMSM preset (modal)
// // // async function sendPMSMPresetAll(hp, ev){
// // //   const motor='MOTOR 1';
// // //   const btn = ev?.currentTarget;
// // //   try{
// // //     const r=await fetch('/sendmotor-broadcast',{
// // //       method:'POST', headers:{'Content-Type':'application/json'},
// // //       body: JSON.stringify({motor, hp, target:'online'})
// // //     });
// // //     if(!r.ok){ flashButton(btn,'btn-flash-err'); alert('✗ Broadcast failed ('+r.status+')'); return; }
// // //     const res=await r.json();
// // //     flashButton(btn,'btn-flash-ok');
// // //     alert('✓ PMSM '+hp+' HP sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices. Now reading…');
// // //     await refreshAllParams((res && res.affectedIds)?res.affectedIds:[]);
// // //   }catch(e){
// // //     flashButton(btn,'btn-flash-err');
// // //     alert('Network Error: '+e);
// // //   }
// // // }


// // // function retrieveParams(){
// // //   const id = document.getElementById('settingsSlaveId')?.value;
// // //   const retrieveBtn = document.querySelector('.retrieve-btn');
// // //   const sendBtn = document.querySelector('.send-motor-btn');

// // //   if(retrieveBtn){ retrieveBtn.textContent='⏳ READING...'; retrieveBtn.disabled=true; }
// // //   if(sendBtn){ sendBtn.disabled=true; }

// // //   fetch('/readparams?id='+id)
// // //     .then(r=>r.json())
// // //     .then(data=>{
// // //       if(data && data.success){
// // //         document.getElementById('freqMaxRead').textContent=data.freqMax||'0';
// // //         document.getElementById('controlTypeRead').textContent=data.controlType||'0';
// // //         document.getElementById('ratedVoltageRead').textContent=data.ratedVoltage||'0';
// // //         const fm=document.getElementById('freqmax-'+id);
// // //         const rv=document.getElementById('ratedvolt-'+id);
// // //         if(fm) fm.textContent=(data.freqMax||'0')+' Hz';
// // //         if(rv) rv.textContent=(data.ratedVoltage||'0')+' V';
// // //         alert('✓ Data retrieved successfully!');
// // //       }else{
// // //         alert('Failed: '+((data && (data.error||data.message))||'Unknown'));
// // //       }
// // //     })
// // //     .catch(e=> alert('Network Error: '+e))
// // //     .finally(()=>{
// // //       if(retrieveBtn){ retrieveBtn.disabled=false; retrieveBtn.textContent='📥 RETRIEVE FROM DRIVE'; }
// // //       if(sendBtn){ sendBtn.disabled=false; sendBtn.textContent='📤 SEND MOTOR CONFIG TO DRIVE'; }
// // //     });
// // // }

// // // // PMSM preset for all online (main)
// // // async function sendPMSMPresetAll(hp, ev){
// // //   const motor='MOTOR 1';
// // //   const btn = ev?.currentTarget;
// // //   try{
// // //     const r=await fetch('/sendmotor-broadcast',{
// // //       method:'POST', headers:{'Content-Type':'application/json'},
// // //       body: JSON.stringify({motor, hp, target:'online'})
// // //     });
// // //     if(!r.ok){ flashButton(btn,'btn-flash-err'); alert('✗ Broadcast failed ('+r.status+')'); return; }
// // //     const res=await r.json();
// // //     flashButton(btn,'btn-flash-ok');
// // //     alert('✓ PMSM '+hp+' HP sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices. Now reading…');
// // //     await refreshAllParams((res && res.affectedIds)?res.affectedIds:[]);
// // //   }catch(e){
// // //     flashButton(btn,'btn-flash-err');
// // //     alert('Network Error: '+e);
// // //   }
// // // }


// // // // Global actions
// // // async function startAllOnline(){
// // //   try{
// // //     const r=await fetch('/start-all-online',{method:'POST'});
// // //     if(!r.ok){ alert('✗ Start-all failed ('+r.status+')'); return; }
// // //     const res=await r.json();
// // //     alert('✓ Start sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
// // //   }catch(e){ alert('Network Error: '+e); }
// // // }
// // // async function stopAllOnline(){
// // //   try{
// // //     const r=await fetch('/stop-all-online',{method:'POST'});
// // //     if(!r.ok){ alert('✗ Stop-all failed ('+r.status+')'); return; }
// // //     const res=await r.json();
// // //     alert('✓ Stop sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
// // //   }catch(e){ alert('Network Error: '+e); }
// // // }


// // // async function retrieveAllParamsMain(){
// // //   try{
// // //     const d=await fetch('/data').then(r=>r.json());
// // //     const ids=(d||[]).filter(x=>x.online).map(x=>x.id);
// // //     if(!ids.length){ alert('No online devices'); return; }
// // //     alert('Reading parameters from '+ids.length+' devices...');
// // //     await refreshAllParams(ids);
// // //     alert('✓ Parameters updated for all online devices');
// // //   }catch(e){ alert('Network Error: '+e); }
// // // }

// // // // ids: array of slave IDs to read
// // // // maxRetries: how many times to retry failed ones (default 2)
// // // async function refreshAllParams(ids, maxRetries = 2) {
// // //   // If ids not given, build from /data (same as before)
// // //   let targetIds = ids;
// // //   if (!targetIds || !targetIds.length) {
// // //     const d = await fetch('/data').then(r => r.json());
// // //     targetIds = (d || []).filter(x => x.online).map(x => x.id);
// // //   }

// // //   let pending = [...targetIds];
// // //   let attempt = 0;

// // //   while (pending.length && attempt <= maxRetries) {
// // //     const currentBatch = [...pending];
// // //     const failed = [];

// // //     await Promise.all(currentBatch.map(async id => {
// // //       try {
// // //         const data = await fetch('/readparams?id=' + id).then(r => r.json());
// // //         if (data && data.success) {
// // //           const fm = document.getElementById('freqmax-' + id);
// // //           const rv = document.getElementById('ratedvolt-' + id);
// // //           if (fm) fm.textContent = (data.freqMax || '0') + ' Hz';
// // //           if (rv) rv.textContent = (data.ratedVoltage || '0') + ' V';
// // //         } else {
// // //           failed.push(id); // logical failure => retry
// // //         }
// // //       } catch (e) {
// // //         failed.push(id);   // network/error => retry
// // //       }
// // //     }));

// // //     pending = failed;
// // //     attempt++;
// // //   }

// // //   // If still pending after retries, you can optionally notify:
// // //   if (pending.length) {
// // //     alert('Some devices could not provide params even after retry: ' + pending.join(', '));
// // //   }
// // // }

// // // // Serial bulk assign
// // // async function assignSerialsToOnline(){
// // //   const startSerial=document.getElementById('g_serialNumber').value;
// // //   if(!startSerial || startSerial.length<14){ alert('Please complete serial fields'); return; }
// // //   try{
// // //     const r=await fetch('/assign-serials-bulk',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({startSerial, policy:'online'})});
// // //     if(!r.ok){ throw new Error('HTTP '+r.status); }
// // //     const data=await r.json();
// // //     if(data && data.map){
// // //       Object.entries(data.map).forEach(([id,serial])=>{
// // //         const el=document.getElementById('serial-'+id);
// // //         if(el) el.textContent=serial;
// // //       });
// // //       alert('✓ Serial numbers assigned to '+Object.keys(data.map).length+' devices');
// // //     }else{ alert('No devices updated'); }
// // //   }catch(e){ alert('Network Error: '+e); }
// // // }

// // // // Periodic data refresh
// // // function updateData(){
// // //   fetch('/data').then(r=>r.json()).then(data=>{
// // //     (data||[]).forEach(s=>{
// // //       const card=document.getElementById('slave-'+s.id);
// // //       if(!card)return;
// // //       const mt=document.getElementById('motortype-'+s.id);
// // //       const mh=document.getElementById('motorhp-'+s.id);
// // //       const fm=document.getElementById('freqmax-'+s.id);
// // //       const rv=document.getElementById('ratedvolt-'+s.id);
// // //       const sn=document.getElementById('serial-'+s.id);
// // //       if(mt)mt.textContent=s.motorType||'Not Set';
// // //       if(mh)mh.textContent=s.motorHP?(s.motorHP+' HP'):'Not Set';
// // //       if(fm)fm.textContent=(s.freqMax && s.freqMax!=='--')?(s.freqMax+' Hz'):'--';
// // //       if(rv)rv.textContent=(s.ratedVolt && s.ratedVolt!=='--')?(s.ratedVolt+' V'):'--';
// // //       if(sn)sn.textContent=s.DriveSerialNumber||'--';

// // //       if(s.online){
// // //         card.classList.remove('offline'); card.classList.add('online');
// // //         card.classList.remove('fault','running');
// // //         const faultAlert=document.getElementById('faultAlert-'+s.id);
// // //         const faultCodeEl=document.getElementById('faultCode-'+s.id);
// // //         const faultNameEl=document.getElementById('faultName-'+s.id);
// // //         if(s.fault>0){
// // //           card.classList.add('fault');
// // //           if(faultCodeEl)faultCodeEl.textContent=s.fault;
// // //           if(faultNameEl)faultNameEl.textContent=(faultNames[s.fault]||'Unknown');
// // //           if(!acknowledgedFaults[s.id]&&faultAlert){ faultAlert.classList.add('show'); }
// // //           prevFaults[s.id]=s.fault;
// // //         }else{
// // //           const fa=document.getElementById('faultAlert-'+s.id);
// // //           if(fa)fa.classList.remove('show');
// // //           acknowledgedFaults[s.id]=false;
// // //           if(s.isRunning)card.classList.add('running');
// // //           prevFaults[s.id]=0;
// // //         }
// // //         const f=document.getElementById('freq-'+s.id);
// // //         const v=document.getElementById('volt-'+s.id);
// // //         const t=document.getElementById('temp-'+s.id);
// // //         const c=document.getElementById('curr-'+s.id);
// // //         const r=document.getElementById('runtime-'+s.id);
// // //         if(f)f.textContent=s.frequency;
// // //         if(v)v.textContent=s.voltage;
// // //         if(t)t.textContent=s.temperature;
// // //         if(c)c.textContent=s.current;
// // //         if(r)r.textContent=s.runtime;
// // //       }else{
// // //         card.classList.remove('online','fault','running'); card.classList.add('offline');
// // //       }
// // //     });
// // //   });
// // // }

// // // // Initialize
// // // restoreToolbar('tb-serial');
// // // restoreToolbar('tb-pmsm');
// // // initGlobalSerial();

// // // let excludedIds = new Set();

// // // // Toggle exclude state when clicking near the left badge area
// // // document.addEventListener('click', (ev) => {
// // //   const card = ev.target.closest('.slave-card');
// // //   if (!card) return;

// // //   const rect = card.getBoundingClientRect();
// // //   const clickX = ev.clientX - rect.left;

// // //   // Only treat clicks in the left 50px as "badge click"
// // //   if (clickX > 50) return;

// // //   const sid = card.getAttribute('data-slave-id');
// // //   if (!sid) return;

// // //   if (excludedIds.has(sid)) {
// // //     excludedIds.delete(sid);
// // //     card.classList.remove('excluded');
// // //   } else {
// // //     excludedIds.add(sid);
// // //     card.classList.add('excluded');
// // //   }
// // // });

// // // // Used in sendSheetThenStopAll()
// // // function getExcludedIds() {
// // //   return Array.from(excludedIds);
// // // }

// // // setInterval(updateData,600);
// // // </script>
// // // </body></html>
// // // )rawliteral";
// // //   return html;
// // // }
// // // // buildIndexPage() — Full code, conservative layout (no breaking overrides):
// // // // - Keeps your original card/pill styles intact
// // // // - Adds collapsible toolbars (Serial Builder + PMSM presets/global actions)
// // // // - Adds PMSM preset buttons (bulk + single device)
// // // // - Adds global actions: Start all, Stop all, Send to sheet + Stop, Retrieve params (all)
// // // // - Adds compact inline info row (FMAX, R.VOLT, SERIAL)
// // // // - Adds SAFE multi-column grid only on wide screens via #slaveGrid media queries
// // // // - Optional Compact view toggle (hides toolbars and info rows)



// // // void handleAssignSerialsBulk() {
// // //   if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
// // //   String body = server.arg("plain");
// // //   StaticJsonDocument<512> doc;
// // //   if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

// // //   String startSerial = doc["startSerial"] | "";
// // //   String policy = doc["policy"] | "online";
// // //   if (startSerial.length() < 14) { server.send(400, "application/json", "{\"success\":false,\"error\":\"serial_too_short\"}"); return; }

// // //   String prefix = startSerial.substring(0, startSerial.length() - 5);
// // //   int base = startSerial.substring(startSerial.length() - 5).toInt();

// // //   DynamicJsonDocument resp(2048);
// // //   JsonObject map = resp.createNestedObject("map");

// // //   int i = 0;
// // //   for (auto &s : slaves) {
// // //     if (policy == "online") {
// // //       bool online = (s.rawJson.length() > 0);
// // //       if (!online) continue;
// // //     }
// // //     char buf[6]; snprintf(buf, sizeof(buf), "%05d", base + i);
// // //     String serial = prefix + String(buf);

// // //     // Update your state
// // //     s.serialNumber = serial;
// // //     s.DriveSerialNumber = serial;

// // //     map[s.id] = serial;
// // //     i++;
// // //   }
// // //   resp["success"] = true;
// // //   String out; serializeJson(resp, out);
// // //   server.send(200, "application/json", out);
// // // }

// // // void handleSendMotorBroadcast() {
// // //   if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
// // //   String body = server.arg("plain");
// // //   StaticJsonDocument<512> doc;
// // //   if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

// // //   String motor = doc["motor"] | "";
// // //   String hp    = doc["hp"]    | "";
// // //   String target= doc["target"]| "online";

// // //   DynamicJsonDocument resp(2048);
// // //   JsonArray affected = resp.createNestedArray("affectedIds");

// // //   for (auto &s : slaves) {
// // //     if (target == "online") {
// // //       bool online = (s.rawJson.length() > 0);
// // //       if (!online) continue;
// // //     }
// // //     // Update cached UI state
// // //     s.motorType = motor;
// // //     s.motorHP   = hp;

// // //     // If pushing to slaves over IP/HTTP is required, do it here; otherwise master-only state is enough for UI
// // //     // Example: if each slave has IP stored as s.ip:
// // //     if (s.ip.length()) {
// // //       HTTPClient http;
// // //       String url = String("http://") + s.ip + "/setmotor?motor=" + urlEncode(motor) + "&hp=" + hp;
// // //       http.begin(url);
// // //       http.setTimeout(3000);
// // //       http.GET(); // ignore response; we'll verify by readback
// // //       http.end();
// // //     }
// // //     affected.add(s.id);
// // //   }
// // //   resp["success"] = true;
// // //   String out; serializeJson(resp, out);
// // //   server.send(200, "application/json", out);
// // // }

// // // // Utility for URL encoding (if not already present)
// // // String urlEncode(const String &s) {
// // //   String out;
// // //   char c;
// // //   char code0, code1, code2;
// // //   for (int i = 0; i < (int)s.length(); i++) {
// // //     c = s.charAt(i);
// // //     if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += c;
// // //     else if (c == ' ') out += '+';
// // //     else {
// // //       code1 = (c & 0xF) + '0';
// // //       if ((c & 0xF) > 9) code1 = (c & 0xF) - 10 + 'A';
// // //       code0 = (c >> 4) + '0';
// // //       if ((c >> 4) > 9) code0 = (c >> 4) - 10 + 'A';
// // //       code2 = '\0';
// // //       out += '%'; out += code0; out += code1;
// // //     }
// // //   }
// // //   return out;
// // // }

// // // void handleStartAllOnline() {
// // //   DynamicJsonDocument resp(1024);
// // //   JsonArray arr = resp.createNestedArray("affectedIds");
// // //   for (auto &s : slaves) {
// // //     bool online = (s.rawJson.length() > 0);
// // //     if (!online) continue;
// // //     // Reuse your existing start path:
// // //     // If slaves accept master’s HTTP command by id:
// // //     // http://<master-ip>/start?id=<id> is local; for direct-to-slave over IP, use s.ip
// // //     if (s.ip.length()) {
// // //       HTTPClient http;
// // //       String url = String("http://") + s.ip + "/start";
// // //       http.begin(url);
// // //       http.setTimeout(1000);
// // //       http.GET();
// // //       http.end();
// // //       arr.add(s.id);
// // //     } else {
// // //       // fallback: call internal command by id to your own route
// // //       // build a synthetic request if you have a helper; otherwise skip
// // //     }
// // //   }
// // //   resp["success"] = true;
// // //   String out; serializeJson(resp, out);
// // //   server.send(200, "application/json", out);
// // // }

// // // void handleStopAllOnline() {
// // //   DynamicJsonDocument resp(1024);
// // //   JsonArray arr = resp.createNestedArray("affectedIds");
// // //   for (auto &s : slaves) {
// // //     bool online = (s.rawJson.length() > 0);
// // //     if (!online) continue;
// // //     if (s.ip.length()) {
// // //       HTTPClient http;
// // //       String url = String("http://") + s.ip + "/stop";
// // //       http.begin(url);
// // //       http.setTimeout(1000);
// // //       http.GET();
// // //       http.end();
// // //       arr.add(s.id);
// // //     }
// // //   }
// // //   resp["success"] = true;
// // //   String out; serializeJson(resp, out);
// // //   server.send(200, "application/json", out);
// // // }

// // // void handleSheetThenStopAllOnline() {
// // //   // Parse JSON body (increase buffer size for serials map)
// // //   DynamicJsonDocument req(4096);
// // //   deserializeJson(req, server.arg("plain"));
// // //   JsonArray ids = req["ids"].as<JsonArray>();
// // //   JsonObject transformerSerials = req["transformerSerials"].as<JsonObject>();

// // //   // Helper: true if slaveId is in POSTed array
// // //   auto is_selected = [&](String slaveId) {
// // //     for (JsonVariant v : ids) {
// // //       if (String(v.as<const char*>()) == slaveId) return true;
// // //     }
// // //     return false;
// // //   };

// // //   DynamicJsonDocument resp(8192);
// // //   JsonArray sent = resp.createNestedArray("sentToSheet");
// // //   JsonArray stopped = resp.createNestedArray("stopped");

// // //   for (auto &s : slaves) {
// // //     if (!is_selected(s.id)) continue;  // Only include checked-in client!
// // //     bool online = (s.rawJson.length() > 0);
// // //     if (!online) continue;

// // //     // Get transformer serial for this slave from payload
// // //     String t_serial = transformerSerials[s.id] | "";

// // //     // Build JSON for sheet logging
// // //     StaticJsonDocument<2048> payload;
// // //     payload["action"] = "logDriveData";
// // //     payload["slaveId"] = s.id;
// // //     payload["serialNumber"] = s.DriveSerialNumber;
// // //     payload["motorType"] = s.motorType;
// // //     payload["motorHP"] = s.motorHP;
// // //     payload["freqMax"] = s.freqMax;
// // //     payload["ratedVoltage"] = s.ratedVoltage;

// // //     if (s.rawJson.length()) {
// // //       StaticJsonDocument<1024> doc;
// // //       if (!deserializeJson(doc, s.rawJson)) {
// // //         JsonObject d = doc["drive_data"];
// // //         payload["currentFreq"] = (int)d["Motor_Run_Freq"];
// // //         payload["current"] = String((float)d["motor_current"] / 100.0, 2);
// // //         payload["voltage"] = String((float)d["DC_volts"] / 10.0, 1);
// // //         payload["temperature"] = String((float)d["device_temperature"] / 10.0, 1);
// // //         payload["actualHead"] = String((float)d["Actual_Head"] / 10.0, 1);
// // //         payload["actualFlow"] = String((float)d["Actual_Flow"] / 10.0, 1);
// // //         payload["totalRunHours"] = (int)d["Total_Run_Hours"];
// // //         payload["kwh"] = String((float)d["KWH"] / 10.0, 2);
// // //         payload["totalFlow"] = (int)d["Total_Flow"];
// // //         payload["pvCurrent"] = String((float)d["PV_Current"] / 100.0, 2);
// // //         payload["softwareVersion"] = (int)d["Software_version"];
// // //         payload["softwareVersion"] = String((float)d["Software_version"] / 100.0, 2);
// // //         payload["motorRPM"] = (int)d["Motor_RPM"];
// // //         payload["motorVLL"] = String((float)d["motor_vll"] / 10.0, 1);
// // //         payload["currentWPhase"] = String((float)d["motor_current_w_ph"] / 100.0, 2);
// // //         payload["currentVPhase"] = String((float)d["motor_current_v_ph"] / 100.0, 2);
// // //         payload["currentUPhase"] = String((float)d["motor_current_u_ph"] / 100.0, 2);
// // //         payload["driveMode"] = (int)d["drive_mode"];
// // //         payload["additionalStatus"] = (int)d["Additional_status"];
// // //       }
// // //     }

// // //     payload["transformerSerial"] = t_serial;

// // //     unsigned long currentRunTime = s.totalRunTime;
// // //     if (s.wasRunning && s.runStartTime > 0) {
// // //       currentRunTime += ((millis() / 1000) - s.runStartTime);
// // //     }
// // //     payload["runTime"] = currentRunTime;

// // //     String jsonString; serializeJson(payload, jsonString);

// // //     // Send to Google Sheets
// // //     if (String(GOOGLE_SHEETS_URL).length() > 10) {
// // //       HTTPClient http;
// // //       String url = String(GOOGLE_SHEETS_URL) + "?action=logDriveData";
// // //       http.begin(url);
// // //       http.addHeader("Content-Type","application/json");
// // //       http.setTimeout(100);
// // //       int code = http.POST(jsonString);
// // //       http.end();
// // //       if (code >= 200 && code < 300) sent.add(s.id);
// // //     }

// // //     // Stop device after sending
// // //     if (s.ip.length()) {
// // //       HTTPClient http2;
// // //       String url2 = String("http://") + s.ip + "/stop";
// // //       http2.begin(url2);
// // //       http2.setTimeout(2000);
// // //       http2.GET();
// // //       http2.end();
// // //       stopped.add(s.id);
// // //     }
// // //   }

// // //   resp["success"] = true;
// // //   String out; serializeJson(resp, out);
// // //   server.send(200, "application/json", out);
// // // }




// // // void handleSendToSheet() {
// // //   if (!server.hasArg("id")) {
// // //     server.send(400, "application/json", "{\"success\":false,\"message\":\"Missing slave ID\"}");
// // //     return;
// // //   }
  
// // //   String sid = server.arg("id");
  
// // //   // Serial.println("=============================");
// // //   // Serial.println("SEND TO GOOGLE SHEETS");
// // //   // Serial.println("=============================");
// // //   // Serial.println("Slave ID: " + sid);
  
// // //   // Find slave
// // //   SlaveData* targetSlave = nullptr;
// // //   for (auto &s : slaves) {
// // //     if (s.id == sid) {
// // //       targetSlave = &s;
// // //       break;
// // //     }
// // //   }
  
// // //   if (!targetSlave) {
// // //     // Serial.println("✗ Slave not found");
// // //     server.send(404, "application/json", "{\"success\":false,\"message\":\"Slave not found\"}");
// // //     return;
// // //   }
  
// // //   // Parse current drive data
// // //   StaticJsonDocument<2048> doc;
// // //   DeserializationError err = deserializeJson(doc, targetSlave->rawJson);
  
// // //   if (err) {
// // //     // Serial.println("✗ Failed to parse slave data");
// // //     server.send(500, "application/json", "{\"success\":false,\"message\":\"Invalid slave data\"}");
// // //     return;
// // //   }
  
// // //   JsonObject d = doc["drive_data"];
  
// // //   // Calculate current runtime including active session
// // //   unsigned long currentRunTime = targetSlave->totalRunTime;
// // //   if (targetSlave->wasRunning && targetSlave->runStartTime > 0) {
// // //     currentRunTime += ((millis() / 1000) - targetSlave->runStartTime);
// // //   }
  
// // //   // Serial.println("Total Runtime: " + String(targetSlave->totalRunTime) + " seconds");
// // //   // Serial.println("Current Runtime (with active): " + String(currentRunTime) + " seconds");
  
// // //   // Build JSON payload
// // //   StaticJsonDocument<2048> payload;
// // //   payload["action"] = "logDriveData";
// // //   payload["slaveId"] = targetSlave->id;
// // //   payload["serialNumber"] = targetSlave->DriveSerialNumber;
// // //   payload["motorType"] = targetSlave->motorType;
// // //   payload["motorHP"] = targetSlave->motorHP;
// // //   payload["freqMax"] = targetSlave->freqMax;
// // //   payload["ratedVoltage"] = targetSlave->ratedVoltage;
// // //   payload["currentFreq"] = (int)d["Motor_Run_Freq"];
// // //   payload["current"] = String((float)d["motor_current"] / 100.0, 2);
// // //   payload["voltage"] = String((float)d["DC_volts"] / 10.0, 1);
// // //   payload["temperature"] = String((float)d["device_temperature"] / 10.0, 1);
// // //   payload["runTime"] = currentRunTime;  // ← Use calculated runtime instead of stored
// // //   payload["actualHead"] = String((float)d["Actual_Head"] / 10.0, 1);
// // //   payload["actualFlow"] = String((float)d["Actual_Flow"] / 10.0, 1);
// // //   payload["totalRunHours"] = (int)d["Total_Run_Hours"];
// // //   payload["kwh"] = String((float)d["KWH"] / 10.0, 2);
// // //   payload["totalFlow"] = (int)d["Total_Flow"];
// // //   payload["pvCurrent"] = String((float)d["PV_Current"] / 100.0, 2);
// // //   payload["softwareVersion"] = (int)d["Software_version"];
// // //   payload["motorRPM"] = (int)d["Motor_RPM"];
// // //   payload["motorVLL"] = String((float)d["motor_vll"] / 10.0, 1);
// // //   payload["currentWPhase"] = String((float)d["motor_current_w_ph"] / 100.0, 2);
// // //   payload["currentVPhase"] = String((float)d["motor_current_v_ph"] / 100.0, 2);
// // //   payload["currentUPhase"] = String((float)d["motor_current_u_ph"] / 100.0, 2);
// // //   payload["driveMode"] = (int)d["drive_mode"];
// // //   payload["additionalStatus"] = (int)d["Additional_status"];
  
// // //   String jsonString;
// // //   serializeJson(payload, jsonString);
  
// // //   // Serial.println("Sending to Google Sheets...");
// // //   // Serial.println("JSON Payload: " + jsonString);
  
// // //   // Send to Google Sheets as POST with JSON body
// // //   HTTPClient http;
// // //   http.begin(String(GOOGLE_SHEETS_URL) + "?action=logDriveData");
// // //   http.addHeader("Content-Type", "application/json");
// // //   http.setTimeout(100);
  
// // //   int code = http.POST(jsonString);
// // //   String response = http.getString();
// // //   http.end();
  
// // //   Serial.println("Response code: " + String(code));
// // //   Serial.println("Response: " + response);
  
// // //   if (code == 200 || code == 302) {
// // //     // Serial.println("✓ Data sent to Google Sheets successfully");
// // //     // Serial.println("=============================");
// // //     server.send(200, "application/json", "{\"success\":true,\"message\":\"Data sent successfully\"}");
// // //   } else {
// // //     // Serial.println("✗ Failed to send to Google Sheets");
// // //     // Serial.println("=============================");
// // //     server.send(500, "application/json", "{\"success\":false,\"message\":\"Failed to send to Google Sheets\"}");
// // //   }
// // // }

// // // // ========== Build JSON ==========
// // // String buildDataJSON() {
// // //   String json = "[";
// // //   bool first = true;
  
// // //   for (auto &s : slaves) {
// // //     if (!first) json += ",";
// // //     first = false;
    
// // //     StaticJsonDocument<2048> doc;
// // //     DeserializationError err = deserializeJson(doc, s.rawJson);
// // //     bool online = (!err && s.rawJson.length() > 0);
    
// // //     json += "{\"id\":\"" + s.id + "\",\"online\":" + String(online ? "true" : "false");
    
// // //     // ALWAYS include motor config (even if offline)
// // //     json += ",\"motorType\":\"" + getMotorTypeName(s.motorType) + "\"";
// // //     json += ",\"motorHP\":\"" + s.motorHP + "\"";
// // //     json += ",\"DriveSerialNumber\":\"" + s.DriveSerialNumber + "\"";
// // //     json += ",\"freqMax\":\"" + (s.paramsValid ? String(s.freqMax) : "--") + "\"";
// // //     json += ",\"ratedVolt\":\"" + (s.paramsValid ? String(s.ratedVoltage) : "--") + "\"";
    
// // //     if (online) {
// // //       JsonObject d = doc["drive_data"];
// // //       int motorFreq = (int)d["Motor_Run_Freq"];
// // //       bool isRunning = (motorFreq > 0);
// // //       int faultCode = (int)d["fault_state"];
      
// // //       unsigned long currentRunTime = s.totalRunTime;
// // //       if (s.wasRunning && s.runStartTime > 0) {
// // //         currentRunTime += ((millis() / 1000) - s.runStartTime);
// // //       }
      
// // //       json += ",\"frequency\":" + String(motorFreq);
// // //       json += ",\"voltage\":\"" + String((float)d["DC_volts"] / 10.0, 1) + "\"";
// // //       json += ",\"temperature\":\"" + String((float)d["device_temperature"] / 10.0, 1) + "\"";
// // //       json += ",\"current\":\"" + String((float)d["motor_current"] / 100.0, 2) + "\"";
// // //       json += ",\"fault\":" + String(faultCode);
// // //       json += ",\"faultName\":\"" + getFaultName(faultCode) + "\"";
// // //       json += ",\"isRunning\":" + String(isRunning ? "true" : "false");
// // //       json += ",\"runtime\":\"" + formatRunTime(currentRunTime) + "\"";
// // //     }
    
// // //     json += "}";
// // //   }
  
// // //   json += "]";
  
// // //   // DEBUG: Print the JSON
// // //   // Serial.println("=== /data JSON ===");
// // //   // Serial.println(json);
  
// // //   return json;
// // // }

// // // // ---------- Setup ----------
// // // // void setup() {
// // // //   Serial.begin(115200);
// // // //   delay(500);
// // // //   // Serial.println("\n=== ESP32 MASTER START ===");

// // // //   initializeSlaves();

// // // //   WiFi.softAP(AP_SSID, AP_PASS);
// // // //   Serial.print("AP IP: ");
// // // //   Serial.println(WiFi.softAPIP());

// // // //   WiFi.mode(WIFI_AP_STA);
// // // //   WiFi.setHostname("master");
// // // //   WiFi.begin(STA_SSID, STA_PASS);
// // // //   Serial.print("Connecting");
// // // //   unsigned long start = millis();
// // // //   while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
// // // //     delay(300);
// // // //     Serial.print(".");
// // // //   }
// // // //   if (WiFi.status() == WL_CONNECTED) {
// // // //     Serial.println("\nWiFi OK: " + WiFi.localIP().toString());
// // // //     configTime(0, 0, "pool.ntp.org");
// // // //   }


// // // //   if (MDNS.begin("master")) {
// // // //     MDNS.addService("http", "tcp", 80);
// // // //     Serial.println("mDNS: http://master.local");
// // // //   } else {
// // // //     Serial.println("mDNS failed to start");
// // // //   }
// // // //   server.on("/submit", HTTP_POST, handleSubmit);
// // // //   server.on("/", HTTP_GET, []() { 
// // // //     // printSlaveStatus();
// // // //     server.send(200, "text/html", buildIndexPage()); 
// // // //   });
// // // //   server.on("/data", HTTP_GET, []() { server.send(200, "application/json", buildDataJSON()); });
// // // //   server.on("/settings", HTTP_GET, handleSettings);
// // // //   server.on("/sendmotor", HTTP_GET, handleSendMotorConfig);
// // // //   server.on("/readparams", HTTP_GET, handleReadMotorParams);
// // // //   // server.on("/trigger", HTTP_GET, handleTrigger);
// // // //   server.on("/start", HTTP_GET, handleStart);
// // // //   server.on("/stop", HTTP_GET, handleStop);
// // // //   server.on("/reset", HTTP_GET, handleReset);
// // // //   server.on("/saveserial", handleSaveSerial); 
// // // //   server.on("/sendtosheet", handleSendToSheet);
// // // //   server.on("/assign-serials-bulk", HTTP_POST, handleAssignSerialsBulk);
// // // //   server.on("/sendmotor-broadcast", HTTP_POST, handleSendMotorBroadcast);
// // // //   server.on("/start-all-online", HTTP_POST, handleStartAllOnline);
// // // //   server.on("/stop-all-online", HTTP_POST, handleStopAllOnline);
// // // //   server.on("/sheet-then-stop-all-online", HTTP_POST, handleSheetThenStopAllOnline);
  
// // // //   server.begin();
// // // //   // Serial.println("Server started!");
// // // // }

// // // void setup() {
// // //   Serial.begin(115200);
// // //   delay(500);

// // //   initializeSlaves();

// // //   // FIXED: AP first with MAX 8 CLIENTS (was default 4)
// // //   WiFi.mode(WIFI_AP_STA);
// // //   WiFi.softAPConfig(IPAddress(192,168,4,1), IPAddress(192,168,4,1), IPAddress(255,255,255,0));
// // //   WiFi.softAP(AP_SSID, AP_PASS, 1, 0, 8);  // ← CHANNEL 1, HIDDEN 0, MAX_CLIENTS 8
  
// // //   Serial.print("AP IP: ");
// // //   Serial.println(WiFi.softAPIP());

// // //   // STA connection
// // //   WiFi.setHostname("master");
// // //   WiFi.begin(STA_SSID, STA_PASS);
// // //   Serial.print("Connecting");
// // //   unsigned long start = millis();
// // //   while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
// // //     delay(300);
// // //     Serial.print(".");
// // //   }
// // //   if (WiFi.status() == WL_CONNECTED) {
// // //     Serial.println("\nWiFi OK: " + WiFi.localIP().toString());
// // //     configTime(0, 0, "pool.ntp.org");
// // //   }

// // //   if (MDNS.begin("master")) {
// // //     MDNS.addService("http", "tcp", 80);
// // //     Serial.println("mDNS: http://master.local");
// // //   } else {
// // //     Serial.println("mDNS failed to start");
// // //   }

// // //   // All your existing routes
// // //   server.on("/submit", HTTP_POST, handleSubmit);
// // //   server.on("/", HTTP_GET, []() { server.send(200, "text/html", buildIndexPage()); });
// // //   server.on("/data", HTTP_GET, []() { server.send(200, "application/json", buildDataJSON()); });
// // //   server.on("/settings", HTTP_GET, handleSettings);
// // //   server.on("/sendmotor", HTTP_GET, handleSendMotorConfig);
// // //   server.on("/readparams", HTTP_GET, handleReadMotorParams);
// // //   server.on("/start", HTTP_GET, handleStart);
// // //   server.on("/stop", HTTP_GET, handleStop);
// // //   server.on("/reset", HTTP_GET, handleReset);
// // //   server.on("/saveserial", handleSaveSerial); 
// // //   server.on("/sendtosheet", handleSendToSheet);
// // //   server.on("/assign-serials-bulk", HTTP_POST, handleAssignSerialsBulk);
// // //   server.on("/sendmotor-broadcast", HTTP_POST, handleSendMotorBroadcast);
// // //   server.on("/start-all-online", HTTP_POST, handleStartAllOnline);
// // //   server.on("/stop-all-online", HTTP_POST, handleStopAllOnline);
// // //   server.on("/sheet-then-stop-all-online", HTTP_POST, handleSheetThenStopAllOnline);
  
// // //   server.begin();
// // //   Serial.println("Server started! Max 8 slave connections.");
// // // }


// // // void debugPrintSlots() {
// // //   static unsigned long lastPrint = 0;
// // //   unsigned long now = millis();
// // //   if (now - lastPrint < 1000) return;   // once per second
// // //   lastPrint = now;

// // //   Serial.println("---- SLOT SNAPSHOT ----");
// // //   for (auto &s : slaves) {
// // //     StaticJsonDocument<2048> doc;
// // //     DeserializationError err = deserializeJson(doc, s.rawJson);
// // //     bool online = (!err && s.rawJson.length() > 0);

// // //     Serial.print("ID ");
// // //     Serial.print(s.id);
// // //     Serial.print(" | len=");
// // //     Serial.print(s.rawJson.length());
// // //     Serial.print(" | parse=");
// // //     Serial.print(err.c_str());
// // //     Serial.print(" | online=");
// // //     Serial.println(online ? "YES" : "NO");
// // //   }
// // //   Serial.println("-----------------------");
// // // }


// // // void loop() {
// // //   server.handleClient();
// // //   debugPrintSlots();
// // // }



// // #include <dummy.h>
// // #include <WiFi.h>
// // #include <WebServer.h>
// // #include <HTTPClient.h>
// // #include <ArduinoJson.h>
// // #include <vector>
// // #include <ESPmDNS.h>

// // // --------- USER CONFIG ----------
// // const char* STA_SSID = "HEXMOTO_OFFICE2G";
// // const char* STA_PASS = "Hexmoto*Finance#1";

// // // const char* STA_SSID = "Hexmoto_EXT";
// // // const char* STA_PASS = "HEX@12345678";

// // const char* AP_SSID  = "MasterAP";                
// // const char* AP_PASS  = "masterap123";             

// // // const char* GOOGLE_SHEETS_URL = "";
// // const char* GOOGLE_SHEETS_URL = "https://script.google.com/macros/s/AKfycbwGfYebBCZoxZOrvvkVCgrW0WTG1WyFQLjJ8R_h39DHdGdpMt8ykG5gGxN3l92l0NwqBA/exec";

// // WebServer server(80);

// // // ---------- SLAVE IDS ----------
// // const int TOTAL_SLAVES = 10;
// // String SLAVE_IDS[] = {"01", "02", "03", "04", "05", "06", "07", "08", "09", "10"};

// // // ---------- Fault Names Mapping ----------
// // String getFaultName(int faultCode) {
// //   switch(faultCode) {
// //     case 0: return "NO Fault";
// //     case 1: return "DC UV Fault";
// //     case 2: return "DC OV Fault";
// //     case 3: return "OC in Run";
// //     case 4: return "Inverse OL";
// //     case 5: return "Over Temp";
// //     case 6: return "Output SC";
// //     case 7: return "Earth Fault";
// //     case 8: return "Unbalance";
// //     case 9: return "EXT 1 FLT";
// //     case 10: return "Phase Fail";
// //     case 11: return "COMM Fail";
// //     case 12: return "SURGE PV";
// //     case 13: return "Drive OFF";
// //     case 14: return "Motor Stall";
// //     case 15: return "Over Speed";
// //     case 16: return "EXT 2 FLT";
// //     case 17: return "Load DisCntd";
// //     case 18: return "DRY RUN!";
// //     case 19: return "WATER Level";
// //     case 20: return "CONTROL Err";
// //     case 21: return "DC LOW";
// //     case 22: return "DC HIGH";
// //     default: return "Unknown Fault";
// //   }
// // }

// // // ---------- Motor Type Name Mapping ----------
// // String getMotorTypeName(const String &motorType) {
// //   if (motorType == "MOTOR 1") return "PMSM";
// //   if (motorType == "MOTOR 2") return "ACIM";
// //   if (motorType == "MOTOR 3") return "CHOKE";
// //   return motorType; // Return as-is if unknown
// // }

// // // ---------- Slave Data Structure ----------
// // struct SlaveData {
// //   String id;
// //   String ip;
// //   String DriveSerialNumber;          // ← Serial number stored here!
// //   String lastUpdate;
// //   String rawJson;
// //   String gs_status;
// //   unsigned long runStartTime;
// //   unsigned long totalRunTime;
// //   bool wasRunning;
// //   String serialNumber;
// //   String motorType;
// //   String motorHP;
// //   uint16_t freqMax;
// //   uint16_t controlType;
// //   uint16_t ratedVoltage;
// //   bool paramsValid;
// // };

// // std::vector<SlaveData> slaves;

// // // ---------- Initialize All Slaves ----------
// // void initializeSlaves() {
// //   for (int i = 0; i < TOTAL_SLAVES; i++) {
// //     SlaveData s;
// //     s.id = SLAVE_IDS[i];
// //     s.ip = "";
// //     s.lastUpdate = "";
// //     s.rawJson = "";
// //     s.gs_status = "N/A";
// //     s.runStartTime = 0;
// //     s.totalRunTime = 0;
// //     s.wasRunning = false;
// //     s.serialNumber = "";
// //     s.DriveSerialNumber ="";
// //     s.motorType = "MOTOR 1";
// //     s.motorHP = "1";
// //     s.freqMax = 0;
// //     s.controlType = 0;
// //     s.ratedVoltage = 0;
// //     s.paramsValid = false;
// //     slaves.push_back(s);
// //   }
// //   // Serial.println("Initialized " + String(TOTAL_SLAVES) + " slave placeholders");
// // }


// // // ---------- Find or Create Slave ----------
// // SlaveData* findOrCreateSlave(const String &id, const String &ip = "") {
// //   for (auto &s : slaves) {
// //     if (s.id == id) {
// //       if (ip.length() > 0) s.ip = ip;
// //       return &s;
// //     }
// //   }
// //   // Serial.println("WARNING: Slave ID '" + id + "' not found in predefined list!");
// //   return nullptr;
// // }


// // // ---------- Time Utility ----------
// // String nowISO() {
// //   time_t t = time(nullptr);
// //   struct tm *tm = localtime(&t);
// //   char buf[64];
// //   if (tm) strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
// //   else strcpy(buf, "unknown");
// //   return String(buf);
// // }

// // // ---------- Format Run Time (MM:SS) ----------
// // String formatRunTime(unsigned long seconds) {
// //   unsigned long minutes = seconds / 60;
// //   unsigned long secs = seconds % 60;
// //   char buf[8];
// //   sprintf(buf, "%02lu:%02lu", minutes, secs);
// //   return String(buf);
// // }

// // // ---------- Flatten JSON ----------
// // String flattenJSON(const String &input) {
// //   StaticJsonDocument<2048> inDoc;
// //   DeserializationError err = deserializeJson(inDoc, input);
// //   if (err) return input;

// //   StaticJsonDocument<2048> flat;
// //   for (JsonPair kv : inDoc.as<JsonObject>()) {
// //     if (String(kv.key().c_str()) != "drive_data") {
// //       flat[kv.key()] = kv.value();
// //     }
// //   }

// //   if (inDoc.containsKey("drive_data")) {
// //     JsonObject data = inDoc["drive_data"].as<JsonObject>();
// //     for (JsonPair kv : data) {
// //       flat[kv.key()] = kv.value();
// //     }
// //   }

// //   String output;
// //   serializeJson(flat, output);
// //   return output;
// // }


// // void handleSaveSerial() {
// //   if (!server.hasArg("id") || !server.hasArg("serial")) {
// //     // Serial.println("✗ Missing parameters");
// //     server.send(400, "text/plain", "Missing parameters");
// //     return;
// //   }
  
// //   String sid = server.arg("id");
// //   String serial = server.arg("serial");
  
// //   // Store in master
// //   bool found = false;
// //   for (auto &s : slaves) {
// //     if (s.id == sid) {
// //       s.serialNumber = serial;
// //       s.DriveSerialNumber = serial;
// //       // Serial.println("Assined Serial number is : " + s.DriveSerialNumber);
// //       // Serial.println("✓ Serial number saved successfully in master");
// //       // Serial.println("=============================");
// //       found = true;
// //       break;
// //     }
// //   }
  
// //   if (!found) {
// //     // Serial.println("✗ Slave not found in list");
// //     // Serial.println("=============================");
// //     server.send(404, "text/plain", "Slave not found");
// //     return;
// //   }
  
// //   server.send(200, "text/plain", "Serial number saved");
// // }

// // // // ---------- Handle POST from Slave ----------
// // // void handleSubmit() {
// // //   if (server.method() != HTTP_POST) {
// // //     server.send(405, "text/plain", "Method Not Allowed");
// // //     return;
// // //   }

// // //   String body = server.arg("plain");
// // //   if (body.isEmpty()) {
// // //     server.send(400, "text/plain", "Empty body");
// // //     return;
// // //   }

// // //   StaticJsonDocument<1024> doc;
// // //   DeserializationError err = deserializeJson(doc, body);
// // //   String sid;
  
// // //   if (!err && doc.containsKey("slave_id")) {
// // //     sid = String((const char*)doc["slave_id"]);
    
// // //     if (sid.startsWith("slave-")) {
// // //       String numPart = sid.substring(6);
// // //       int num = numPart.toInt();
// // //       sid = (num < 10) ? "0" + String(num) : String(num);
// // //     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
// // //       sid = "0" + sid;
// // //     }
// // //   } else {
// // //     sid = server.client().remoteIP().toString();
// // //   }

// // //   // Serial.println("\n=== Received data from Slave: " + sid + " ===");

// // //   String slaveIP = server.client().remoteIP().toString();
// // //   SlaveData* rec = findOrCreateSlave(sid, slaveIP);
  
// // //   if (rec) {
// // //     rec->lastUpdate = nowISO();
// // //     rec->rawJson = body;
    
// // //     if (!err) {
// // //       JsonObject d = doc["drive_data"];
// // //       int motorFreq = (int)d["Motor_Run_Freq"];
// // //       bool isRunning = (motorFreq > 0);
      
// // //       unsigned long now = millis() / 1000;
      
// // //       if (isRunning && !rec->wasRunning) {
// // //         rec->runStartTime = now;
// // //         rec->wasRunning = true;
// // //       } else if (!isRunning && rec->wasRunning) {
// // //         if (rec->runStartTime > 0) {
// // //           rec->totalRunTime += (now - rec->runStartTime);
// // //         }
// // //         rec->wasRunning = false;
// // //         rec->runStartTime = 0;
// // //       }
// // //     }
    
// // //     // Serial.println("✓ Updated slave " + sid);
// // //   }

// // //   String flatJson = flattenJSON(body);

// // //   String gsStatus = "NOT SENT";
// // //   if (String(GOOGLE_SHEETS_URL).length() > 10) {
// // //     HTTPClient http;
// // //     http.begin(GOOGLE_SHEETS_URL);
// // //     http.addHeader("Content-Type", "application/json");
// // //     int httpCode = http.POST(flatJson);
// // //     if (httpCode > 0) {
// // //       String payload = http.getString();
// // //       gsStatus = (httpCode >= 200 && httpCode < 300) ? String("OK ") + String(httpCode) : String("ERR ") + String(httpCode);
// // //     } else {
// // //       gsStatus = String("HTTP_FAIL: ") + http.errorToString(httpCode);
// // //     }
// // //     http.end();
// // //   }

// // //   if (rec) rec->gs_status = gsStatus;

// // //   StaticJsonDocument<256> resp;
// // //   resp["status"] = "received";
// // //   resp["slave"] = sid;
// // //   String respStr;
// // //   serializeJson(resp, respStr);
// // //   server.send(200, "application/json", respStr);
// // // }

// // // ---------- Handle POST from Slave ----------
// // // void handleSubmit() {
// // //   if (server.method() != HTTP_POST) {
// // //     server.send(405, "text/plain", "Method Not Allowed");
// // //     return;
// // //   }

// // //   String body = server.arg("plain");
// // //   if (body.isEmpty()) {
// // //     server.send(400, "text/plain", "Empty body");
// // //     return;
// // //   }

// // //   // Bigger doc to avoid overflow when 5+ slaves or more fields
// // //   StaticJsonDocument<2048> doc;
// // //   DeserializationError err = deserializeJson(doc, body);

// // //   String sid;

// // //   if (!err && doc.containsKey("slave_id")) {
// // //     sid = String((const char*)doc["slave_id"]);

// // //     // Debug: see what is coming
// // //     Serial.println("\n=== HANDLE SUBMIT ===");
// // //       Serial.print("Body: ");
// // //       Serial.println(body);  
// // //     // Serial.print("Raw slave_id: ");
// // //     // Serial.println(sid);

// // //     // Normalization for forms like "slave-1", "1"
// // //     if (sid.startsWith("slave-")) {
// // //       String numPart = sid.substring(6);
// // //       int num = numPart.toInt();
// // //       sid = (num < 10) ? "0" + String(num) : String(num);
// // //     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
// // //       sid = "0" + sid;
// // //     }
// // //   } else {
// // //     if (err) {
// // //       Serial.print("JSON ERROR in handleSubmit: ");
// // //       Serial.println(err.c_str());
// // //     }
// // //     sid = server.client().remoteIP().toString();
// // //   }



// // //   Serial.print("Normalized SID: ");
// // //   Serial.println(sid);

// // //   String slaveIP = server.client().remoteIP().toString();
// // //   SlaveData* rec = findOrCreateSlave(sid, slaveIP);

// // //   if (!rec) {
// // //     Serial.println("WARNING: Slave ID not found in predefined list!");
// // //   }

// // //   if (rec) {
// // //     rec->lastUpdate = nowISO();
// // //     rec->rawJson = body;

// // //   Serial.print("Slot ");
// // //   Serial.print(rec->id);
// // //   Serial.print(" rawJson len = ");
// // //   Serial.println(rec->rawJson.length());

// // //     if (!err) {
// // //       JsonObject d = doc["drive_data"];
// // //       int motorFreq = (int)d["Motor_Run_Freq"];
// // //       bool isRunning = (motorFreq > 0);

// // //       unsigned long now = millis() / 1000;

// // //       if (isRunning && !rec->wasRunning) {
// // //         rec->runStartTime = now;
// // //         rec->wasRunning = true;
// // //       } else if (!isRunning && rec->wasRunning) {
// // //         if (rec->runStartTime > 0) {
// // //           rec->totalRunTime += (now - rec->runStartTime);
// // //         }
// // //         rec->wasRunning = false;
// // //         rec->runStartTime = 0;
// // //       }
// // //     }

// // //     Serial.println("✓ Updated slave " + sid);
// // //   }

// // //   // --------- IMPORTANT CHANGE ----------
// // //   // Remove per-submit Google Sheets POST to avoid blocking other slaves.
// // //   // All sheet logging should be done from your explicit "Send to Sheet"
// // //   // or "/sheet-then-stop-all-online" endpoint using stored rec->rawJson.

// // //   String gsStatus = "NOT SENT";
// // //   if (rec) rec->gs_status = gsStatus;
// // //   // -------------------------------------

// // //   StaticJsonDocument<512> resp;
// // //   resp["status"] = "received";
// // //   resp["slave"] = sid;
// // //   String respStr;
// // //   serializeJson(resp, respStr);
// // //   server.send(200, "application/json", respStr);
// // // }

// // // ---------- Handle POST from Slave ----------
// // void handleSubmit() {
// //   if (server.method() != HTTP_POST) {
// //     server.send(405, "text/plain", "Method Not Allowed");
// //     return;
// //   }

// //   String body = server.arg("plain");
// //   if (body.isEmpty()) {
// //     server.send(400, "text/plain", "Empty body");
// //     return;
// //   }

// //   Serial.println("\n=== HANDLE SUBMIT ===");
// //   Serial.print("Body: ");
// //   Serial.println(body);

// //   // Bigger doc to avoid overflow when many fields
// //   StaticJsonDocument<2048> doc;
// //   DeserializationError err = deserializeJson(doc, body);

// //   String sid;

// //   if (!err && doc.containsKey("slave_id")) {
// //     sid = String((const char*)doc["slave_id"]);

// //     Serial.print("Raw slave_id: ");
// //     Serial.println(sid);

// //     // Normalize forms like "slave-1" or "1" to "01"
// //     if (sid.startsWith("slave-")) {
// //       String numPart = sid.substring(6);
// //       int num = numPart.toInt();
// //       sid = (num < 10) ? "0" + String(num) : String(num);
// //     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
// //       sid = "0" + sid;
// //     }
// //   } else {
// //     if (err) {
// //       Serial.print("JSON ERROR in handleSubmit: ");
// //       Serial.println(err.c_str());
// //     }
// //     sid = server.client().remoteIP().toString();
// //   }

// //   Serial.print("Normalized SID: ");
// //   Serial.println(sid);

// //   String slaveIP = server.client().remoteIP().toString();
// //   SlaveData* rec = findOrCreateSlave(sid, slaveIP);

// //   if (!rec) {
// //     Serial.println("WARNING: Slave ID not found in predefined list!");
// //   }

// //   if (rec) {
// //     rec->lastUpdate = nowISO();
// //     rec->rawJson = body;

// //     Serial.print("Slot ");
// //     Serial.print(rec->id);
// //     Serial.print(" rawJson len = ");
// //     Serial.println(rec->rawJson.length());

// //     if (!err) {
// //       JsonObject d = doc["drive_data"];
// //       int motorFreq = (int)d["Motor_Run_Freq"];
// //       bool isRunning = (motorFreq > 0);

// //       unsigned long now = millis() / 1000;

// //       if (isRunning && !rec->wasRunning) {
// //         rec->runStartTime = now;
// //         rec->wasRunning = true;
// //       } else if (!isRunning && rec->wasRunning) {
// //         if (rec->runStartTime > 0) {
// //           rec->totalRunTime += (now - rec->runStartTime);
// //         }
// //         rec->wasRunning = false;
// //         rec->runStartTime = 0;
// //       }
// //     }

// //     Serial.println("✓ Updated slave " + sid);
// //   }

// //   // No per-submit Google Sheets call here; sheet logging is done elsewhere.
// //   String gsStatus = "NOT SENT";
// //   if (rec) rec->gs_status = gsStatus;

// //   StaticJsonDocument<256> resp;
// //   resp["status"] = "received";
// //   resp["slave"] = sid;
// //   String respStr;
// //   serializeJson(resp, respStr);
// //   server.send(200, "application/json", respStr);
// // }


// // // ---------- Handle Settings Update ----------
// // void handleSettings() {
// //   if (!server.hasArg("id") || !server.hasArg("serial") || !server.hasArg("motor") || !server.hasArg("hp")) {
// //     server.send(400, "text/plain", "Missing parameters");
// //     return;
// //   }
  
// //   String sid = server.arg("id");
// //   String serial = server.arg("serial");
// //   String motor = server.arg("motor");
// //   String hp = server.arg("hp");
  
// //   for (auto &s : slaves) {
// //     if (s.id == sid) {
// //       s.serialNumber = serial;
// //       s.motorType = motor;
// //       s.motorHP = hp;
// //       // Serial.println("Settings updated for " + sid);
// //       server.send(200, "text/plain", "OK");
// //       return;
// //     }
// //   }
// //   server.send(404, "text/plain", "Not found");
// // }

// // void handleSendMotorConfig() {
// //   if (!server.hasArg("id") || !server.hasArg("motor") || !server.hasArg("hp")) {
// //     server.send(400, "text/plain", "Missing parameters");
// //     return;
// //   }
  
// //   String sid = server.arg("id");
// //   String motor = server.arg("motor");
// //   String hp = server.arg("hp");
  
// //   // Serial.println("\n=== Send Motor Config ===");
// //   // Serial.println("Slave ID: " + sid);
  
// //   String slaveIP = "";
// //   for (auto &s : slaves) {
// //     if (s.id == sid && s.ip.length() > 0) {
// //       slaveIP = s.ip;
// //       s.motorType = motor;
// //       s.motorHP = hp;
// //       Serial.println("Found slave IP: " + slaveIP);
// //       break;
// //     }
// //   }
  
// //   if (slaveIP.length() == 0) {
// //     Serial.println("ERROR: Slave not found or offline");
// //     server.send(404, "text/plain", "Slave offline or not found");
// //     return;
// //   }
  
// //   HTTPClient http;
// //   String url = "http://" + slaveIP + "/setmotor?motor=" + encodeURIComponent(motor) + "&hp=" + hp;
// //   // Serial.println("Sending to: " + url);
  
// //   http.begin(url);
// //   http.setTimeout(5000);
  
// //   // Serial.println("Waiting for response...");
// //   int code = http.GET();
// //   // Serial.println("HTTP Code: " + String(code));
  
// //   String response = "";
// //   if (code > 0) {
// //     response = http.getString();
// //     // Serial.println("Response: " + response);
// //   } else {
// //     // Serial.println("HTTP Error: " + http.errorToString(code));
// //     return;
// //   }
  
// //   http.end();
  
// //   if (code == 200) {
// //     server.send(200, "text/plain", "response");
// //   } else {
// //     server.send(500, "text/plain", "Failed: HTTP " + String(code) + " - " + http.errorToString(code));
// //   }
// // }


// // // Helper function to URL encode
// // String encodeURIComponent(String str) {
// //   String encoded = "";
// //   char c;
// //   for (int i = 0; i < str.length(); i++) {
// //     c = str.charAt(i);
// //     if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
// //       encoded += c;
// //     } else if (c == ' ') {
// //       encoded += "%20";
// //     } else {
// //       char buf[4];
// //       sprintf(buf, "%%%02X", c);
// //       encoded += buf;
// //     }
// //   }
// //   return encoded;
// // }

// // // ---------- Handle Read Motor Params from Slave ----------
// // void handleReadMotorParams() {
// //   if (!server.hasArg("id")) {
// //     server.send(400, "application/json", "{\"error\":\"Missing id\"}");
// //     return;
// //   }
  
// //   String sid = server.arg("id");
  
// //   String slaveIP = "";
// //   SlaveData* slaveData = nullptr;
  
// //   for (auto &s : slaves) {
// //     if (s.id == sid && s.ip.length() > 0) {
// //       slaveIP = s.ip;
// //       slaveData = &s;
// //       break;
// //     }
// //   }
  
// //   if (slaveIP.length() == 0) {
// //     server.send(404, "application/json", "{\"error\":\"Slave offline\"}");
// //     return;
// //   }
  
// //   HTTPClient http;
// //   String url = "http://" + slaveIP + "/getparams";
// //   // Serial.println("Reading motor params from: " + url);
// //   http.begin(url);
// //   // http.setTimeout(3000);
// //   http.setTimeout(3000);
// //   int code = http.GET();
// //   String response = http.getString();
// //   http.end();
  
// //   // Serial.println("Response code: " + String(code));
// //   // Serial.println("Response body: " + response);
  
// //   if (code == 200 && slaveData) {
// //     // Parse and store the parameters
// //     StaticJsonDocument<1024> doc;
// //     DeserializationError err = deserializeJson(doc, response);
    
// //     if (!err && doc.containsKey("success") && doc["success"]) {
// //       slaveData->freqMax = doc["freqMax"] | 0;
// //       slaveData->controlType = doc["controlType"] | 0;
// //       slaveData->ratedVoltage = doc["ratedVoltage"] | 0;
// //       slaveData->paramsValid = true;
      

// //     } else {
// //       // Serial.println("✗ Failed to parse JSON or success=false");
// //       return;
// //     }
    
// //     server.send(200, "application/json", response);
// //   } else {
// //     // Serial.println("✗ HTTP request failed");
// //     server.send(500, "application/json", "{\"error\":\"Failed to read\"}");
// //   }
// // }


// // // ---------- Send Command to Slave ----------
// // void handleCommand(const String &cmd) {
// //   if (!server.hasArg("id")) {
// //     server.send(400, "text/plain", "Missing ID");
// //     return;
// //   }
// //   String sid = server.arg("id");

// //   for (auto &s : slaves) {
// //     if (s.id == sid && s.ip.length() > 0) {
// //       HTTPClient http;
// //       String url = "http://" + s.ip + "/" + cmd;
// //       http.begin(url);
// //       int code = http.GET();
// //       http.end();
// //       server.send(200, "text/plain", "OK");
// //       return;
// //     }
// //   }
// //   server.send(404, "text/plain", "Not found");
// // }

// // // void handleTrigger() { handleCommand("trigger"); }
// // void handleStart()   { handleCommand("start"); }
// // void handleStop()    { handleCommand("stop"); }

// // void handleReset() {
// //   if (!server.hasArg("id")) {
// //     server.send(400, "text/plain", "Missing id");
// //     return;
// //   }

// //   String sid = server.arg("id");

// //   // Find slave and reset runtime
// //   bool found = false;
// //   for (auto &s : slaves) {
// //     if (s.id == sid) {
// //       // Reset runtime counters
// //       s.totalRunTime = 0;
// //       s.runStartTime = 0;
// //       s.wasRunning = false;
// //       // Serial.println("✓ Runtime reset to 00:00 for slave " + sid);
// //       found = true;
// //       break;
// //     }
// //   }

// //   if (found) {
// //     server.send(200, "text/plain", "Runtime reset");
// //   } else {
// //     // Serial.println("✗ Slave not found");
// //     server.send(404, "text/plain", "Slave not found");
// //   }
  
// // }

// // // :root{
// // //   --panel-bg:#7fa9b8; --display-bg:#000080; --led-color:#ffff00; --led-glow:#ff4400;
// // //   --label-bg:rgba(255,255,255,0.85); --label-text:#000080; --card-bg:#a8c5d1;
// // //   --border-metal:#2c3e50; --fault-color:#ff0000
// // // }

// // String buildIndexPage() {
// //   String html = "<!doctype html><html><head><meta charset='utf-8'><title>ESP32 Master</title>";
// //   html += R"rawliteral(
// // <style>
// // @import url('https://fonts.googleapis.com/css2?family=Rajdhani:wght@500;700&display=swap');

// // :root{
// //   --border-metal:#2c3e50; --fault-color:#ff0000
// // }

// // body{font-family:'Segoe UI',Arial,sans-serif;background:linear-gradient(135deg,#051f3b 0%,#7fa9b8 100%);margin:0;padding:20px;display:flex;flex-direction:column;align-items:center;min-height:100vh}
// // .panel{width:95%;max-width:1400px}
// // h1{text-align:center;color:#1a3a4a;text-shadow:2px 2px 4px rgba(255, 255, 255, 0.2);font-size:28px;margin-bottom:12px}

// // /* Collapsible toolbars */
// // .toolbar-wrap{
// //   width:100%; box-sizing:border-box; margin:8px 0 12px 0;
// //   border:3px solid #06c; border-radius:12px; overflow:hidden;
// //   background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);
// //   box-shadow:0 6px 22px rgba(0,102,204,0.18)
// // }
// // .toolbar-head{ display:flex; align-items:center; justify-content:space-between; padding:8px 12px; background:#e9f2ff; border-bottom:1px solid #cfe3ff }
// // .toolbar-toggle{
// //   background:#06c; color:#fff; border:none; border-radius:6px;
// //   font-size:12px; font-weight:800; cursor:pointer; padding:6px 10px
// // }
// // .toolbar-body{ padding:12px 14px }
// // .toolbar-body.hidden{ display:none }

// // /* Toolbar content elements */
// // .toolbar-row{display:flex;gap:10px;flex-wrap:wrap;align-items:flex-end}
// // .tfield{display:flex;flex-direction:column;gap:4px}
// // .tlabel{font-size:13px;font-weight:900;color:#495057;text-transform:uppercase;letter-spacing: 0.06em;}
// // .tselect,.tinput{padding:6px 8px;border:2px solid #ced4da;border-radius:6px;font-size:13px;min-width:100px}
// // .tgenerated{
// //   background:#e9ecef; font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif;font-size:26px;font-weight:900;color:#06c;
// //   letter-spacing:2px;text-align:center;border:2px solid #ced4da;border-radius:8px;padding:8px 10px;min-width:260px
// // }
// // .tbtn{padding: 8px 12px;border:none;border-radius:8px;font-size:12px;font-weight:900;color:#fff;cursor:pointer;letter-spacing: 0.04em}
// // .tbtn-assign{background:#28a745}
// // .tbtn-motor{background:#ff8c00}

// // /* Local sheet buttons styling */
// // .tbtn[onclick*="appendToLocalSheet"] { background: #28a745 !important; }
// // .tbtn[onclick*="downloadCurrentLog"] { background: #17a2b8 !important; }
// // .tbtn[onclick*="clearLog"] { background: #6c757d !important; font-size: 11px; }

// // /* Grid and Cards */
// // .grid{display:block;padding:8px 10px}
// // .slave-card{
// //   position:relative;width:100%;margin:14px 0;border:2px solid var(--border-metal);border-radius:8px;
// //   background:linear-gradient(180deg, rgba(168,197,209,0.55) 0%, rgba(168,197,209,0.35) 100%);
// //   padding:18px 18px 18px 82px; box-sizing:border-box;
// //   box-shadow: inset 0 1px 0 rgba(255,255,255,0.35), 0 2px 8px rgba(0,0,0,0.08)
// // }
// // .slave-card::before{
// //   content: attr(data-slave-id); position:absolute; left:18px; top:14px;
// //   width:36px;height:20px;border:2px solid var(--border-metal);border-radius:4px;
// //   display:flex;align-items:center;justify-content:center;font-weight:700;font-size:11px;color:#1a3a4a;background:#fff
// // }

// // /* When excluded, show wrong mark instead of ID */
// // .slave-card.excluded::before {
// //   content: "✖";          /* or "X" or "❌" */
// //   background: #ffdddd;
// //   color: #a22;
// // }
// // .row-inner{border:2px solid var(--border-metal); border-radius:10px;background:#eaf3ff; padding:10px 12px;box-shadow: inset 0 1px 0 rgba(255,255,255,0.6)}

// // /* Single-line metrics */
// // .meter-strip{
// //   background:linear-gradient(180deg,#000080 0%, #001b8a 100%);
// //   border:2px solid var(--border-metal); border-radius:10px;
// //   padding:6px 8px; display:flex; align-items:center; gap:8px; flex-wrap:nowrap; justify-content:space-between;
// //   box-shadow: inset 0 0 12px rgba(0,0,0,0.45); margin-bottom:10px
// // }
// // .meter-pill{
// //   background:linear-gradient(180deg,#0013c0 0%, #00108f 100%);
// //   border:2px solid var(--border-metal); border-radius:8px;
// //   padding:6px 8px; flex: 1 1 0; min-width: 0; max-width: 20%; color:#fff;
// //   display:flex; flex-direction:column; align-items:center; box-shadow: inset 0 0 10px rgba(0,0,0,0.35)
// // }
// // .pill-title{ font-size:10px; font-weight:900; text-transform:uppercase; letter-spacing:0.5px }
// // .pill-row{ display:flex; gap:4px; align-items:baseline; margin-top:1px }
// // .pill-val{
// //   font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif; font-size:26px; font-weight:700; color:var(--led-color); letter-spacing: 0.04em; line-height: 1;
// //   text-shadow:none, 0 0 1px #fff3
// // }
// // .pill-unit{ font-size:16px; font-weight:900; opacity:0.9 }

// // /* Info + buttons */
// // .row-info{ display:grid; grid-template-columns:1.2fr 1fr; gap:14px; align-items:start }
// // .info-grid{ display:grid; grid-template-columns:1fr 1fr; gap:8px }

// // /* Compact inline meta row */
// // .info-inline{
// //   background:rgba(255,255,255,0.6);
// //   border:1px solid #b8c6d0;
// //   border-radius:6px;
// //   padding:6px 8px;
// //   display:flex;
// //   align-items:center;
// //   gap:10px;
// //   font-size:12px;
// //   font-weight:700;
// //   color:#1a3a4a;
// // }
// // .info-inline .meta{ display:flex; align-items:baseline; gap:6px; white-space:nowrap }
// // .info-inline .sep{ opacity:0.6 }

// // /* Micro buttons */
// // .micro-buttons{ display:flex; gap:8px; flex-wrap:wrap; justify-content:flex-end }
// // .micro{
// //   padding:6px 10px; font-size:11px; font-weight:900; border-radius:6px; border:2px solid var(--border-metal);
// //   color:#fff; cursor:pointer; box-shadow: inset 0 1px 0 rgba(255,255,255,0.25), 0 2px 6px rgba(0,0,0,0.15)
// // }
// // .micro-start{ background:#28a745 } .micro-stop{ background:#ff8c00 } .micro-reset{ background:#06c } .micro-settings{ background:#6c757d }
// // .micro:hover{ transform:translateY(-1px) } .micro:active{ transform:translateY(1px) }

// // /* Overlays, toasts, state */
// // .fault-overlay,.stop-overlay{
// //   position:absolute; z-index:110; left:0; right:0; top:0; bottom:0; border-radius:10px;   padding:12px; border-radius:10px;
// //   display:none;
// //   overflow:auto;           /* scroll if content is taller than card */
// // }
// // .fault-overlay{ background:linear-gradient(135deg,#ff5555 0%,#ff0000 100%); border:3px solid #8b0000; display:none; overflow:auto; box-shadow:0 8px 25px rgba(255,0,0,0.6) }
// // .fault-overlay.show{display:flex;flex-direction:column;align-items:center;justify-content:center}
// // .fault-header{text-align:center;margin-bottom:10px} .fault-icon{font-size:40px;margin-bottom:8px}
// // .fault-title{font-size:18px;font-weight:bold;color:#fff;text-transform:uppercase;text-shadow:2px 2px 4px rgba(0,0,0,0.3)}
// // .fault-details{background:rgba(255,255,255,0.95);border-radius:8px;padding:12px;margin:10px 0;width:100%;max-width:520px}
// // .fault-info{display:flex;justify-content:space-between;margin:8px 0;font-size:14px}
// // .fault-label{font-weight:bold;color:#333} .fault-value{color:#f00;font-weight:900;font-size:16px}
// // .fault-ack-btn{width:100%;max-width:520px;padding:10px;background:#fff;color:#f00;border:3px solid #f00;border-radius:8px;font-weight:bold;font-size:14px;cursor:pointer;margin-top:10px;text-transform:uppercase}

// // .stop-overlay{ background:rgba(0,0,0,0.55); backdrop-filter:blur(2px); border:2px solid #ff8c00; display:none; align-items:center; justify-content:center }
// // .stop-overlay.show{ display:flex }
// // .stop-overlay-content{
// //   background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%); border:4px solid #ff8c00; border-radius:12px;
// //   padding:14px; width:100%; max-width:520px; box-shadow:0 10px 40px rgba(255,140,0,0.35)
// // }
// // .stop-overlay-title{ text-align:center; font-size:18px; font-weight:900; color:#ff8c00; margin-bottom:8px; text-transform:uppercase }
// // .stop-overlay-message{ text-align:center; font-size:13px; color:#333; margin-bottom:12px }
// // .stop-overlay-buttons{ display:flex; flex-direction:column; gap:8px }
// // .stop-overlay-btn{ width:100%; padding:10px; border:none; border-radius:8px; font-size:13px; font-weight:bold; cursor:pointer; text-transform:uppercase }
// // .stop-overlay-btn-sheet{ background:#28a745; color:#fff } .stop-overlay-btn-stop{ background:#ff8c00; color:#fff } .stop-overlay-btn-cancel{ background:#6c757d; color:#fff }

// // .inline-toast{
// //   position:absolute; z-index:120; left:90px; right:26px; top:8px;
// //   padding:8px 10px; border-radius:8px; display:none; text-align:center;
// //   border:2px solid transparent; font-weight:700; font-size:12px
// // }
// // .toast-info{background:#d1ecf1;color:#0c5460;border-color:#bee5eb}
// // .toast-ok{background:#d4edda;color:#155724;border-color:#c3e6cb}
// // .toast-warn{background:#fff3cd;color:#856404;border-color:#ffeeba}
// // .toast-error{background:#f8d7da;color:#721c24;border-color:#f5c6cb}

// // .slave-card.online{ border-color:#ffcc00 } .slave-card.running{ border-color:#0c4 } .slave-card.offline{ border-color:#c44 }
// // .offline-msg{ text-align:center; font-weight:bold; color:#900; font-size:16px; padding:12px; background:rgba(255,200,200,0.5); border-radius:8px }

// // /* Settings modal (unchanged structure) */
// // .settings-modal{display:none;position:fixed;z-index:2000;left:0;top:0;width:100%;height:100%;background:rgba(0,0,0,0.7);animation:fadeIn 0.3s;overflow-y:auto}
// // .settings-modal.show{display:flex;align-items:center;justify-content:center}
// // @keyframes fadeIn{from{opacity:0}to{opacity:1}}
// // .settings-content{background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);border:4px solid #06c;border-radius:15px;padding:30px;max-width:600px;width:90%;max-height:90vh;overflow-y:auto;box-shadow:0 10px 50px rgba(0,102,204,0.5)}
// // .settings-header{text-align:center;margin-bottom:20px}
// // .settings-title{font-size:28px;font-weight:900;color:#06c;margin:6px 0;text-transform:uppercase}
// // .settings-subtitle{font-size:18px;font-weight:700;color:#333;margin-bottom:6px}
// // .form-group{margin-bottom:20px}
// // .form-row{display:flex;gap:15px;margin-bottom:20px}
// // .form-group-half{flex:1}
// // .form-input,.form-select{width:100%;padding:10px;border:2px solid #ccc;border-radius:6px;font-size:14px;box-sizing:border-box}
// // .serial-builder{background:#f8f9fa;border:2px solid #dee2e6;border-radius:8px;padding:15px;margin:10px 0}
// // .serial-row{display:flex;gap:10px;margin-bottom:10px}
// // .serial-field{flex:1;display:flex;flex-direction:column}
// // .serial-sublabel{font-size:11px;font-weight:bold;color:#495057;margin-bottom:4px;text-transform:uppercase}
// // .form-select-sm,.form-input-sm{width:100%;padding:6px;border:1px solid #ced4da;border-radius:4px;font-size:13px}
// // .save-serial-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
// // .send-motor-btn{width:100%;padding:12px;background:#ff8c00;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;margin:20px 0}
// // .retrieve-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
// // .params-display-box{display:flex;align-items:center;justify-content:space-between;background:linear-gradient(135deg,#f8f9fa 0%, #e9ecef 100%);border:2px solid #06c;border-radius:10px;padding:15px 20px;margin:15px 0;box-shadow:0 4px 12px rgba(0, 102, 204, 0.15)}
// // .param-item{display:flex;align-items:baseline;gap:6px;flex:1;justify-content:center}
// // .param-label{font-size:12px;font-weight:bold;color:#495057;text-transform:uppercase}
// // .param-value{font-family:'Orbitron', monospace;font-size:22px;font-weight:900;color:#06c;min-width:50px;text-align:center}
// // .param-unit{font-size:14px;font-weight:bold;color:#6c757d}
// // .param-separator{font-size:24px;color:#dee2e6;font-weight:300;padding:0 10px}
// // .settings-buttons{display:flex;gap:10px;margin-top:10px}
// // .settings-btn{flex:1;padding:12px;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;background:#6c757d;color:#fff}


// // /* Base transition for smooth color changes */
// // .tbtn, .micro, .stop-overlay-btn, .save-serial-btn, .send-motor-btn, .retrieve-btn{
// //   transition: background-color 160ms ease, transform 80ms ease, box-shadow 160ms ease;
// // }

// // /* Hover and active (press) feedback */
// // .tbtn:hover, .micro:hover, .stop-overlay-btn:hover, .save-serial-btn:hover, .send-motor-btn:hover, .retrieve-btn:hover{
// //   filter: brightness(1.25);
// //   box-shadow: 0 2px 8px rgba(0,0,0,0.18);
// // }
// // .tbtn:active, .micro:active, .stop-overlay-btn:active, .save-serial-btn:active, .send-motor-btn:active, .retrieve-btn:active{
// //   transform: translateY(1px);
// //   filter: brightness(0.95);
// // }

// // /* Disabled state clarity */
// // .tbtn:disabled, .micro:disabled, .stop-overlay-btn:disabled, .save-serial-btn:disabled, .send-motor-btn:disabled, .retrieve-btn:disabled{
// //   opacity: 0.55;
// //   cursor: not-allowed;
// //   box-shadow: none;
// // }

// // .transformer-serial-bar {
// //   margin-top: 4px;
// // }

// // .transformer-serial {
// //   width: 170px;
// //   font-size: 13px;
// //   padding: 6px 10px;
// //   border-radius: 999px;
// //   border: 2px solid rgba(255,255,255,0.9);
// //   background: rgba(255,255,255,0.15);
// //   color: #013a63;
// //   outline: none;
// //   box-shadow: 0 2px 4px rgba(0,0,0,0.25);
// //   transition: border-color 120ms ease, box-shadow 120ms ease, background 120ms ease;
// // }

// // .transformer-serial::placeholder {
// //   color: rgba(1,42,74,0.65);
// //   font-style: italic;
// // }

// // .transformer-serial:focus {
// //   border-color: #06c;
// //   background: rgba(255,255,255,0.9);
// //   box-shadow: 0 0 0 2px rgba(0,102,204,0.25);
// // }


// // /* One-second flash utility colors */
// // .btn-flash-ok{ background-color:#28a745 !important; }   /* green flash */ 
// // .btn-flash-warn{ background-color:#ff8c00 !important; } /* orange flash */
// // .btn-flash-err{ background-color:#dc3545 !important; }  /* red flash */


// // /* Responsive */
// // @media (max-width:1100px){ .pill-val{ font-size:15px } }
// // @media (max-width:980px){
// //   .meter-strip{ gap:6px; padding:6px }
// //   .pill-title{ font-size:9px }
// //   .pill-val{ font-size:14px }
// //   .pill-unit{ font-size:14px }
// //   .row-info{ grid-template-columns:1fr; gap:10px }
// //   .micro-buttons{ justify-content:flex-start }
// // }
// // /* Optional compact view */
// // .compact .toolbar-wrap{ display:none }
// // .compact .info-inline{ display:none }
// // </style>
// // </head><body>
// // <div class='panel'>
// //   <div class="viewbar">
// //     <label><input type="checkbox" id="compactToggle" onchange="document.body.classList.toggle('compact', this.checked)"> Compact view</label>
// //   </div>

// //   <!-- Collapsible Serial Number Builder -->
// //   <div class="toolbar-wrap" id="tb-serial">
// //     <div class="toolbar-head">
// //       <button class="toolbar-toggle" onclick="toggleToolbar('tb-serial')">Hide/Show</button>
// //     </div>
// //     <div class="toolbar-body" id="tb-serial-body">
// //       <div class="toolbar-row">
// //         <div class="tfield"><label class="tlabel">Customer</label>
// //           <select id="g_serialCustomer" class="tselect" onchange="updateGlobalSerialField()">
// //             <option value="B">Regular (B)</option>
// //             <option value="P">Elcozen (P)</option>
// //           </select>
// //         </div>
// //         <div class="tfield"><label class="tlabel">Voltage</label>
// //           <select id="g_serialVoltage" class="tselect" onchange="updateGlobalSerialField()">
// //             <option value="20">20V</option><option value="45">45V</option><option value="46">46V</option>
// //             <option value="50">50V</option><option value="80">80V</option><option value="90">90V</option>
// //           </select>
// //         </div>
// //         <div class="tfield"><label class="tlabel">Current</label>
// //           <select id="g_serialCurrent" class="tselect" onchange="updateGlobalSerialField()">
// //             <option value="08">8A</option><option value="10">10A</option><option value="12">12A</option>
// //             <option value="15">15A</option><option value="20">20A</option>
// //           </select>
// //         </div>
// //         <div class="tfield"><label class="tlabel">User Serial (5 digits)</label>
// //           <input id="g_serialUserInput" class="tinput" maxlength="5" placeholder="00001" oninput="updateGlobalSerialField()">
// //         </div>
// //         <div class="tfield" style="flex:1;min-width:260px">
// //           <label class="tlabel">Generated Serial</label>
// //           <input id="g_serialNumber" class="tgenerated" readonly>
// //         </div>
// //         <button class="tbtn tbtn-assign" onclick="assignSerialsToOnline()">Assign to all online</button>
// //         <button class="tbtn tbtn-assign" onclick="appendToLocalSheet()">📊 Append to Local Sheet</button>
// //         <button class="tbtn" onclick="downloadCurrentLog()" style="background:#17a2b8">💾 Download Log</button>
// //         <button class="tbtn" onclick="clearLog()">✖ Clear Local Log</button>
// //       </div>
// //     </div>
// //   </div>

// //   <!-- Collapsible Presets and Global Actions -->
// //   <div class="toolbar-wrap" id="tb-pmsm">
// //     <div class="toolbar-head">
// //       <button class="toolbar-toggle" onclick="toggleToolbar('tb-pmsm')">Hide/Show</button>
// //     </div>
// //     <div class="toolbar-body" id="tb-pmsm-body">
// //       <div class="toolbar-row" style="gap:8px">
// //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('1', event)"> 1HP</button>
// //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('3', event)"> 3HP</button>
// //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('5', event)"> 5HP</button>
// //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('7.5', event)"> 7.5HP</button>
// //         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('10', event)"> 10HP</button>

// //         <button class="tbtn tbtn-assign" onclick="startAllOnline()">Start all online</button>
// //         <button class="tbtn tbtn-assign" onclick="stopAllOnline()">Stop all online</button>
// //         <button class="tbtn tbtn-assign" onclick="sendSheetThenStopAll()">Send to sheet + Stop (all online)</button>
// //         <button class="tbtn tbtn-assign" onclick="retrieveAllParamsMain()">Retrieve params (all online)</button>
// //       </div>
// //     </div>
// //   </div>

// //   <div class='grid' id='slaveGrid'>
// // )rawliteral";

// //   // Build device cards
// //   for (auto &s : slaves) {
// //     StaticJsonDocument<2048> doc;
// //     DeserializationError err = deserializeJson(doc, s.rawJson);
// //     bool online = (!err && s.rawJson.length() > 0);

// //     int faultState = 0;
// //     bool isRunning = false;
// //     if (online) {
// //       JsonObject d = doc["drive_data"];
// //       faultState = (int)d["fault_state"];
// //       isRunning = ((int)d["Motor_Run_Freq"] > 0);
// //     }

// //     unsigned long currentRunTime = s.totalRunTime;
// //     if (s.wasRunning && s.runStartTime > 0) {
// //       currentRunTime += ((millis() / 1000) - s.runStartTime);
// //     }
// //     String runtimeStr = formatRunTime(currentRunTime);

// //     String cardClass = "slave-card";
// //     if (online) {
// //       cardClass += " online";
// //       if (faultState > 0) cardClass += " fault";
// //       else if (isRunning) cardClass += " running";
// //     } else {
// //       cardClass += " offline";
// //     }

// //     html += "<div class='" + cardClass + "' id='slave-" + s.id + "' data-fault-code='" + String(faultState) + "' data-slave-id='" + s.id + "'>";

// //     // Fault overlay
// //     String faultClass = "fault-overlay";
// //     if (faultState > 0) faultClass += " show";
// //     html += "<div class='" + faultClass + "' id='faultAlert-" + s.id + "'>";
// //     // html += "  <div class='fault-header'><div class='fault-icon'>⚠️</div><div class='fault-title'>FAULT DETECTED!</div></div>";
// //     html += "  <div class='fault-details'>";
// //     // html += "    <div class='fault-info'><span class='fault-label'>Slave:</span><span class='fault-value'>" + s.id + "</span></div>";
// //     // html += "    <div class='fault-info'><span class='fault-label'>Code:</span><span class='fault-value' id='faultCode-" + s.id + "'>" + String(faultState) + "</span></div>";
// //     html += "    <div class='fault-info'><span class='fault-label'>Name:</span><span class='fault-value' id='faultName-" + s.id + "'>" + getFaultName(faultState) + "</span></div>";
// //     html += "  </div>";
// //     html += "  <button class='fault-ack-btn' onclick=\"acknowledgeFault('" + s.id + "')\">ACKNOWLEDGE</button>";
// //     html += "</div>";

// //     // Stop overlay
// //     html += "<div class='stop-overlay' id='stopOverlay-" + s.id + "'>";
// //     html += "  <div class='stop-overlay-content'>";
// //     // html += "    <div class='stop-overlay-title'>⏸ STOP DRIVE</div>";
// //     // html += "    <div class='stop-overlay-message'>Choose how to stop this drive:</div>";
// //     html += "    <div class='stop-overlay-buttons'>";
// //     html += "      <button class='stop-overlay-btn stop-overlay-btn-sheet' onclick=\"sendToSheetAndStop('" + s.id + "')\">📊 SEND TO SHEET & STOP</button>";
// //     html += "      <button class='stop-overlay-btn stop-overlay-btn-stop' onclick=\"instantStop('" + s.id + "')\">⏹ STOP IMMEDIATELY</button>";
// //     html += "      <button class='stop-overlay-btn stop-overlay-btn-cancel' onclick=\"closeStopOverlay('" + s.id + "')\">✖ CANCEL</button>";
// //     html += "    </div>";
// //     html += "  </div>";
// //     html += "</div>";

// //     html += "<div class='inline-toast' id='toast-" + s.id + "'></div>";

// //     // Inner panel
// //     html += "<div class='row-inner'>";
// //     html += "<div class='meter-strip'>";

// //     if (online) {
// //       JsonObject d = doc["drive_data"];
// //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='volt-" + s.id + "'>" + String((float)d["DC_volts"] / 10.0, 1) + "</div><div class='pill-unit'>V</div></div></div>";
// //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='freq-" + s.id + "'>" + String((int)d["Motor_Run_Freq"]) + "</div><div class='pill-unit'>Hz</div></div></div>";
// //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='curr-" + s.id + "'>" + String((float)d["motor_current"] / 100.0, 2) + "</div><div class='pill-unit'>A</div></div></div>";
// //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='temp-" + s.id + "'>" + String((float)d["device_temperature"] / 10.0, 1) + "</div><div class='pill-unit'>°C</div></div></div>";
// //       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val runtime-digits' id='runtime-" + s.id + "'>" + runtimeStr + "</div><div class='pill-unit'>MM:SS</div></div></div>";
// //     } else {
// //       html += "  <div class='meter-pill'><div class='pill-title'>OFFLINE</div><div class='pill-row'><div class='pill-val'>--</div></div></div>";
// //     }

// //     html += "</div>"; // meter-strip

// //     html += "  <div class='row-info'>";
// //     html += "    <div class='info-grid'>";

// //     // Motor type and HP remain in grid for visibility
// //     html += "      <div class='info-inline'>";
// //     html += "        <span id='freqmax-" + s.id + "'>--</span></span>";
// //     html += "        <span class='sep'>|</span>";
// //     html += "        <span id='ratedvolt-" + s.id + "'>--</span></span>";
// //     html += "        <span class='sep'>|</span>";
// //     html += "        <span id='serial-" + s.id + "'>" + (s.DriveSerialNumber.length() ? s.DriveSerialNumber : "--") + "</span></span>";
// //     html += "      </div>";
// //     // html += "      <div class='info-inline'>";
// //     // html += "        <span class='meta'><span>MOTOR:</span><span id='motortype-" + s.id + "'>" + (s.motorType.length() ? getMotorTypeName(s.motorType) : "Not Set") + "</span></span>";
// //     // html += "        <span class='sep'>|</span>";
// //     // html += "        <span class='meta'><span>HP:</span><span id='motorhp-" + s.id + "'>" + (s.motorHP.length() ? s.motorHP + " HP" : "Not Set") + "</span></span>";
// //     // html += "      </div>";

// //         // html += "<div class='sheet-exclude-bar'>";
// //         // html += "  <label style='font-size:11px;color:#a22'>";
// //         // html += "    <input type='checkbox' class='sheet-exclude' data-id='" + s.id + "'>";
// //         // html += "    Exclude from Sheet";
// //         // html += "  </label>";
// //         // html += "</div>";

// //     html += "<div class='transformer-serial-bar'>";
// //     html += "  <input type='text' class='transformer-serial'  placeholder='Transformer Serial'  data-id='" + s.id + "'>";
// //     html += "</div>";


// //     // =====================================
// //     html += "    </div>";
// //     html += "    <div class='micro-buttons'>";
// //     html += "      <button class='micro micro-start' onclick=\"fetch('/start?id=" + s.id + "')\">START</button>";
// //     html += "      <button class='micro micro-stop' onclick=\"openStopOverlay('" + s.id + "')\">STOP</button>";
// //     html += "      <button class='micro micro-reset' onclick=\"fetch('/reset?id=" + s.id + "')\">RESET</button>";
// //     html += "      <button class='micro micro-settings' onclick=\"openSettings('" + s.id + "','" + s.DriveSerialNumber + "','" + s.motorType + "','" + s.motorHP + "')\">SETTINGS</button>";
// //     html += "    </div>";
// //     html += "  </div>"; // row-info

// //     html += "</div>"; // row-inner
// //     html += "</div>"; // slave-card
// //   }

// //   html += "</div></div>";
// //   html += R"rawliteral(
// // <!-- Settings modal (single-device config preserved) -->
// // <div id="settingsModal" class="settings-modal">
// //   <div class="settings-content">
// //     <div class="settings-header">
// //       <div class="settings-title" id="settingsTitle">⚙ SETTINGS</div>
// //       <div class="settings-subtitle" id="settingsSubtitle"></div>
// //     </div>
// //     <form id="settingsForm">
// //       <input type="hidden" id="settingsSlaveId">

// //       <!-- Serial Builder (unchanged) -->
// //       <div class="form-group">
// //         <div class="serial-builder">
// //           <div class="serial-row">
// //             <div class="serial-field">
// //               <label class="serial-sublabel">Customer:</label>
// //               <select id="serialCustomer" class="form-select-sm" onchange="updateSerialField()">
// //                 <option value="B">Regular (B)</option>
// //                 <option value="P">Elcozen (P)</option>
// //               </select>
// //             </div>
// //             <div class="serial-field">
// //               <label class="serial-sublabel">Voltage:</label>
// //               <select id="serialVoltage" class="form-select-sm" onchange="updateSerialField()">
// //                 <option value="20">20V</option>
// //                 <option value="45">45V</option>
// //                 <option value="46">46V</option>
// //                 <option value="50">50V</option>
// //                 <option value="80">80V</option>
// //                 <option value="90">90V</option>
// //               </select>
// //             </div>
// //             <div class="serial-field">
// //               <label class="serial-sublabel">Current:</label>
// //               <select id="serialCurrent" class="form-select-sm" onchange="updateSerialField()">
// //                 <option value="08">8A</option>
// //                 <option value="10">10A</option>
// //                 <option value="12">12A</option>
// //                 <option value="15">15A</option>
// //                 <option value="20">20A</option>
// //               </select>
// //             </div>
// //             <div class="serial-field">
// //               <label class="serial-sublabel">User Serial (5 digits):</label>
// //               <input type="text" id="serialUserInput" class="form-input-sm" placeholder="00001" maxlength="5" oninput="updateSerialField()">
// //             </div>
// //           </div>
// //         </div>
// //         <input type="text" id="serialNumber" class="form-input" readonly style="background:#e9ecef;font-family:'Orbitron',monospace;font-size:18px;font-weight:900;color:#06c;letter-spacing:2px;text-align:center">
// //         <button type="button" class="save-serial-btn" onclick="saveSerial()">💾 SAVE SERIAL NUMBER</button>
// //       </div>

// //       <!-- presets for single device -->
// //       <div class="form-group">
// //         <div class="toolbar-row" style="gap:8px">
// //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('1', event)">1HP</button>
// //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('3', event)">3HP</button>
// //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('5', event)">5HP</button>
// //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('7.5', event)">7.5HP</button>
// //           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('10', event)">10HP</button>
// //         </div>
// //       </div>

// //     <hr style="margin:20px 0;border:1px solid #ccc">
// //     <h4 style="text-align:center;color:#06c;margin-bottom:15px">READ DRIVE</h4>
// //     <div class="params-display-box">
// //       <div class="param-item">
// //         <span class="param-value" id="freqMaxRead">--</span>
// //         <span class="param-unit">Hz</span>
// //       </div>
// //       <div class="param-separator">|</div>
// //       <div class="param-item">
// //         <span class="param-value" id="controlTypeRead">--</span>
// //       </div>
// //       <div class="param-separator">|</div>
// //       <div class="param-item">
// //         <span class="param-value" id="ratedVoltageRead">--</span>
// //         <span class="param-unit">V</span>
// //       </div>
// //     </div>
// //     <button type="button" class="retrieve-btn" onclick="retrieveParams()">📥 RETRIEVE FROM DRIVE</button>
// //     <div class="settings-buttons"><button type="button" class="settings-btn settings-btn-close" onclick="closeSettings()">CLOSE</button></div>
// //     </form></div></div>

// // <script>
// // // Fault names
// // const faultNames={0:"NO Fault",1:"DC UV Fault",2:"DC OV Fault",3:"OC in Run",4:"Inverse OL",5:"Over Temp",6:"Output SC",7:"Earth Fault",8:"Unbalance",9:"EXT 1 FLT",10:"Phase Fail",11:"COMM Fail",12:"SURGE PV",13:"Drive OFF",14:"Motor Stall",15:"Over Speed",16:"EXT 2 FLT",17:"Load DisCntd",18:"DRY RUN!",19:"WATER Level",20:"CONTROL Err",21:"DC LOW",22:"DC HIGH"};
// // let prevFaults={}; let acknowledgedFaults={};

// // // Collapsible toolbar logic
// // function toggleToolbar(id){
// //   const body=document.getElementById(id+'-body'); if(!body) return;
// //   const key='toolbar.'+id;
// //   const collapsed=body.classList.toggle('hidden');
// //   try{ localStorage.setItem(key,collapsed?'collapsed':'expanded'); }catch(e){}
// // }
// // function restoreToolbar(id){
// //   const body=document.getElementById(id+'-body'); if(!body) return;
// //   const key='toolbar.'+id;
// //   let state=null; try{ state=localStorage.getItem(key);}catch(e){}
// //   if(state==='collapsed'){ body.classList.add('hidden'); }
// // }

// // function flashButton(el, cls='btn-flash-ok', ms=1000){
// //   if(!el) return;
// //   el.classList.add(cls);
// //   clearTimeout(el._flashTimer);
// //   el._flashTimer = setTimeout(()=> el.classList.remove(cls), ms);
// // }

// // function sendPMSMPresetSingle(hp, ev){
// //   const id=document.getElementById('settingsSlaveId')?.value;
// //   const btn = ev?.currentTarget || document.querySelector('.send-motor-btn');
// //   // Just set the motor HP value without sending config
// //   fetch('/settings?id='+id+'&serial=&motor=MOTOR+1&hp='+encodeURIComponent(hp))
// //     .then(r=>{
// //       if(r.ok){
// //         flashButton(btn,'btn-flash-ok');
// //         alert('✓ Motor HP set to '+hp+' HP');
// //       }else{
// //         flashButton(btn,'btn-flash-err');
// //         alert('✗ Failed to set motor HP');
// //       }
// //     })
// //     .catch(e=>{ flashButton(btn,'btn-flash-err'); alert('Network Error: '+e); });
// // }

// // // Client-side helper: map motor type code to display name
// // function getMotorTypeName(motorType) {
// //   if (!motorType) return 'PMSM';
// //   if (motorType === 'MOTOR 1') return 'PMSM';
// //   if (motorType === 'MOTOR 2') return 'ACIM';
// //   if (motorType === 'MOTOR 3') return 'CHOKE';
// //   return motorType;
// // }

// // function getTransformerSerials() {
// //   // Returns an object: { '01': 'TX123', '02': 'TX456', ... }
// //   const out = {};
// //   document.querySelectorAll('.transformer-serial').forEach(input => {
// //     out[input.getAttribute('data-id')] = input.value.trim();
// //   });
// //   return out;
// // }

// // // Local sheet storage (client-side in browser)
// // let localSheetData = [];
// // let logSessionId = Date.now();

// // // Clear log (reset for new session)
// // function clearLog() {
// //   if (confirm('Clear local sheet data? This cannot be undone.')) {
// //     localSheetData = [];
// //     logSessionId = Date.now();
// //     alert('Local sheet cleared');
// //   }
// // }

// // async function appendToLocalSheet() {
// //   try {
// //     const dataResp = await fetch('/data');
// //     const data = await dataResp.json();
// //     const now = new Date().toISOString();
// //     // Get ONLY currently online slaves (like your sheet logic)
// //     const onlineSlaves = (data || []).filter(function(s){ return s.online && s.fault === 0; }).map(function(s){
// //       return {
// //         Timestamp: now,
// //         "Slave ID": s.id,
// //         "Serial Number": s.DriveSerialNumber || '--',
// //         "Motor Type": s.motorType ? getMotorTypeName(s.motorType) : 'PMSM',
// //         "Motor HP": s.motorHP || 'Not Set',
// //         "Freq Max": s.freqMax || '--',
// //         "Rated Voltage": (s.ratedVolt || s.ratedVoltage || '--'),
// //         Freq: s.frequency || 0,
// //         Current: s.current || 0,
// //         Voltage: s.voltage || 0,
// //         Temperature: s.temperature || 0,
// //         "Run Time": s.runtime || '--',
// //         "Actual Head": s.actualHead || 0,
// //         "Actual Flow": s.actualFlow || 0,
// //         "Total Run Hours": s.totalRunHours || 0,
// //         KWH: s.kwh || 0,
// //         "Total Flow": s.totalFlow || 0,
// //         "PV Current": s.pvCurrent || 0,
// //         "Software Version": s.softwareVersion || '--',
// //         "Motor RPM": s.motorRPM || 0,
// //         "Motor VLL": s.motorVLL || '--',
// //         "Current W Phase": s.currentWPhase || 0,
// //         "Current V Phase": s.currentVPhase || 0,
// //         "Current U Phase": s.currentUPhase || 0,
// //         "Drive Mode": s.driveMode || 0,
// //         "Additional Status": s.additionalStatus || 0,
// //         "Transformer Serial Number": (getTransformerSerials()[s.id] || '--')
// //       };
// //     });
    

// //     if (onlineSlaves.length === 0) {
// //       alert('No healthy online slaves to log');
// //       return;
// //     }
    
// //     // Append to existing log
// //     localSheetData.push(...onlineSlaves);
    
// //     // Show confirmation (like your sheet success)
// //     alert('✓ Appended ' + onlineSlaves.length + ' slaves to local sheet\nTotal entries: ' + localSheetData.length);
    
// //   } catch(e) {
// //     alert('Failed to fetch data: ' + e);
// //   }
// // }

// // function downloadLocalSheet() {
// //   if (!localSheetData.length) {
// //     alert('No data to download');
// //     return;
// //   }

// //   // Build CSV header matching the exact column list requested
// //   let csv = 'Timestamp,Slave ID,Serial Number,Motor Type,Motor HP,Freq Max,Rated Voltage,Freq,Current,Voltage,Temperature,Run Time,Actual Head,Actual Flow,Total Run Hours,KWH,Total Flow,PV Current,Software Version,Motor RPM,Motor VLL,Current W Phase,Current V Phase,Current U Phase,Drive Mode,Additional Status,Transformer Serial Number\n';

// //   localSheetData.forEach(row => {
// //     csv += '"' + row.Timestamp + '",' +
// //            '"' + row['Slave ID'] + '",' +
// //            '"' + row['Serial Number'] + '",' +
// //            '"' + row['Motor Type'] + '",' +
// //            '"' + row['Motor HP'] + '",' +
// //            '"' + row['Freq Max'] + '",' +
// //            '"' + row['Rated Voltage'] + '",' +
// //            row.Freq + ',' +
// //            row.Current + ',' +
// //            row.Voltage + ',' +
// //            row.Temperature + ',' +
// //            '"' + (row['Run Time'] || row.runtime || '') + '",' +
// //            (row['Actual Head'] || row.actualHead || 0) + ',' +
// //            (row['Actual Flow'] || row.actualFlow || 0) + ',' +
// //            (row['Total Run Hours'] || row.totalRunHours || 0) + ',' +
// //            (row.KWH || row.kwh || 0) + ',' +
// //            (row['Total Flow'] || row.totalFlow || 0) + ',' +
// //            (row['PV Current'] || row.pvCurrent || 0) + ',' +
// //            '"' + (row['Software Version'] || row.softwareVersion || '') + '",' +
// //            (row['Motor RPM'] || row.motorRPM || 0) + ',' +
// //            '"' + (row['Motor VLL'] || row.motorVLL || '') + '",' +
// //            (row['Current W Phase'] || row.currentWPhase || 0) + ',' +
// //            (row['Current V Phase'] || row.currentVPhase || 0) + ',' +
// //            (row['Current U Phase'] || row.currentUPhase || 0) + ',' +
// //            (row['Drive Mode'] || row.driveMode || 0) + ',' +
// //            (row['Additional Status'] || row.additionalStatus || 0) + ',' +
// //            '"' + (row['Transformer Serial Number'] || row.transformerSerial || '') + '"\n';
// //   });
  
// //   const blob = new Blob([csv], { type: 'text/csv;charset=utf-8;' });
// //   const url = URL.createObjectURL(blob);
// //   const a = document.createElement('a');
// //   a.href = url;
// //   a.download = 'master_log_' + new Date().toLocaleString('en-IN', { timeZone: 'Asia/Kolkata', year: 'numeric', month: '2-digit', day: '2-digit', hour: '2-digit', minute: '2-digit', second: '2-digit', hour12: false }).replace(/(\/|,|:| )/g, (m) => m === '/' ? '-' : m === ',' ? '_' : m === ':' ? '-' : '_') + '.csv';
// //   a.click();
// //   URL.revokeObjectURL(url);
// //   localSheetData = [];
// //   alert('✓ Log downloaded and cleared successfully');
// // }

// // // Backwards-compatible shim for UI button
// // function downloadCurrentLog(){ downloadLocalSheet(); }

// // // Serial builder (global)
// // function updateGlobalSerialField(){
// //   const customer=document.getElementById('g_serialCustomer').value;
// //   const voltage=document.getElementById('g_serialVoltage').value;
// //   const current=document.getElementById('g_serialCurrent').value;
// //   const userInput=(document.getElementById('g_serialUserInput').value||'').padStart(5,'0');
// //   const now=new Date(); const month=String(now.getMonth()+1).padStart(2,'0'); const year=String(now.getFullYear()).slice(-2);
// //   const fullSerial=customer+voltage+current+month+year+userInput;
// //   document.getElementById('g_serialNumber').value=fullSerial;
// // }
// // function initGlobalSerial(){ updateGlobalSerialField(); }

// // // Modal serial builder (existing)
// // function updateSerialField(){
// //   const customer=document.getElementById('serialCustomer').value;
// //   const voltage=document.getElementById('serialVoltage').value;
// //   const current=document.getElementById('serialCurrent').value;
// //   const userInput=(document.getElementById('serialUserInput').value||'').padStart(5,'0');
// //   const now=new Date(); const month=String(now.getMonth()+1).padStart(2,'0'); const year=String(now.getFullYear()).slice(-2);
// //   const fullSerial=customer+voltage+current+month+year+userInput;
// //   document.getElementById('serialNumber').value=fullSerial;
// // }
// // function initSerialBuilder(){ updateSerialField(); }

// // // Settings open/close
// // function openSettings(id,serial,motor,hp){
// //   document.getElementById('settingsSlaveId').value=id;
// //   const titleEl=document.getElementById('settingsTitle');
// //   const subEl=document.getElementById('settingsSubtitle');
// //   if(titleEl) titleEl.textContent='PCB ' + id;
// //   if(subEl) subEl.textContent=(serial && serial.length)?('Drive Serial: ' + serial):'';
// //   document.getElementById('serialUserInput').value='';
// //   // preset UI no longer uses selects; values shown in card
// //   document.getElementById('freqMaxRead').textContent='--';
// //   document.getElementById('controlTypeRead').textContent='--';
// //   document.getElementById('ratedVoltageRead').textContent='--';
// //   document.querySelectorAll('.send-motor-btn').forEach(b=>b.disabled=false);
// //   document.querySelectorAll('.retrieve-btn').forEach(b=>b.disabled=false);
// //   initSerialBuilder();
// //   document.getElementById('settingsModal').classList.add('show');
// // }
// // function closeSettings(){ document.getElementById('settingsModal').classList.remove('show'); }

// // // Fault and stop helpers
// // function acknowledgeFault(id){ acknowledgedFaults[id]=true; const el=document.getElementById('faultAlert-'+id); if(el)el.classList.remove('show'); }
// // function openStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.add('show'); }
// // function closeStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.remove('show'); }
// // function showToast(id,msg,kind='info',duration=2500){
// //   const el=document.getElementById('toast-'+id); if(!el)return;
// //   el.classList.remove('toast-info','toast-ok','toast-warn','toast-error');
// //   if(kind==='ok') el.classList.add('toast-ok'); else if(kind==='warn') el.classList.add('toast-warn');
// //   else if(kind==='error') el.classList.add('toast-error'); else el.classList.add('toast-info');
// //   el.textContent=msg; el.style.display='block';
// //   clearTimeout(el._hideTimer); el._hideTimer=setTimeout(()=>{el.style.display='none';},duration);
// // }

// // function getExcludedIds() {
// //   return Array.from(document.querySelectorAll('.sheet-exclude:checked'))
// //             .map(cb => cb.getAttribute('data-id'));
// // }

// // async function sendSheetThenStopAll(){
// //   try{
// //     // Get current slave/device data from your backend API
// //     const d = await fetch('/data').then(r=>r.json());
// //     // Only include online and non-faulted
// //     const excluded = getExcludedIds();
// //     const xformSerials = getTransformerSerials();
// //     const validIds = (d||[])
// //       .filter(x=>x.online && x.fault==0 && !excluded.includes(String(x.id)))
// //       .map(x=>x.id);

// //     // Send only non-faulted IDs to the bulk sheet+stop API
// //     const r=await fetch('/sheet-then-stop-all-online',{
// //       method:'POST',
// //       headers:{'Content-Type':'application/json'},
// //       body:JSON.stringify({ 
// //         ids: validIds,
// //         transformerSerials: xformSerials
// //        })
// //     });
// //     if(!r.ok){ alert('✗ Sheet+Stop failed ('+r.status+')'); return; }
// //     const res=await r.json();
// //     const sent=(res && res.sentToSheet)?res.sentToSheet.length:0;
// //     const stopped=(res && res.stopped)?res.stopped.length:0;
// //     alert('✓ Sent to sheet, Stopped: '+stopped+' devices');
// //   }catch(e){ alert('Network Error: '+e); }
// // }

// // function instantStop(id){
// //   closeStopOverlay(id);
// //   fetch('/stop?id='+id)
// //     .then(r=>{ if(r.ok){ showToast(id,'Drive stopped','ok',2200); } else { showToast(id,'Stop failed','error',3000); } })
// //     .catch(()=> showToast(id,'Network error','error',3000));
// // }

// // // Serial save (single device)
// //  function saveSerial(){
// //    const id=document.getElementById('settingsSlaveId').value;
// //    const serial=document.getElementById('serialNumber').value;
// //    if(!serial || serial.length<14){ alert('Please complete all serial number fields'); return; }
// //    const userInput=document.getElementById('serialUserInput').value;
// //    if(!userInput || userInput.trim()===''){ alert('Please enter the 5-digit user serial number'); return; }
// //    fetch('/saveserial?id='+id+'&serial='+encodeURIComponent(serial))
// //      .then(r=>{ if(r.ok){ alert('✓ Serial number saved: '+serial); const sn=document.getElementById('serial-'+id); if(sn) sn.textContent=serial; } else { alert('✗ Failed to save serial number'); } })
// //      .catch(e=>{ alert('Network Error: '+e); });
// //  }

// // // Single device preset (modal)
// // async function sendPMSMPresetAll(hp, ev){
// //   const btn = ev?.currentTarget;
// //   try{
// //     const dataResp = await fetch('/data');
// //     const data = await dataResp.json();
// //     const onlineSlaves = (data || []).filter(s => s.online);
// //     
// //     let count = 0;
// //     for(let s of onlineSlaves){
// //       await fetch('/settings?id='+s.id+'&serial=&motor=MOTOR+1&hp='+encodeURIComponent(hp));
// //       count++;
// //     }
// //     
// //     flashButton(btn,'btn-flash-ok');
// //     alert('✓ Motor HP set to '+hp+' HP for '+count+' online devices');
// //   }catch(e){
// //     flashButton(btn,'btn-flash-err');
// //     alert('Network Error: '+e);
// //   }
// // }


// // function retrieveParams(){
// //   const id = document.getElementById('settingsSlaveId')?.value;
// //   const retrieveBtn = document.querySelector('.retrieve-btn');
// //   const sendBtn = document.querySelector('.send-motor-btn');

// //   if(retrieveBtn){ retrieveBtn.textContent='⏳ READING...'; retrieveBtn.disabled=true; }
// //   if(sendBtn){ sendBtn.disabled=true; }

// //   fetch('/readparams?id='+id)
// //     .then(r=>r.json())
// //     .then(data=>{
// //       if(data && data.success){
// //         document.getElementById('freqMaxRead').textContent=data.freqMax||'0';
// //         document.getElementById('controlTypeRead').textContent=data.controlType||'0';
// //         document.getElementById('ratedVoltageRead').textContent=data.ratedVoltage||'0';
// //         const fm=document.getElementById('freqmax-'+id);
// //         const rv=document.getElementById('ratedvolt-'+id);
// //         if(fm) fm.textContent=(data.freqMax||'0')+' Hz';
// //         if(rv) rv.textContent=(data.ratedVoltage||'0')+' V';
// //         alert('✓ Data retrieved successfully!');
// //       }else{
// //         alert('Failed: '+((data && (data.error||data.message))||'Unknown'));
// //       }
// //     })
// //     .catch(e=> alert('Network Error: '+e))
// //     .finally(()=>{
// //       if(retrieveBtn){ retrieveBtn.disabled=false; retrieveBtn.textContent='📥 RETRIEVE FROM DRIVE'; }
// //       if(sendBtn){ sendBtn.disabled=false; sendBtn.textContent='📤 SEND MOTOR CONFIG TO DRIVE'; }
// //     });
// // }

// // // preset for all online (main)
// // async function sendPMSMPresetAll(hp, ev){
// //   const btn = ev?.currentTarget;
// //   try{
// //     const dataResp = await fetch('/data');
// //     const data = await dataResp.json();
// //     const onlineSlaves = (data || []).filter(s => s.online);
// //     
// //     let count = 0;
// //     for(let s of onlineSlaves){
// //       await fetch('/settings?id='+s.id+'&serial=&motor=MOTOR+1&hp='+encodeURIComponent(hp));
// //       count++;
// //     }
// //     
// //     flashButton(btn,'btn-flash-ok');
// //     alert('✓ Motor HP set to '+hp+' HP for '+count+' online devices');
// //   }catch(e){
// //     flashButton(btn,'btn-flash-err');
// //     alert('Network Error: '+e);
// //   }
// // }


// // // Global actions
// // async function startAllOnline(){
// //   try{
// //     const r=await fetch('/start-all-online',{method:'POST'});
// //     if(!r.ok){ alert('✗ Start-all failed ('+r.status+')'); return; }
// //     const res=await r.json();
// //     alert('✓ Start sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
// //   }catch(e){ alert('Network Error: '+e); }
// // }
// // async function stopAllOnline(){
// //   try{
// //     const r=await fetch('/stop-all-online',{method:'POST'});
// //     if(!r.ok){ alert('✗ Stop-all failed ('+r.status+')'); return; }
// //     const res=await r.json();
// //     alert('✓ Stop sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
// //   }catch(e){ alert('Network Error: '+e); }
// // }


// // async function retrieveAllParamsMain(){
// //   try{
// //     const d=await fetch('/data').then(r=>r.json());
// //     const ids=(d||[]).filter(x=>x.online).map(x=>x.id);
// //     if(!ids.length){ alert('No online devices'); return; }
// //     alert('Reading parameters from '+ids.length+' devices...');
// //     await refreshAllParams(ids);
// //     alert('✓ Parameters updated for all online devices');
// //   }catch(e){ alert('Network Error: '+e); }
// // }

// // // ids: array of slave IDs to read
// // // maxRetries: how many times to retry failed ones (default 2)
// // async function refreshAllParams(ids, maxRetries = 2) {
// //   // If ids not given, build from /data (same as before)
// //   let targetIds = ids;
// //   if (!targetIds || !targetIds.length) {
// //     const d = await fetch('/data').then(r => r.json());
// //     targetIds = (d || []).filter(x => x.online).map(x => x.id);
// //   }

// //   let pending = [...targetIds];
// //   let attempt = 0;

// //   while (pending.length && attempt <= maxRetries) {
// //     const currentBatch = [...pending];
// //     const failed = [];

// //     await Promise.all(currentBatch.map(async id => {
// //       try {
// //         const data = await fetch('/readparams?id=' + id).then(r => r.json());
// //         if (data && data.success) {
// //           const fm = document.getElementById('freqmax-' + id);
// //           const rv = document.getElementById('ratedvolt-' + id);
// //           if (fm) fm.textContent = (data.freqMax || '0') + ' Hz';
// //           if (rv) rv.textContent = (data.ratedVoltage || '0') + ' V';
// //         } else {
// //           failed.push(id); // logical failure => retry
// //         }
// //       } catch (e) {
// //         failed.push(id);   // network/error => retry
// //       }
// //     }));

// //     pending = failed;
// //     attempt++;
// //   }

// //   // If still pending after retries, you can optionally notify:
// //   if (pending.length) {
// //     alert('Some devices could not provide params even after retry: ' + pending.join(', '));
// //   }
// // }

// // // Serial bulk assign
// // async function assignSerialsToOnline(){
// //   const startSerial=document.getElementById('g_serialNumber').value;
// //   if(!startSerial || startSerial.length<14){ alert('Please complete serial fields'); return; }
// //   try{
// //     const r=await fetch('/assign-serials-bulk',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({startSerial, policy:'online'})});
// //     if(!r.ok){ throw new Error('HTTP '+r.status); }
// //     const data=await r.json();
// //     if(data && data.map){
// //       Object.entries(data.map).forEach(([id,serial])=>{
// //         const el=document.getElementById('serial-'+id);
// //         if(el) el.textContent=serial;
// //       });
// //       alert('✓ Serial numbers assigned to '+Object.keys(data.map).length+' devices');
// //     }else{ alert('No devices updated'); }
// //   }catch(e){ alert('Network Error: '+e); }
// // }

// // // Periodic data refresh
// // function updateData(){
// //   fetch('/data').then(r=>r.json()).then(data=>{
// //     (data||[]).forEach(s=>{
// //       const card=document.getElementById('slave-'+s.id);
// //       if(!card)return;
// //       const mt=document.getElementById('motortype-'+s.id);
// //       const mh=document.getElementById('motorhp-'+s.id);
// //       const fm=document.getElementById('freqmax-'+s.id);
// //       const rv=document.getElementById('ratedvolt-'+s.id);
// //       const sn=document.getElementById('serial-'+s.id);
// //       if(mt)mt.textContent=s.motorType||'Not Set';
// //       if(mh)mh.textContent=s.motorHP?(s.motorHP+' HP'):'Not Set';
// //       if(fm)fm.textContent=(s.freqMax && s.freqMax!=='--')?(s.freqMax+' Hz'):'--';
// //       if(rv)rv.textContent=(s.ratedVolt && s.ratedVolt!=='--')?(s.ratedVolt+' V'):'--';
// //       if(sn)sn.textContent=s.DriveSerialNumber||'--';

// //       if(s.online){
// //         card.classList.remove('offline'); card.classList.add('online');
// //         card.classList.remove('fault','running');
// //         const faultAlert=document.getElementById('faultAlert-'+s.id);
// //         const faultCodeEl=document.getElementById('faultCode-'+s.id);
// //         const faultNameEl=document.getElementById('faultName-'+s.id);
// //         if(s.fault>0){
// //           card.classList.add('fault');
// //           if(faultCodeEl)faultCodeEl.textContent=s.fault;
// //           if(faultNameEl)faultNameEl.textContent=(faultNames[s.fault]||'Unknown');
// //           if(!acknowledgedFaults[s.id]&&faultAlert){ faultAlert.classList.add('show'); }
// //           prevFaults[s.id]=s.fault;
// //         }else{
// //           const fa=document.getElementById('faultAlert-'+s.id);
// //           if(fa)fa.classList.remove('show');
// //           acknowledgedFaults[s.id]=false;
// //           if(s.isRunning)card.classList.add('running');
// //           prevFaults[s.id]=0;
// //         }
// //         const f=document.getElementById('freq-'+s.id);
// //         const v=document.getElementById('volt-'+s.id);
// //         const t=document.getElementById('temp-'+s.id);
// //         const c=document.getElementById('curr-'+s.id);
// //         const r=document.getElementById('runtime-'+s.id);
// //         if(f)f.textContent=s.frequency;
// //         if(v)v.textContent=s.voltage;
// //         if(t)t.textContent=s.temperature;
// //         if(c)c.textContent=s.current;
// //         if(r)r.textContent=s.runtime;
// //       }else{
// //         card.classList.remove('online','fault','running'); card.classList.add('offline');
// //       }
// //     });
// //   });
// // }

// // // Initialize
// // restoreToolbar('tb-serial');
// // restoreToolbar('tb-pmsm');
// // initGlobalSerial();

// // let excludedIds = new Set();

// // // Toggle exclude state when clicking near the left badge area
// // document.addEventListener('click', (ev) => {
// //   const card = ev.target.closest('.slave-card');
// //   if (!card) return;

// //   const rect = card.getBoundingClientRect();
// //   const clickX = ev.clientX - rect.left;

// //   // Only treat clicks in the left 50px as "badge click"
// //   if (clickX > 50) return;

// //   const sid = card.getAttribute('data-slave-id');
// //   if (!sid) return;

// //   if (excludedIds.has(sid)) {
// //     excludedIds.delete(sid);
// //     card.classList.remove('excluded');
// //   } else {
// //     excludedIds.add(sid);
// //     card.classList.add('excluded');
// //   }
// // });

// // // Used in sendSheetThenStopAll()
// // function getExcludedIds() {
// //   return Array.from(excludedIds);
// // }

// // setInterval(updateData,600);
// // </script>
// // </body></html>
// // )rawliteral";
// //   return html;
// // }
// // // buildIndexPage() — Full code, conservative layout (no breaking overrides):
// // // - Keeps your original card/pill styles intact
// // // - Adds collapsible toolbars (Serial Builder + presets/global actions)
// // // - Adds preset buttons (bulk + single device)
// // // - Adds global actions: Start all, Stop all, Send to sheet + Stop, Retrieve params (all)
// // // - Adds compact inline info row (FMAX, R.VOLT, SERIAL)
// // // - Adds SAFE multi-column grid only on wide screens via #slaveGrid media queries
// // // - Optional Compact view toggle (hides toolbars and info rows)



// // void handleAssignSerialsBulk() {
// //   if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
// //   String body = server.arg("plain");
// //   StaticJsonDocument<512> doc;
// //   if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

// //   String startSerial = doc["startSerial"] | "";
// //   String policy = doc["policy"] | "online";
// //   if (startSerial.length() < 14) { server.send(400, "application/json", "{\"success\":false,\"error\":\"serial_too_short\"}"); return; }

// //   String prefix = startSerial.substring(0, startSerial.length() - 5);
// //   int base = startSerial.substring(startSerial.length() - 5).toInt();

// //   DynamicJsonDocument resp(2048);
// //   JsonObject map = resp.createNestedObject("map");

// //   int i = 0;
// //   for (auto &s : slaves) {
// //     if (policy == "online") {
// //       bool online = (s.rawJson.length() > 0);
// //       if (!online) continue;
// //     }
// //     char buf[6]; snprintf(buf, sizeof(buf), "%05d", base + i);
// //     String serial = prefix + String(buf);

// //     // Update your state
// //     s.serialNumber = serial;
// //     s.DriveSerialNumber = serial;

// //     map[s.id] = serial;
// //     i++;
// //   }
// //   resp["success"] = true;
// //   String out; serializeJson(resp, out);
// //   server.send(200, "application/json", out);
// // }

// // void handleSendMotorBroadcast() {
// //   if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
// //   String body = server.arg("plain");
// //   StaticJsonDocument<512> doc;
// //   if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

// //   String motor = doc["motor"] | "";
// //   String hp    = doc["hp"]    | "";
// //   String target= doc["target"]| "online";

// //   DynamicJsonDocument resp(2048);
// //   JsonArray affected = resp.createNestedArray("affectedIds");

// //   for (auto &s : slaves) {
// //     if (target == "online") {
// //       bool online = (s.rawJson.length() > 0);
// //       if (!online) continue;
// //     }
// //     // Update cached UI state
// //     s.motorType = motor;
// //     s.motorHP   = hp;

// //     // If pushing to slaves over IP/HTTP is required, do it here; otherwise master-only state is enough for UI
// //     // Example: if each slave has IP stored as s.ip:
// //     if (s.ip.length()) {
// //       HTTPClient http;
// //       String url = String("http://") + s.ip + "/setmotor?motor=" + urlEncode(motor) + "&hp=" + hp;
// //       http.begin(url);
// //       http.setTimeout(3000);
// //       http.GET(); // ignore response; we'll verify by readback
// //       http.end();
// //     }
// //     affected.add(s.id);
// //   }
// //   resp["success"] = true;
// //   String out; serializeJson(resp, out);
// //   server.send(200, "application/json", out);
// // }

// // // Utility for URL encoding (if not already present)
// // String urlEncode(const String &s) {
// //   String out;
// //   char c;
// //   char code0, code1, code2;
// //   for (int i = 0; i < (int)s.length(); i++) {
// //     c = s.charAt(i);
// //     if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += c;
// //     else if (c == ' ') out += '+';
// //     else {
// //       code1 = (c & 0xF) + '0';
// //       if ((c & 0xF) > 9) code1 = (c & 0xF) - 10 + 'A';
// //       code0 = (c >> 4) + '0';
// //       if ((c >> 4) > 9) code0 = (c >> 4) - 10 + 'A';
// //       code2 = '\0';
// //       out += '%'; out += code0; out += code1;
// //     }
// //   }
// //   return out;
// // }

// // void handleStartAllOnline() {
// //   DynamicJsonDocument resp(1024);
// //   JsonArray arr = resp.createNestedArray("affectedIds");
// //   for (auto &s : slaves) {
// //     bool online = (s.rawJson.length() > 0);
// //     if (!online) continue;
// //     // Reuse your existing start path:
// //     // If slaves accept master’s HTTP command by id:
// //     // http://<master-ip>/start?id=<id> is local; for direct-to-slave over IP, use s.ip
// //     if (s.ip.length()) {
// //       HTTPClient http;
// //       String url = String("http://") + s.ip + "/start";
// //       http.begin(url);
// //       http.setTimeout(1000);
// //       http.GET();
// //       http.end();
// //       arr.add(s.id);
// //     } else {
// //       // fallback: call internal command by id to your own route
// //       // build a synthetic request if you have a helper; otherwise skip
// //     }
// //   }
// //   resp["success"] = true;
// //   String out; serializeJson(resp, out);
// //   server.send(200, "application/json", out);
// // }

// // void handleStopAllOnline() {
// //   DynamicJsonDocument resp(1024);
// //   JsonArray arr = resp.createNestedArray("affectedIds");
// //   for (auto &s : slaves) {
// //     bool online = (s.rawJson.length() > 0);
// //     if (!online) continue;
// //     if (s.ip.length()) {
// //       HTTPClient http;
// //       String url = String("http://") + s.ip + "/stop";
// //       http.begin(url);
// //       http.setTimeout(1000);
// //       http.GET();
// //       http.end();
// //       arr.add(s.id);
// //     }
// //   }
// //   resp["success"] = true;
// //   String out; serializeJson(resp, out);
// //   server.send(200, "application/json", out);
// // }

// // void handleSheetThenStopAllOnline() {
// //   // Parse JSON body (increase buffer size for serials map)
// //   DynamicJsonDocument req(4096);
// //   deserializeJson(req, server.arg("plain"));
// //   JsonArray ids = req["ids"].as<JsonArray>();
// //   JsonObject transformerSerials = req["transformerSerials"].as<JsonObject>();

// //   // Helper: true if slaveId is in POSTed array
// //   auto is_selected = [&](String slaveId) {
// //     for (JsonVariant v : ids) {
// //       if (String(v.as<const char*>()) == slaveId) return true;
// //     }
// //     return false;
// //   };

// //   DynamicJsonDocument resp(8192);
// //   JsonArray sent = resp.createNestedArray("sentToSheet");
// //   JsonArray stopped = resp.createNestedArray("stopped");

// //   for (auto &s : slaves) {
// //     if (!is_selected(s.id)) continue;  // Only include checked-in client!
// //     bool online = (s.rawJson.length() > 0);
// //     if (!online) continue;

// //     // Get transformer serial for this slave from payload
// //     String t_serial = transformerSerials[s.id] | "";

// //     // Build JSON for sheet logging
// //     StaticJsonDocument<2048> payload;
// //     payload["action"] = "logDriveData";
// //     payload["slaveId"] = s.id;
// //     payload["serialNumber"] = s.DriveSerialNumber;
// //     payload["motorType"] = s.motorType;
// //     payload["motorHP"] = s.motorHP;
// //     payload["freqMax"] = s.freqMax;
// //     payload["ratedVoltage"] = s.ratedVoltage;

// //     if (s.rawJson.length()) {
// //       StaticJsonDocument<1024> doc;
// //       if (!deserializeJson(doc, s.rawJson)) {
// //         JsonObject d = doc["drive_data"];
// //         payload["currentFreq"] = (int)d["Motor_Run_Freq"];
// //         payload["current"] = String((float)d["motor_current"] / 100.0, 2);
// //         payload["voltage"] = String((float)d["DC_volts"] / 10.0, 1);
// //         payload["temperature"] = String((float)d["device_temperature"] / 10.0, 1);
// //         payload["actualHead"] = String((float)d["Actual_Head"] / 10.0, 1);
// //         payload["actualFlow"] = String((float)d["Actual_Flow"] / 10.0, 1);
// //         payload["totalRunHours"] = (int)d["Total_Run_Hours"];
// //         payload["kwh"] = String((float)d["KWH"] / 10.0, 2);
// //         payload["totalFlow"] = (int)d["Total_Flow"];
// //         payload["pvCurrent"] = String((float)d["PV_Current"] / 100.0, 2);
// //         payload["softwareVersion"] = (int)d["Software_version"];
// //         payload["softwareVersion"] = String((float)d["Software_version"] / 100.0, 2);
// //         payload["motorRPM"] = (int)d["Motor_RPM"];
// //         payload["motorVLL"] = String((float)d["motor_vll"] / 10.0, 1);
// //         payload["currentWPhase"] = String((float)d["motor_current_w_ph"] / 100.0, 2);
// //         payload["currentVPhase"] = String((float)d["motor_current_v_ph"] / 100.0, 2);
// //         payload["currentUPhase"] = String((float)d["motor_current_u_ph"] / 100.0, 2);
// //         payload["driveMode"] = (int)d["drive_mode"];
// //         payload["additionalStatus"] = (int)d["Additional_status"];
// //       }
// //     }

// //     payload["transformerSerial"] = t_serial;

// //     unsigned long currentRunTime = s.totalRunTime;
// //     if (s.wasRunning && s.runStartTime > 0) {
// //       currentRunTime += ((millis() / 1000) - s.runStartTime);
// //     }
// //     payload["runTime"] = currentRunTime;

// //     String jsonString; serializeJson(payload, jsonString);

// //     // Send to Google Sheets
// //     if (String(GOOGLE_SHEETS_URL).length() > 10) {
// //       HTTPClient http;
// //       String url = String(GOOGLE_SHEETS_URL) + "?action=logDriveData";
// //       http.begin(url);
// //       http.addHeader("Content-Type","application/json");
// //       http.setTimeout(100);
// //       int code = http.POST(jsonString);
// //       http.end();
// //       if (code >= 200 && code < 300) sent.add(s.id);
// //     }

// //     // Stop device after sending
// //     if (s.ip.length()) {
// //       HTTPClient http2;
// //       String url2 = String("http://") + s.ip + "/stop";
// //       http2.begin(url2);
// //       http2.setTimeout(2000);
// //       http2.GET();
// //       http2.end();
// //       stopped.add(s.id);
// //     }
// //   }

// //   resp["success"] = true;
// //   String out; serializeJson(resp, out);
// //   server.send(200, "application/json", out);
// // }




// // void handleSendToSheet() {
// //   if (!server.hasArg("id")) {
// //     server.send(400, "application/json", "{\"success\":false,\"message\":\"Missing slave ID\"}");
// //     return;
// //   }
  
// //   String sid = server.arg("id");

// //   // Find slave
// //   SlaveData* targetSlave = nullptr;
// //   for (auto &s : slaves) {
// //     if (s.id == sid) {
// //       targetSlave = &s;
// //       break;
// //     }
// //   }
  
// //   if (!targetSlave) {
// //     // Serial.println("✗ Slave not found");
// //     server.send(404, "application/json", "{\"success\":false,\"message\":\"Slave not found\"}");
// //     return;
// //   }
  
// //   // Parse current drive data
// //   StaticJsonDocument<2048> doc;
// //   DeserializationError err = deserializeJson(doc, targetSlave->rawJson);
  
// //   if (err) {
// //     server.send(500, "application/json", "{\"success\":false,\"message\":\"Invalid slave data\"}");
// //     return;
// //   }
  
// //   JsonObject d = doc["drive_data"];
  
// //   // Calculate current runtime including active session
// //   unsigned long currentRunTime = targetSlave->totalRunTime;
// //   if (targetSlave->wasRunning && targetSlave->runStartTime > 0) {
// //     currentRunTime += ((millis() / 1000) - targetSlave->runStartTime);
// //   }
  
// //   // Build JSON payload
// //   StaticJsonDocument<2048> payload;
// //   payload["action"] = "logDriveData";
// //   payload["slaveId"] = targetSlave->id;
// //   payload["serialNumber"] = targetSlave->DriveSerialNumber;
// //   payload["motorType"] = targetSlave->motorType;
// //   payload["motorHP"] = targetSlave->motorHP;
// //   payload["freqMax"] = targetSlave->freqMax;
// //   payload["ratedVoltage"] = targetSlave->ratedVoltage;
// //   payload["currentFreq"] = (int)d["Motor_Run_Freq"];
// //   payload["current"] = String((float)d["motor_current"] / 100.0, 2);
// //   payload["voltage"] = String((float)d["DC_volts"] / 10.0, 1);
// //   payload["temperature"] = String((float)d["device_temperature"] / 10.0, 1);
// //   payload["runTime"] = currentRunTime;  // ← Use calculated runtime instead of stored
// //   payload["actualHead"] = String((float)d["Actual_Head"] / 10.0, 1);
// //   payload["actualFlow"] = String((float)d["Actual_Flow"] / 10.0, 1);
// //   payload["totalRunHours"] = (int)d["Total_Run_Hours"];
// //   payload["kwh"] = String((float)d["KWH"] / 10.0, 2);
// //   payload["totalFlow"] = (int)d["Total_Flow"];
// //   payload["pvCurrent"] = String((float)d["PV_Current"] / 100.0, 2);
// //   payload["softwareVersion"] = (int)d["Software_version"];
// //   payload["motorRPM"] = (int)d["Motor_RPM"];
// //   payload["motorVLL"] = String((float)d["motor_vll"] / 10.0, 1);
// //   payload["currentWPhase"] = String((float)d["motor_current_w_ph"] / 100.0, 2);
// //   payload["currentVPhase"] = String((float)d["motor_current_v_ph"] / 100.0, 2);
// //   payload["currentUPhase"] = String((float)d["motor_current_u_ph"] / 100.0, 2);
// //   payload["driveMode"] = (int)d["drive_mode"];
// //   payload["additionalStatus"] = (int)d["Additional_status"];
  
// //   String jsonString;
// //   serializeJson(payload, jsonString);
  
// //   // Send to Google Sheets as POST with JSON body
// //   HTTPClient http;
// //   http.begin(String(GOOGLE_SHEETS_URL) + "?action=logDriveData");
// //   http.addHeader("Content-Type", "application/json");
// //   http.setTimeout(100);
  
// //   int code = http.POST(jsonString);
// //   String response = http.getString();
// //   http.end();
  
// //   Serial.println("Response code: " + String(code));
// //   Serial.println("Response: " + response);
  
// //   if (code == 200 || code == 302) {
// //     // Serial.println("✓ Data sent to Google Sheets successfully");
// //     // Serial.println("=============================");
// //     server.send(200, "application/json", "{\"success\":true,\"message\":\"Data sent successfully\"}");
// //   } else {
// //     server.send(500, "application/json", "{\"success\":false,\"message\":\"Failed to send to Google Sheets\"}");
// //   }
// // }

// // // ========== Build JSON ==========
// // String buildDataJSON() {
// //   String json = "[";
// //   bool first = true;
  
// //   for (auto &s : slaves) {
// //     if (!first) json += ",";
// //     first = false;
    
// //     StaticJsonDocument<2048> doc;
// //     DeserializationError err = deserializeJson(doc, s.rawJson);
// //     bool online = (!err && s.rawJson.length() > 0);
    
// //     json += "{\"id\":\"" + s.id + "\",\"online\":" + String(online ? "true" : "false");
    
// //     // ALWAYS include motor config (even if offline)
// //     json += ",\"motorType\":\"" + getMotorTypeName(s.motorType) + "\"";
// //     json += ",\"motorHP\":\"" + s.motorHP + "\"";
// //     json += ",\"DriveSerialNumber\":\"" + s.DriveSerialNumber + "\"";
// //     json += ",\"freqMax\":\"" + (s.paramsValid ? String(s.freqMax) : "--") + "\"";
// //     json += ",\"ratedVolt\":\"" + (s.paramsValid ? String(s.ratedVoltage) : "--") + "\"";
    
// //     if (online) {
// //       JsonObject d = doc["drive_data"];
// //       int motorFreq = (int)d["Motor_Run_Freq"];
// //       bool isRunning = (motorFreq > 0);
// //       int faultCode = (int)d["fault_state"];
      
// //       unsigned long currentRunTime = s.totalRunTime;
// //       if (s.wasRunning && s.runStartTime > 0) {
// //         currentRunTime += ((millis() / 1000) - s.runStartTime);
// //       }
      
// //       json += ",\"frequency\":" + String(motorFreq);
// //       json += ",\"voltage\":\"" + String((float)d["DC_volts"] / 10.0, 1) + "\"";
// //       json += ",\"temperature\":\"" + String((float)d["device_temperature"] / 10.0, 1) + "\"";
// //       json += ",\"current\":\"" + String((float)d["motor_current"] / 100.0, 2) + "\"";
// //       json += ",\"fault\":" + String(faultCode);
// //       json += ",\"faultName\":\"" + getFaultName(faultCode) + "\"";
// //       json += ",\"isRunning\":" + String(isRunning ? "true" : "false");
// //       json += ",\"runtime\":\"" + formatRunTime(currentRunTime) + "\"";
// //     }
    
// //     json += "}";
// //   }
  
// //   json += "]";
// //   return json;
// // }

// // void setup() {
// //   Serial.begin(115200);
// //   delay(500);

// //   initializeSlaves();

// //   // FIXED: AP first with MAX 8 CLIENTS (was default 4)
// //   WiFi.mode(WIFI_AP_STA);
// //   WiFi.softAPConfig(IPAddress(192,168,4,1), IPAddress(192,168,4,1), IPAddress(255,255,255,0));
// //   WiFi.softAP(AP_SSID, AP_PASS, 1, 0, 10);  // ← CHANNEL 1, HIDDEN 0, MAX_CLIENTS 8
  
// //   Serial.print("AP IP: ");
// //   // Serial.println(WiFi.softAPIP());

// //   // STA connection
// //   WiFi.setHostname("master");
// //   WiFi.begin(STA_SSID, STA_PASS);
// //   Serial.print("Connecting");
// //   unsigned long start = millis();
// //   while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
// //     delay(300);
// //     Serial.print(".");
// //   }
// //   if (WiFi.status() == WL_CONNECTED) {
// //     // Serial.println("\nWiFi OK: " + WiFi.localIP().toString());
// //     configTime(0, 0, "pool.ntp.org");
// //   }

// //   if (MDNS.begin("master")) {
// //     MDNS.addService("http", "tcp", 80);
// //     // Serial.println("mDNS: http://master.local");
// //   } else {
// //     // Serial.println("mDNS failed to start");
// //     return;
// //   }

// //   // All your existing routes
// //   server.on("/submit", HTTP_POST, handleSubmit);
// //   server.on("/", HTTP_GET, []() { server.send(200, "text/html", buildIndexPage()); });
// //   server.on("/data", HTTP_GET, []() { server.send(200, "application/json", buildDataJSON()); });
// //   server.on("/settings", HTTP_GET, handleSettings);
// //   server.on("/sendmotor", HTTP_GET, handleSendMotorConfig);
// //   server.on("/readparams", HTTP_GET, handleReadMotorParams);
// //   server.on("/start", HTTP_GET, handleStart);
// //   server.on("/stop", HTTP_GET, handleStop);
// //   server.on("/reset", HTTP_GET, handleReset);
// //   server.on("/saveserial", handleSaveSerial); 
// //   server.on("/sendtosheet", handleSendToSheet);
// //   server.on("/assign-serials-bulk", HTTP_POST, handleAssignSerialsBulk);
// //   server.on("/sendmotor-broadcast", HTTP_POST, handleSendMotorBroadcast);
// //   server.on("/start-all-online", HTTP_POST, handleStartAllOnline);
// //   server.on("/stop-all-online", HTTP_POST, handleStopAllOnline);
// //   server.on("/sheet-then-stop-all-online", HTTP_POST, handleSheetThenStopAllOnline);
  
// //   server.begin();
// //   // Serial.println("Server started! Max 8 slave connections.");
// // }


// // void debugPrintSlots() {
// //   static unsigned long lastPrint = 0;
// //   unsigned long now = millis();
// //   if (now - lastPrint < 1000) return;   // once per second
// //   lastPrint = now;

// //   // Serial.println("---- SLOT SNAPSHOT ----");
// //   for (auto &s : slaves) {
// //     StaticJsonDocument<2048> doc;
// //     DeserializationError err = deserializeJson(doc, s.rawJson);
// //     bool online = (!err && s.rawJson.length() > 0);

// //     Serial.print("ID ");
// //     Serial.print(s.id);
// //     Serial.print(" | len=");
// //     Serial.print(s.rawJson.length());
// //     Serial.print(" | parse=");
// //     Serial.print(err.c_str());
// //     Serial.print(" | online=");
// //     Serial.println(online ? "YES" : "NO");
// //   }
// //   // Serial.println("-----------------------");
// //   return;
// // }


// // void loop() {
// //   server.handleClient();
// //   debugPrintSlots();
// // }

// // =======================12/01/2026=======================


// #include <dummy.h>
// #include <WiFi.h>
// #include <WebServer.h>
// #include <HTTPClient.h>
// #include <ArduinoJson.h>
// #include <vector>
// #include <ESPmDNS.h>

// // --------- USER CONFIG ----------
// // const char* STA_SSID = "HEXMOTO_OFFICE2G";
// // const char* STA_PASS = "Hexmoto*Finance#1";

// const char* STA_SSID = "Hexmoto_EXT";
// const char* STA_PASS = "HEX@12345678";

// const char* AP_SSID  = "MasterAP";                
// const char* AP_PASS  = "masterap123";             

// // const char* GOOGLE_SHEETS_URL = "";
// // const char* GOOGLE_SHEETS_URL = "https://script.google.com/macros/s/AKfycbwGfYebBCZoxZOrvvkVCgrW0WTG1WyFQLjJ8R_h39DHdGdpMt8ykG5gGxN3l92l0NwqBA/exec";

// WebServer server(80);

// // ---------- SLAVE IDS ----------
// const int TOTAL_SLAVES = 10;
// String SLAVE_IDS[] = {"01", "02", "03", "04", "05", "06", "07", "08", "09", "10"};

// // ---------- Fault Names Mapping ----------
// String getFaultName(int faultCode) {
//   switch(faultCode) {
//     case 0: return "NO Fault";
//     case 1: return "DC UV Fault";
//     case 2: return "DC OV Fault";
//     case 3: return "OC in Run";
//     case 4: return "Inverse OL";
//     case 5: return "Over Temp";
//     case 6: return "Output SC";
//     case 7: return "Earth Fault";
//     case 8: return "Unbalance";
//     case 9: return "EXT 1 FLT";
//     case 10: return "Phase Fail";
//     case 11: return "COMM Fail";
//     case 12: return "SURGE PV";
//     case 13: return "Drive OFF";
//     case 14: return "Motor Stall";
//     case 15: return "Over Speed";
//     case 16: return "EXT 2 FLT";
//     case 17: return "Load DisCntd";
//     case 18: return "DRY RUN!";
//     case 19: return "WATER Level";
//     case 20: return "CONTROL Err";
//     case 21: return "DC LOW";
//     case 22: return "DC HIGH";
//     default: return "Unknown Fault";
//   }
// }

// // ---------- Motor Type Name Mapping ----------
// String getMotorTypeName(const String &motorType) {
//   if (motorType == "MOTOR 1") return "PMSM";
//   if (motorType == "MOTOR 2") return "ACIM";
//   if (motorType == "MOTOR 3") return "CHOKE";
//   return motorType; // Return as-is if unknown
// }

// // ---------- Slave Data Structure ----------
// struct SlaveData {
//   String id;
//   String ip;
//   String DriveSerialNumber;          // ← Serial number stored here!
//   String lastUpdate;
//   String rawJson;
//   String gs_status;
//   unsigned long runStartTime;
//   unsigned long totalRunTime;
//   bool wasRunning;
//   String serialNumber;
//   String motorType;
//   String motorHP;
//   uint16_t freqMax;
//   uint16_t controlType;
//   uint16_t ratedVoltage;
//   bool paramsValid;
// };

// std::vector<SlaveData> slaves;

// // ---------- Initialize All Slaves ----------
// void initializeSlaves() {
//   for (int i = 0; i < TOTAL_SLAVES; i++) {
//     SlaveData s;
//     s.id = SLAVE_IDS[i];
//     s.ip = "";
//     s.lastUpdate = "";
//     s.rawJson = "";
//     s.gs_status = "N/A";
//     s.runStartTime = 0;
//     s.totalRunTime = 0;
//     s.wasRunning = false;
//     s.serialNumber = "";
//     s.DriveSerialNumber ="";
//     s.motorType = "MOTOR 1";
//     s.motorHP = "1";
//     s.freqMax = 0;
//     s.controlType = 0;
//     s.ratedVoltage = 0;
//     s.paramsValid = false;
//     slaves.push_back(s);
//   }
//   // Serial.println("Initialized " + String(TOTAL_SLAVES) + " slave placeholders");
// }


// // ---------- Find or Create Slave ----------
// SlaveData* findOrCreateSlave(const String &id, const String &ip = "") {
//   for (auto &s : slaves) {
//     if (s.id == id) {
//       if (ip.length() > 0) s.ip = ip;
//       return &s;
//     }
//   }
//   // Serial.println("WARNING: Slave ID '" + id + "' not found in predefined list!");
//   return nullptr;
// }


// // ---------- Time Utility ----------
// String nowISO() {
//   time_t t = time(nullptr);
//   struct tm *tm = localtime(&t);
//   char buf[64];
//   if (tm) strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
//   else strcpy(buf, "unknown");
//   return String(buf);
// }

// // ---------- Format Run Time (MM:SS) ----------
// String formatRunTime(unsigned long seconds) {
//   unsigned long minutes = seconds / 60;
//   unsigned long secs = seconds % 60;
//   char buf[8];
//   sprintf(buf, "%02lu:%02lu", minutes, secs);
//   return String(buf);
// }

// // ---------- Flatten JSON ----------
// String flattenJSON(const String &input) {
//   StaticJsonDocument<2048> inDoc;
//   DeserializationError err = deserializeJson(inDoc, input);
//   if (err) return input;

//   StaticJsonDocument<2048> flat;
//   for (JsonPair kv : inDoc.as<JsonObject>()) {
//     if (String(kv.key().c_str()) != "drive_data") {
//       flat[kv.key()] = kv.value();
//     }
//   }

//   if (inDoc.containsKey("drive_data")) {
//     JsonObject data = inDoc["drive_data"].as<JsonObject>();
//     for (JsonPair kv : data) {
//       flat[kv.key()] = kv.value();
//     }
//   }

//   String output;
//   serializeJson(flat, output);
//   return output;
// }


// void handleSaveSerial() {
//   if (!server.hasArg("id") || !server.hasArg("serial")) {
//     // Serial.println("✗ Missing parameters");
//     server.send(400, "text/plain", "Missing parameters");
//     return;
//   }
  
//   String sid = server.arg("id");
//   String serial = server.arg("serial");
  
//   // Store in master
//   bool found = false;
//   for (auto &s : slaves) {
//     if (s.id == sid) {
//       s.serialNumber = serial;
//       s.DriveSerialNumber = serial;
//       // Serial.println("Assined Serial number is : " + s.DriveSerialNumber);
//       // Serial.println("✓ Serial number saved successfully in master");
//       // Serial.println("=============================");
//       found = true;
//       break;
//     }
//   }
  
//   if (!found) {
//     // Serial.println("✗ Slave not found in list");
//     // Serial.println("=============================");
//     server.send(404, "text/plain", "Slave not found");
//     return;
//   }
  
//   server.send(200, "text/plain", "Serial number saved");
// }

// // // ---------- Handle POST from Slave ----------
// // void handleSubmit() {
// //   if (server.method() != HTTP_POST) {
// //     server.send(405, "text/plain", "Method Not Allowed");
// //     return;
// //   }

// //   String body = server.arg("plain");
// //   if (body.isEmpty()) {
// //     server.send(400, "text/plain", "Empty body");
// //     return;
// //   }

// //   StaticJsonDocument<1024> doc;
// //   DeserializationError err = deserializeJson(doc, body);
// //   String sid;
  
// //   if (!err && doc.containsKey("slave_id")) {
// //     sid = String((const char*)doc["slave_id"]);
    
// //     if (sid.startsWith("slave-")) {
// //       String numPart = sid.substring(6);
// //       int num = numPart.toInt();
// //       sid = (num < 10) ? "0" + String(num) : String(num);
// //     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
// //       sid = "0" + sid;
// //     }
// //   } else {
// //     sid = server.client().remoteIP().toString();
// //   }

// //   // Serial.println("\n=== Received data from Slave: " + sid + " ===");

// //   String slaveIP = server.client().remoteIP().toString();
// //   SlaveData* rec = findOrCreateSlave(sid, slaveIP);
  
// //   if (rec) {
// //     rec->lastUpdate = nowISO();
// //     rec->rawJson = body;
    
// //     if (!err) {
// //       JsonObject d = doc["drive_data"];
// //       int motorFreq = (int)d["Motor_Run_Freq"];
// //       bool isRunning = (motorFreq > 0);
      
// //       unsigned long now = millis() / 1000;
      
// //       if (isRunning && !rec->wasRunning) {
// //         rec->runStartTime = now;
// //         rec->wasRunning = true;
// //       } else if (!isRunning && rec->wasRunning) {
// //         if (rec->runStartTime > 0) {
// //           rec->totalRunTime += (now - rec->runStartTime);
// //         }
// //         rec->wasRunning = false;
// //         rec->runStartTime = 0;
// //       }
// //     }
    
// //     // Serial.println("✓ Updated slave " + sid);
// //   }

// //   String flatJson = flattenJSON(body);

// //   String gsStatus = "NOT SENT";
// //   if (String(GOOGLE_SHEETS_URL).length() > 10) {
// //     HTTPClient http;
// //     http.begin(GOOGLE_SHEETS_URL);
// //     http.addHeader("Content-Type", "application/json");
// //     int httpCode = http.POST(flatJson);
// //     if (httpCode > 0) {
// //       String payload = http.getString();
// //       gsStatus = (httpCode >= 200 && httpCode < 300) ? String("OK ") + String(httpCode) : String("ERR ") + String(httpCode);
// //     } else {
// //       gsStatus = String("HTTP_FAIL: ") + http.errorToString(httpCode);
// //     }
// //     http.end();
// //   }

// //   if (rec) rec->gs_status = gsStatus;

// //   StaticJsonDocument<256> resp;
// //   resp["status"] = "received";
// //   resp["slave"] = sid;
// //   String respStr;
// //   serializeJson(resp, respStr);
// //   server.send(200, "application/json", respStr);
// // }

// // ---------- Handle POST from Slave ----------
// // void handleSubmit() {
// //   if (server.method() != HTTP_POST) {
// //     server.send(405, "text/plain", "Method Not Allowed");
// //     return;
// //   }

// //   String body = server.arg("plain");
// //   if (body.isEmpty()) {
// //     server.send(400, "text/plain", "Empty body");
// //     return;
// //   }

// //   // Bigger doc to avoid overflow when 5+ slaves or more fields
// //   StaticJsonDocument<2048> doc;
// //   DeserializationError err = deserializeJson(doc, body);

// //   String sid;

// //   if (!err && doc.containsKey("slave_id")) {
// //     sid = String((const char*)doc["slave_id"]);

// //     // Debug: see what is coming
// //     Serial.println("\n=== HANDLE SUBMIT ===");
// //       Serial.print("Body: ");
// //       Serial.println(body);  
// //     // Serial.print("Raw slave_id: ");
// //     // Serial.println(sid);

// //     // Normalization for forms like "slave-1", "1"
// //     if (sid.startsWith("slave-")) {
// //       String numPart = sid.substring(6);
// //       int num = numPart.toInt();
// //       sid = (num < 10) ? "0" + String(num) : String(num);
// //     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
// //       sid = "0" + sid;
// //     }
// //   } else {
// //     if (err) {
// //       Serial.print("JSON ERROR in handleSubmit: ");
// //       Serial.println(err.c_str());
// //     }
// //     sid = server.client().remoteIP().toString();
// //   }



// //   Serial.print("Normalized SID: ");
// //   Serial.println(sid);

// //   String slaveIP = server.client().remoteIP().toString();
// //   SlaveData* rec = findOrCreateSlave(sid, slaveIP);

// //   if (!rec) {
// //     Serial.println("WARNING: Slave ID not found in predefined list!");
// //   }

// //   if (rec) {
// //     rec->lastUpdate = nowISO();
// //     rec->rawJson = body;

// //   Serial.print("Slot ");
// //   Serial.print(rec->id);
// //   Serial.print(" rawJson len = ");
// //   Serial.println(rec->rawJson.length());

// //     if (!err) {
// //       JsonObject d = doc["drive_data"];
// //       int motorFreq = (int)d["Motor_Run_Freq"];
// //       bool isRunning = (motorFreq > 0);

// //       unsigned long now = millis() / 1000;

// //       if (isRunning && !rec->wasRunning) {
// //         rec->runStartTime = now;
// //         rec->wasRunning = true;
// //       } else if (!isRunning && rec->wasRunning) {
// //         if (rec->runStartTime > 0) {
// //           rec->totalRunTime += (now - rec->runStartTime);
// //         }
// //         rec->wasRunning = false;
// //         rec->runStartTime = 0;
// //       }
// //     }

// //     Serial.println("✓ Updated slave " + sid);
// //   }

// //   // --------- IMPORTANT CHANGE ----------
// //   // Remove per-submit Google Sheets POST to avoid blocking other slaves.
// //   // All sheet logging should be done from your explicit "Send to Sheet"
// //   // or "/sheet-then-stop-all-online" endpoint using stored rec->rawJson.

// //   String gsStatus = "NOT SENT";
// //   if (rec) rec->gs_status = gsStatus;
// //   // -------------------------------------

// //   StaticJsonDocument<512> resp;
// //   resp["status"] = "received";
// //   resp["slave"] = sid;
// //   String respStr;
// //   serializeJson(resp, respStr);
// //   server.send(200, "application/json", respStr);
// // }

// // ---------- Handle POST from Slave ----------
// void handleSubmit() {
//   if (server.method() != HTTP_POST) {
//     server.send(405, "text/plain", "Method Not Allowed");
//     return;
//   }

//   String body = server.arg("plain");
//   if (body.isEmpty()) {
//     server.send(400, "text/plain", "Empty body");
//     return;
//   }

//   Serial.println("\n=== HANDLE SUBMIT ===");
//   Serial.print("Body: ");
//   Serial.println(body);

//   // Bigger doc to avoid overflow when many fields
//   StaticJsonDocument<4096> doc;
//   DeserializationError err = deserializeJson(doc, body);

//   String sid;

//   if (!err && doc.containsKey("slave_id")) {
//     sid = String((const char*)doc["slave_id"]);

//     Serial.print("Raw slave_id: ");
//     Serial.println(sid);

//     // Normalize forms like "slave-1" or "1" to "01"
//     if (sid.startsWith("slave-")) {
//       String numPart = sid.substring(6);
//       int num = numPart.toInt();
//       sid = (num < 10) ? "0" + String(num) : String(num);
//     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
//       sid = "0" + sid;
//     }
//   } else {
//     if (err) {
//       Serial.print("JSON ERROR in handleSubmit: ");
//       Serial.println(err.c_str());
//     }
//     sid = server.client().remoteIP().toString();
//   }

//   Serial.print("Normalized SID: ");
//   Serial.println(sid);

//   String slaveIP = server.client().remoteIP().toString();
//   SlaveData* rec = findOrCreateSlave(sid, slaveIP);

//   if (!rec) {
//     Serial.println("WARNING: Slave ID not found in predefined list!");
//   }

//   if (rec) {
//     rec->lastUpdate = nowISO();
//     rec->rawJson = body;

//     Serial.print("Slot ");
//     Serial.print(rec->id);
//     Serial.print(" rawJson len = ");
//     Serial.println(rec->rawJson.length());

//     if (!err) {
//       JsonObject d = doc["drive_data"];
//       int motorFreq = (int)d["Motor_Run_Freq"];
//       bool isRunning = (motorFreq > 0);

//       unsigned long now = millis() / 1000;

//       if (isRunning && !rec->wasRunning) {
//         rec->runStartTime = now;
//         rec->wasRunning = true;
//       } else if (!isRunning && rec->wasRunning) {
//         if (rec->runStartTime > 0) {
//           rec->totalRunTime += (now - rec->runStartTime);
//         }
//         rec->wasRunning = false;
//         rec->runStartTime = 0;
//       }
//     }

//     Serial.println("✓ Updated slave " + sid);
//   }

//   // No per-submit Google Sheets call here; sheet logging is done elsewhere.
//   String gsStatus = "NOT SENT";
//   if (rec) rec->gs_status = gsStatus;

//   StaticJsonDocument<256> resp;
//   resp["status"] = "received";
//   resp["slave"] = sid;
//   String respStr;
//   serializeJson(resp, respStr);
//   server.send(200, "application/json", respStr);
// }


// // ---------- Handle Settings Update ----------
// void handleSettings() {
//   if (!server.hasArg("id") || !server.hasArg("serial") || !server.hasArg("motor") || !server.hasArg("hp")) {
//     server.send(400, "text/plain", "Missing parameters");
//     return;
//   }
  
//   String sid = server.arg("id");
//   String serial = server.arg("serial");
//   String motor = server.arg("motor");
//   String hp = server.arg("hp");
  
//   for (auto &s : slaves) {
//     if (s.id == sid) {
//       s.serialNumber = serial;
//       s.motorType = motor;
//       s.motorHP = hp;
//       // Serial.println("Settings updated for " + sid);
//       server.send(200, "text/plain", "OK");
//       return;
//     }
//   }
//   server.send(404, "text/plain", "Not found");
// }

// void handleSendMotorConfig() {
//   if (!server.hasArg("id") || !server.hasArg("motor") || !server.hasArg("hp")) {
//     server.send(400, "text/plain", "Missing parameters");
//     return;
//   }
  
//   String sid = server.arg("id");
//   String motor = server.arg("motor");
//   String hp = server.arg("hp");
  
//   // Serial.println("\n=== Send Motor Config ===");
//   // Serial.println("Slave ID: " + sid);
  
//   String slaveIP = "";
//   for (auto &s : slaves) {
//     if (s.id == sid && s.ip.length() > 0) {
//       slaveIP = s.ip;
//       s.motorType = motor;
//       s.motorHP = hp;
//       Serial.println("Found slave IP: " + slaveIP);
//       break;
//     }
//   }
  
//   if (slaveIP.length() == 0) {
//     Serial.println("ERROR: Slave not found or offline");
//     server.send(404, "text/plain", "Slave offline or not found");
//     return;
//   }
  
//   HTTPClient http;
//   String url = "http://" + slaveIP + "/setmotor?motor=" + encodeURIComponent(motor) + "&hp=" + hp;
//   // Serial.println("Sending to: " + url);
  
//   http.begin(url);
//   http.setTimeout(5000);
  
//   // Serial.println("Waiting for response...");
//   int code = http.GET();
//   // Serial.println("HTTP Code: " + String(code));
  
//   String response = "";
//   if (code > 0) {
//     response = http.getString();
//     // Serial.println("Response: " + response);
//   } else {
//     // Serial.println("HTTP Error: " + http.errorToString(code));
//     return;
//   }
  
//   http.end();
  
//   if (code == 200) {
//     server.send(200, "text/plain", "response");
//   } else {
//     server.send(500, "text/plain", "Failed: HTTP " + String(code) + " - " + http.errorToString(code));
//   }
// }


// // Helper function to URL encode
// String encodeURIComponent(String str) {
//   String encoded = "";
//   char c;
//   for (int i = 0; i < str.length(); i++) {
//     c = str.charAt(i);
//     if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
//       encoded += c;
//     } else if (c == ' ') {
//       encoded += "%20";
//     } else {
//       char buf[4];
//       sprintf(buf, "%%%02X", c);
//       encoded += buf;
//     }
//   }
//   return encoded;
// }

// // ---------- Handle Read Motor Params from Slave ----------
// void handleReadMotorParams() {
//   if (!server.hasArg("id")) {
//     server.send(400, "application/json", "{\"error\":\"Missing id\"}");
//     return;
//   }
  
//   String sid = server.arg("id");
  
//   String slaveIP = "";
//   SlaveData* slaveData = nullptr;
  
//   for (auto &s : slaves) {
//     if (s.id == sid && s.ip.length() > 0) {
//       slaveIP = s.ip;
//       slaveData = &s;
//       break;
//     }
//   }
  
//   if (slaveIP.length() == 0) {
//     server.send(404, "application/json", "{\"error\":\"Slave offline\"}");
//     return;
//   }
  
//   HTTPClient http;
//   String url = "http://" + slaveIP + "/getparams";
//   // Serial.println("Reading motor params from: " + url);
//   http.begin(url);
//   // http.setTimeout(3000);
//   http.setTimeout(3000);
//   int code = http.GET();
//   String response = http.getString();
//   http.end();
  
//   // Serial.println("Response code: " + String(code));
//   // Serial.println("Response body: " + response);
  
//   if (code == 200 && slaveData) {
//     // Parse and store the parameters
//     StaticJsonDocument<1024> doc;
//     DeserializationError err = deserializeJson(doc, response);
    
//     if (!err && doc.containsKey("success") && doc["success"]) {
//       slaveData->freqMax = doc["freqMax"] | 0;
//       slaveData->controlType = doc["controlType"] | 0;
//       slaveData->ratedVoltage = doc["ratedVoltage"] | 0;
//       slaveData->paramsValid = true;
      

//     } else {
//       // Serial.println("✗ Failed to parse JSON or success=false");
//       return;
//     }
    
//     server.send(200, "application/json", response);
//   } else {
//     // Serial.println("✗ HTTP request failed");
//     server.send(500, "application/json", "{\"error\":\"Failed to read\"}");
//   }
// }


// // ---------- Send Command to Slave ----------
// void handleCommand(const String &cmd) {
//   if (!server.hasArg("id")) {
//     server.send(400, "text/plain", "Missing ID");
//     return;
//   }
//   String sid = server.arg("id");

//   for (auto &s : slaves) {
//     if (s.id == sid && s.ip.length() > 0) {
//       HTTPClient http;
//       String url = "http://" + s.ip + "/" + cmd;
//       http.begin(url);
//       int code = http.GET();
//       http.end();
//       server.send(200, "text/plain", "OK");
//       return;
//     }
//   }
//   server.send(404, "text/plain", "Not found");
// }

// // void handleTrigger() { handleCommand("trigger"); }
// void handleStart()   { handleCommand("start"); }
// void handleStop()    { handleCommand("stop"); }

// void handleReset() {
//   if (!server.hasArg("id")) {
//     server.send(400, "text/plain", "Missing id");
//     return;
//   }

//   String sid = server.arg("id");

//   // Find slave and reset runtime
//   bool found = false;
//   for (auto &s : slaves) {
//     if (s.id == sid) {
//       // Reset runtime counters
//       s.totalRunTime = 0;
//       s.runStartTime = 0;
//       s.wasRunning = false;
//       // Serial.println("✓ Runtime reset to 00:00 for slave " + sid);
//       found = true;
//       break;
//     }
//   }

//   if (found) {
//     server.send(200, "text/plain", "Runtime reset");
//   } else {
//     // Serial.println("✗ Slave not found");
//     server.send(404, "text/plain", "Slave not found");
//   }
  
// }

// // :root{
// //   --panel-bg:#7fa9b8; --display-bg:#000080; --led-color:#ffff00; --led-glow:#ff4400;
// //   --label-bg:rgba(255,255,255,0.85); --label-text:#000080; --card-bg:#a8c5d1;
// //   --border-metal:#2c3e50; --fault-color:#ff0000
// // }

// String buildIndexPage() {
//   String html = "<!doctype html><html><head><meta charset='utf-8'><title>ESP32 Master</title>";
//   html += R"rawliteral(
// <style>
// @import url('https://fonts.googleapis.com/css2?family=Rajdhani:wght@500;700&display=swap');

// :root{
//   --border-metal:#2c3e50; --fault-color:#ff0000
// }

// body{font-family:'Segoe UI',Arial,sans-serif;background:linear-gradient(135deg,#051f3b 0%,#7fa9b8 100%);margin:0;padding:20px;display:flex;flex-direction:column;align-items:center;min-height:100vh}
// .panel{width:95%;max-width:1400px}
// h1{text-align:center;color:#1a3a4a;text-shadow:2px 2px 4px rgba(255, 255, 255, 0.2);font-size:28px;margin-bottom:12px}

// /* Collapsible toolbars */
// .toolbar-wrap{
//   width:100%; box-sizing:border-box; margin:8px 0 12px 0;
//   border:3px solid #06c; border-radius:12px; overflow:hidden;
//   background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);
//   box-shadow:0 6px 22px rgba(0,102,204,0.18)
// }
// .toolbar-head{ display:flex; align-items:center; justify-content:space-between; padding:8px 12px; background:#e9f2ff; border-bottom:1px solid #cfe3ff }
// .toolbar-toggle{
//   background:#06c; color:#fff; border:none; border-radius:6px;
//   font-size:12px; font-weight:800; cursor:pointer; padding:6px 10px
// }
// .toolbar-body{ padding:12px 14px }
// .toolbar-body.hidden{ display:none }

// /* Toolbar content elements */
// .toolbar-row{display:flex;gap:10px;flex-wrap:wrap;align-items:flex-end}
// .tfield{display:flex;flex-direction:column;gap:4px}
// .tlabel{font-size:13px;font-weight:900;color:#495057;text-transform:uppercase;letter-spacing: 0.06em;}
// .tselect,.tinput{padding:6px 8px;border:2px solid #ced4da;border-radius:6px;font-size:13px;min-width:100px}
// .tgenerated{
//   background:#e9ecef; font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif;font-size:26px;font-weight:900;color:#06c;
//   letter-spacing:2px;text-align:center;border:2px solid #ced4da;border-radius:8px;padding:8px 10px;min-width:260px
// }
// .tbtn{padding: 8px 12px;border:none;border-radius:8px;font-size:12px;font-weight:900;color:#fff;cursor:pointer;letter-spacing: 0.04em}
// .tbtn-assign{background:#28a745}
// .tbtn-motor{background:#ff8c00}

// /* Local sheet buttons styling */
// .tbtn[onclick*="appendToLocalSheet"] { background: #28a745 !important; }
// .tbtn[onclick*="downloadCurrentLog"] { background: #17a2b8 !important; }
// .tbtn[onclick*="clearLog"] { background: #6c757d !important; font-size: 11px; }

// /* Grid and Cards */
// .grid{display:block;padding:8px 10px}
// .slave-card{
//   position:relative;width:100%;margin:14px 0;border:2px solid var(--border-metal);border-radius:8px;
//   background:linear-gradient(180deg, rgba(168,197,209,0.55) 0%, rgba(168,197,209,0.35) 100%);
//   padding:18px 18px 18px 82px; box-sizing:border-box;
//   box-shadow: inset 0 1px 0 rgba(255,255,255,0.35), 0 2px 8px rgba(0,0,0,0.08)
// }
// .slave-card::before{
//   content: attr(data-slave-id); position:absolute; left:18px; top:14px;
//   width:36px;height:20px;border:2px solid var(--border-metal);border-radius:4px;
//   display:flex;align-items:center;justify-content:center;font-weight:700;font-size:11px;color:#1a3a4a;background:#fff
// }

// /* When excluded, show wrong mark instead of ID */
// .slave-card.excluded::before {
//   content: "✖";          /* or "X" or "❌" */
//   background: #ffdddd;
//   color: #a22;
// }
// .row-inner{border:2px solid var(--border-metal); border-radius:10px;background:#eaf3ff; padding:10px 12px;box-shadow: inset 0 1px 0 rgba(255,255,255,0.6)}

// /* Single-line metrics */
// .meter-strip{
//   background:linear-gradient(180deg,#000080 0%, #001b8a 100%);
//   border:2px solid var(--border-metal); border-radius:10px;
//   padding:6px 8px; display:flex; align-items:center; gap:8px; flex-wrap:nowrap; justify-content:space-between;
//   box-shadow: inset 0 0 12px rgba(0,0,0,0.45); margin-bottom:10px
// }
// .meter-pill{
//   background:linear-gradient(180deg,#0013c0 0%, #00108f 100%);
//   border:2px solid var(--border-metal); border-radius:8px;
//   padding:6px 8px; flex: 1 1 0; min-width: 0; max-width: 20%; color:#fff;
//   display:flex; flex-direction:column; align-items:center; box-shadow: inset 0 0 10px rgba(0,0,0,0.35)
// }
// .pill-title{ font-size:10px; font-weight:900; text-transform:uppercase; letter-spacing:0.5px }
// .pill-row{ display:flex; gap:4px; align-items:baseline; margin-top:1px }
// .pill-val{
//   font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif; font-size:26px; font-weight:700; color:var(--led-color); letter-spacing: 0.04em; line-height: 1;
//   text-shadow:none, 0 0 1px #fff3
// }
// .pill-unit{ font-size:16px; font-weight:900; opacity:0.9 }

// /* Info + buttons */
// .row-info{ display:grid; grid-template-columns:1.2fr 1fr; gap:14px; align-items:start }
// .info-grid{ display:grid; grid-template-columns:1fr 1fr; gap:8px }

// /* Compact inline meta row */
// .info-inline{
//   background:rgba(255,255,255,0.6);
//   border:1px solid #b8c6d0;
//   border-radius:6px;
//   padding:6px 8px;
//   display:flex;
//   align-items:center;
//   gap:10px;
//   font-size:12px;
//   font-weight:700;
//   color:#1a3a4a;
// }
// .info-inline .meta{ display:flex; align-items:baseline; gap:6px; white-space:nowrap }
// .info-inline .sep{ opacity:0.6 }

// /* Micro buttons */
// .micro-buttons{ display:flex; gap:8px; flex-wrap:wrap; justify-content:flex-end }
// .micro{
//   padding:6px 10px; font-size:11px; font-weight:900; border-radius:6px; border:2px solid var(--border-metal);
//   color:#fff; cursor:pointer; box-shadow: inset 0 1px 0 rgba(255,255,255,0.25), 0 2px 6px rgba(0,0,0,0.15)
// }
// .micro-start{ background:#28a745 } .micro-stop{ background:#ff8c00 } .micro-reset{ background:#06c } .micro-settings{ background:#6c757d }
// .micro:hover{ transform:translateY(-1px) } .micro:active{ transform:translateY(1px) }

// /* Overlays, toasts, state */
// .fault-overlay,.stop-overlay{
//   position:absolute; z-index:110; left:0; right:0; top:0; bottom:0; border-radius:10px;   padding:12px; border-radius:10px;
//   display:none;
//   overflow:auto;           /* scroll if content is taller than card */
// }
// .fault-overlay{ background:linear-gradient(135deg,#ff5555 0%,#ff0000 100%); border:3px solid #8b0000; display:none; overflow:auto; box-shadow:0 8px 25px rgba(255,0,0,0.6) }
// .fault-overlay.show{display:flex;flex-direction:column;align-items:center;justify-content:center}
// .fault-header{text-align:center;margin-bottom:10px} .fault-icon{font-size:40px;margin-bottom:8px}
// .fault-title{font-size:18px;font-weight:bold;color:#fff;text-transform:uppercase;text-shadow:2px 2px 4px rgba(0,0,0,0.3)}
// .fault-details{background:rgba(255,255,255,0.95);border-radius:8px;padding:12px;margin:10px 0;width:100%;max-width:520px}
// .fault-info{display:flex;justify-content:space-between;margin:8px 0;font-size:14px}
// .fault-label{font-weight:bold;color:#333} .fault-value{color:#f00;font-weight:900;font-size:16px}
// .fault-ack-btn{width:100%;max-width:520px;padding:10px;background:#fff;color:#f00;border:3px solid #f00;border-radius:8px;font-weight:bold;font-size:14px;cursor:pointer;margin-top:10px;text-transform:uppercase}

// .stop-overlay{ background:rgba(0,0,0,0.55); backdrop-filter:blur(2px); border:2px solid #ff8c00; display:none; align-items:center; justify-content:center }
// .stop-overlay.show{ display:flex }
// .stop-overlay-content{
//   background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%); border:4px solid #ff8c00; border-radius:12px;
//   padding:14px; width:100%; max-width:520px; box-shadow:0 10px 40px rgba(255,140,0,0.35)
// }
// .stop-overlay-title{ text-align:center; font-size:18px; font-weight:900; color:#ff8c00; margin-bottom:8px; text-transform:uppercase }
// .stop-overlay-message{ text-align:center; font-size:13px; color:#333; margin-bottom:12px }
// .stop-overlay-buttons{ display:flex; flex-direction:column; gap:8px }
// .stop-overlay-btn{ width:100%; padding:10px; border:none; border-radius:8px; font-size:13px; font-weight:bold; cursor:pointer; text-transform:uppercase }
// .stop-overlay-btn-sheet{ background:#28a745; color:#fff } .stop-overlay-btn-stop{ background:#ff8c00; color:#fff } .stop-overlay-btn-cancel{ background:#6c757d; color:#fff }

// .inline-toast{
//   position:absolute; z-index:120; left:90px; right:26px; top:8px;
//   padding:8px 10px; border-radius:8px; display:none; text-align:center;
//   border:2px solid transparent; font-weight:700; font-size:12px
// }
// .toast-info{background:#d1ecf1;color:#0c5460;border-color:#bee5eb}
// .toast-ok{background:#d4edda;color:#155724;border-color:#c3e6cb}
// .toast-warn{background:#fff3cd;color:#856404;border-color:#ffeeba}
// .toast-error{background:#f8d7da;color:#721c24;border-color:#f5c6cb}

// .slave-card.online{ border-color:#ffcc00 } .slave-card.running{ border-color:#0c4 } .slave-card.offline{ border-color:#c44 }
// .offline-msg{ text-align:center; font-weight:bold; color:#900; font-size:16px; padding:12px; background:rgba(255,200,200,0.5); border-radius:8px }

// /* Settings modal (unchanged structure) */
// .settings-modal{display:none;position:fixed;z-index:2000;left:0;top:0;width:100%;height:100%;background:rgba(0,0,0,0.7);animation:fadeIn 0.3s;overflow-y:auto}
// .settings-modal.show{display:flex;align-items:center;justify-content:center}
// @keyframes fadeIn{from{opacity:0}to{opacity:1}}
// .settings-content{background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);border:4px solid #06c;border-radius:15px;padding:30px;max-width:600px;width:90%;max-height:90vh;overflow-y:auto;box-shadow:0 10px 50px rgba(0,102,204,0.5)}
// .settings-header{text-align:center;margin-bottom:20px}
// .settings-title{font-size:28px;font-weight:900;color:#06c;margin:6px 0;text-transform:uppercase}
// .settings-subtitle{font-size:18px;font-weight:700;color:#333;margin-bottom:6px}
// .form-group{margin-bottom:20px}
// .form-row{display:flex;gap:15px;margin-bottom:20px}
// .form-group-half{flex:1}
// .form-input,.form-select{width:100%;padding:10px;border:2px solid #ccc;border-radius:6px;font-size:14px;box-sizing:border-box}
// .serial-builder{background:#f8f9fa;border:2px solid #dee2e6;border-radius:8px;padding:15px;margin:10px 0}
// .serial-row{display:flex;gap:10px;margin-bottom:10px}
// .serial-field{flex:1;display:flex;flex-direction:column}
// .serial-sublabel{font-size:11px;font-weight:bold;color:#495057;margin-bottom:4px;text-transform:uppercase}
// .form-select-sm,.form-input-sm{width:100%;padding:6px;border:1px solid #ced4da;border-radius:4px;font-size:13px}
// .save-serial-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
// .send-motor-btn{width:100%;padding:12px;background:#ff8c00;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;margin:20px 0}
// .retrieve-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
// .params-display-box{display:flex;align-items:center;justify-content:space-between;background:linear-gradient(135deg,#f8f9fa 0%, #e9ecef 100%);border:2px solid #06c;border-radius:10px;padding:15px 20px;margin:15px 0;box-shadow:0 4px 12px rgba(0, 102, 204, 0.15)}
// .param-item{display:flex;align-items:baseline;gap:6px;flex:1;justify-content:center}
// .param-label{font-size:12px;font-weight:bold;color:#495057;text-transform:uppercase}
// .param-value{font-family:'Orbitron', monospace;font-size:22px;font-weight:900;color:#06c;min-width:50px;text-align:center}
// .param-unit{font-size:14px;font-weight:bold;color:#6c757d}
// .param-separator{font-size:24px;color:#dee2e6;font-weight:300;padding:0 10px}
// .settings-buttons{display:flex;gap:10px;margin-top:10px}
// .settings-btn{flex:1;padding:12px;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;background:#6c757d;color:#fff}


// /* Base transition for smooth color changes */
// .tbtn, .micro, .stop-overlay-btn, .save-serial-btn, .send-motor-btn, .retrieve-btn{
//   transition: background-color 160ms ease, transform 80ms ease, box-shadow 160ms ease;
// }

// /* Hover and active (press) feedback */
// .tbtn:hover, .micro:hover, .stop-overlay-btn:hover, .save-serial-btn:hover, .send-motor-btn:hover, .retrieve-btn:hover{
//   filter: brightness(1.25);
//   box-shadow: 0 2px 8px rgba(0,0,0,0.18);
// }
// .tbtn:active, .micro:active, .stop-overlay-btn:active, .save-serial-btn:active, .send-motor-btn:active, .retrieve-btn:active{
//   transform: translateY(1px);
//   filter: brightness(0.95);
// }

// /* Disabled state clarity */
// .tbtn:disabled, .micro:disabled, .stop-overlay-btn:disabled, .save-serial-btn:disabled, .send-motor-btn:disabled, .retrieve-btn:disabled{
//   opacity: 0.55;
//   cursor: not-allowed;
//   box-shadow: none;
// }

// // .transformer-serial-bar {
// //   margin-top: 4px;
// // }

// // .transformer-serial {
// //   width: 170px;
// //   font-size: 13px;
// //   padding: 6px 10px;
// //   border-radius: 999px;
// //   border: 2px solid rgba(255,255,255,0.9);
// //   background: rgba(255,255,255,0.15);
// //   color: #013a63;
// //   outline: none;
// //   box-shadow: 0 2px 4px rgba(0,0,0,0.25);
// //   transition: border-color 120ms ease, box-shadow 120ms ease, background 120ms ease;
// // }

// .transformer-serial::placeholder {
//   color: rgba(1,42,74,0.65);
//   font-style: italic;
// }

// .transformer-serial:focus {
//   border-color: #06c;
//   background: rgba(255,255,255,0.9);
//   box-shadow: 0 0 0 2px rgba(0,102,204,0.25);
// }


// /* One-second flash utility colors */
// .btn-flash-ok{ background-color:#28a745 !important; }   /* green flash */ 
// .btn-flash-warn{ background-color:#ff8c00 !important; } /* orange flash */
// .btn-flash-err{ background-color:#dc3545 !important; }  /* red flash */


// /* Responsive */
// @media (max-width:1100px){ .pill-val{ font-size:15px } }
// @media (max-width:980px){
//   .meter-strip{ gap:6px; padding:6px }
//   .pill-title{ font-size:9px }
//   .pill-val{ font-size:14px }
//   .pill-unit{ font-size:14px }
//   .row-info{ grid-template-columns:1fr; gap:10px }
//   .micro-buttons{ justify-content:flex-start }
// }
// /* Optional compact view */
// .compact .toolbar-wrap{ display:none }
// .compact .info-inline{ display:none }
// </style>
// </head><body>
// <div class='panel'>
//   <div class="viewbar">
//     <label><input type="checkbox" id="compactToggle" onchange="document.body.classList.toggle('compact', this.checked)"> Compact view</label>
//   </div>

//   <!-- Collapsible Serial Number Builder -->
//   <div class="toolbar-wrap" id="tb-serial">
//     <div class="toolbar-head">
//       <button class="toolbar-toggle" onclick="toggleToolbar('tb-serial')">Hide/Show</button>
//     </div>
//     <div class="toolbar-body" id="tb-serial-body">
//       <div class="toolbar-row">
//         <div class="tfield"><label class="tlabel">Customer</label>
//           <select id="g_serialCustomer" class="tselect" onchange="updateGlobalSerialField()">
//             <option value="B">Regular (B)</option>
//             <option value="P">Elcozen (P)</option>
//           </select>
//         </div>
//         <div class="tfield"><label class="tlabel">Voltage</label>
//           <select id="g_serialVoltage" class="tselect" onchange="updateGlobalSerialField()">
//             <option value="20">20V</option><option value="45">45V</option><option value="46">46V</option>
//             <option value="50">50V</option><option value="80">80V</option><option value="90">90V</option>
//           </select>
//         </div>
//         <div class="tfield"><label class="tlabel">Current</label>
//           <select id="g_serialCurrent" class="tselect" onchange="updateGlobalSerialField()">
//             <option value="08">8A</option><option value="10">10A</option><option value="12">12A</option>
//             <option value="15">15A</option><option value="20">20A</option>
//           </select>
//         </div>
//         <div class="tfield"><label class="tlabel">User Serial (5 digits)</label>
//           <input id="g_serialUserInput" class="tinput" maxlength="5" placeholder="00001" oninput="updateGlobalSerialField()">
//         </div>
//         <div class="tfield" style="flex:1;min-width:260px">
//           <label class="tlabel">Generated Serial</label>
//           <input id="g_serialNumber" class="tgenerated" readonly>
//         </div>
//         <button class="tbtn tbtn-assign" onclick="assignSerialsToOnline()">Assign to all online</button>
//         <button class="tbtn tbtn-assign" onclick="appendToLocalSheet()">Append to Local Sheet</button>
//         <button class="tbtn" onclick="downloadCurrentLog()" style="background:#17a2b8">Download Log</button>
//         <button class="tbtn" onclick="clearLog()">✖ Clear Local Log</button>
//       </div>
//     </div>
//   </div>

//   <!-- Collapsible Presets and Global Actions -->
//   <div class="toolbar-wrap" id="tb-pmsm">
//     <div class="toolbar-head">
//       <button class="toolbar-toggle" onclick="toggleToolbar('tb-pmsm')">Hide/Show</button>
//     </div>
//     <div class="toolbar-body" id="tb-pmsm-body">
//       <div class="toolbar-row" style="gap:8px">
//         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('1', event)"> 1HP</button>
//         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('3', event)"> 3HP</button>
//         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('5', event)"> 5HP</button>
//         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('7.5', event)"> 7.5HP</button>
//         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('10', event)"> 10HP</button>

//         <button class="tbtn tbtn-assign" onclick="startAllOnline()">Start all online</button>
//         <button class="tbtn tbtn-assign" onclick="stopAllOnline()">Stop all online</button>
//         <!-- <button class="tbtn tbtn-assign" onclick="sendSheetThenStopAll()">Send to sheet + Stop all</button> -->
//         <button class="tbtn tbtn-assign" onclick="retrieveAllParamsMain()">Retrieve all</button>
//       </div>
//     </div>
//   </div>

//   <div class='grid' id='slaveGrid'>
// )rawliteral";

//   // Build device cards
//   for (auto &s : slaves) {
//     StaticJsonDocument<2048> doc;
//     DeserializationError err = deserializeJson(doc, s.rawJson);
//     bool online = (!err && s.rawJson.length() > 0);

//     int faultState = 0;
//     bool isRunning = false;
//     if (online) {
//       JsonObject d = doc["drive_data"];
//       faultState = (int)d["fault_state"];
//       isRunning = ((int)d["Motor_Run_Freq"] > 0);
//     }

//     unsigned long currentRunTime = s.totalRunTime;
//     if (s.wasRunning && s.runStartTime > 0) {
//       currentRunTime += ((millis() / 1000) - s.runStartTime);
//     }
//     String runtimeStr = formatRunTime(currentRunTime);

//     String cardClass = "slave-card";
//     if (online) {
//       cardClass += " online";
//       if (faultState > 0) cardClass += " fault";
//       else if (isRunning) cardClass += " running";
//     } else {
//       cardClass += " offline";
//     }

//     html += "<div class='" + cardClass + "' id='slave-" + s.id + "' data-fault-code='" + String(faultState) + "' data-slave-id='" + s.id + "'>";

//     // Fault overlay
//     String faultClass = "fault-overlay";
//     if (faultState > 0) faultClass += " show";
//     html += "<div class='" + faultClass + "' id='faultAlert-" + s.id + "'>";
//     html += "  <div class='fault-details'>";
//     html += "    <div class='fault-info'><span class='fault-label'>Name:</span><span class='fault-value' id='faultName-" + s.id + "'>" + getFaultName(faultState) + "</span></div>";
//     html += "  </div>";
//     html += "  <button class='fault-ack-btn' onclick=\"acknowledgeFault('" + s.id + "')\">ACKNOWLEDGE</button>";
//     html += "</div>";

//     // // Stop overlay
//     // html += "<div class='stop-overlay' id='stopOverlay-" + s.id + "'>";
//     // html += "  <div class='stop-overlay-content'>";
//     // html += "    <div class='stop-overlay-buttons'>";
//     // // html += "      <button class='stop-overlay-btn stop-overlay-btn-sheet' onclick=\"sendToSheetAndStop('" + s.id + "')\">SEND TO SHEET & STOP</button>";
//     // html += "      <button class='stop-overlay-btn stop-overlay-btn-stop' onclick=\"instantStop('" + s.id + "')\">STOP IMMEDIATELY</button>";
//     // html += "      <button class='stop-overlay-btn stop-overlay-btn-cancel' onclick=\"closeStopOverlay('" + s.id + "')\">CANCEL</button>";
//     // html += "    </div>";
//     // html += "  </div>";
//     // html += "</div>";

//     html += "<div class='inline-toast' id='toast-" + s.id + "'></div>";

//     // Inner panel
//     html += "<div class='row-inner'>";
//     html += "<div class='meter-strip'>";

//     if (online) {
//       JsonObject d = doc["drive_data"];
//       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='volt-" + s.id + "'>" + String((float)d["DC_volts"] / 10.0, 1) + "</div><div class='pill-unit'>V</div></div></div>";
//       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='freq-" + s.id + "'>" + String((int)d["Motor_Run_Freq"]) + "</div><div class='pill-unit'>Hz</div></div></div>";
//       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='curr-" + s.id + "'>" + String((float)d["motor_current"] / 100.0, 2) + "</div><div class='pill-unit'>A</div></div></div>";
//       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='temp-" + s.id + "'>" + String((float)d["device_temperature"] / 10.0, 1) + "</div><div class='pill-unit'>°C</div></div></div>";
//       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val runtime-digits' id='runtime-" + s.id + "'>" + runtimeStr + "</div><div class='pill-unit'></div></div></div>";
//     } else {
//       html += "  <div class='meter-pill'><div class='pill-title'>OFFLINE</div><div class='pill-row'><div class='pill-val'>--</div></div></div>";
//     }

//     html += "</div>"; // meter-strip

//     html += "  <div class='row-info'>";
//     html += "    <div class='info-grid'>";

//     // Motor type and HP remain in grid for visibility
//     html += "      <div class='info-inline'>";
//     // html += "        <span id='freqmax-" + s.id + "'>--</span></span>";
//     // html += "        <span class='sep'>|</span>";
//     // html += "        <span id='ratedvolt-" + s.id + "'>--</span></span>";
//     // html += "        <span class='sep'>|</span>";
//     html += "        <span id='serial-" + s.id + "'>" + (s.DriveSerialNumber.length() ? s.DriveSerialNumber : "--") + "</span></span>";
//     html += "      </div>";
//     html += "<div class='transformer-serial-bar'>";
//     html += "  <input type='text' class='transformer-serial'  placeholder='Transformer Serial'  data-id='" + s.id + "'>";
//     html += "</div>";

//     html += "    </div>";
//     html += "    <div class='micro-buttons'>";
//     html += "      <button class='micro micro-start' onclick=\"fetch('/start?id=" + s.id + "')\">START</button>";
//     // html += "      <button class='micro micro-stop' onclick=\"openStopOverlay('" + s.id + "')\">STOP</button>";
//     html += "      <button class='micro micro-stop' onclick=\"fetch('/stop?id=" + s.id + "')\">STOP</button>";
//     html += "      <button class='micro micro-reset' onclick=\"fetch('/reset?id=" + s.id + "')\">RESET</button>";
//     html += "      <button class='micro micro-settings' onclick=\"openSettings('" + s.id + "','" + s.DriveSerialNumber + "','" + s.motorType + "','" + s.motorHP + "')\">SETTINGS</button>";
//     html += "    </div>";
//     html += "  </div>"; // row-info

//     html += "</div>"; // row-inner
//     html += "</div>"; // slave-card
//   }

//   html += "</div></div>";
//   html += R"rawliteral(
// <!-- Settings modal (single-device config preserved) -->
// <div id="settingsModal" class="settings-modal">
//   <div class="settings-content">
//     <div class="settings-header">
//       <div class="settings-title" id="settingsTitle">⚙ SETTINGS</div>
//       <div class="settings-subtitle" id="settingsSubtitle"></div>
//     </div>
//     <form id="settingsForm">
//       <input type="hidden" id="settingsSlaveId">

//       <!-- Serial Builder (unchanged) -->
//       <div class="form-group">
//         <div class="serial-builder">
//           <div class="serial-row">
//             <div class="serial-field">
//               <label class="serial-sublabel">Customer:</label>
//               <select id="serialCustomer" class="form-select-sm" onchange="updateSerialField()">
//                 <option value="B">Regular (B)</option>
//                 <option value="P">Elcozen (P)</option>
//               </select>
//             </div>
//             <div class="serial-field">
//               <label class="serial-sublabel">Voltage:</label>
//               <select id="serialVoltage" class="form-select-sm" onchange="updateSerialField()">
//                 <option value="20">20V</option>
//                 <option value="45">45V</option>
//                 <option value="46">46V</option>
//                 <option value="50">50V</option>
//                 <option value="80">80V</option>
//                 <option value="90">90V</option>
//               </select>
//             </div>
//             <div class="serial-field">
//               <label class="serial-sublabel">Current:</label>
//               <select id="serialCurrent" class="form-select-sm" onchange="updateSerialField()">
//                 <option value="08">8A</option>
//                 <option value="10">10A</option>
//                 <option value="12">12A</option>
//                 <option value="15">15A</option>
//                 <option value="20">20A</option>
//               </select>
//             </div>
//             <div class="serial-field">
//               <label class="serial-sublabel">User Serial (5 digits):</label>
//               <input type="text" id="serialUserInput" class="form-input-sm" placeholder="00001" maxlength="5" oninput="updateSerialField()">
//             </div>
//           </div>
//         </div>
//         <input type="text" id="serialNumber" class="form-input" readonly style="background:#e9ecef;font-family:'Orbitron',monospace;font-size:18px;font-weight:900;color:#06c;letter-spacing:2px;text-align:center">
//         <button type="button" class="save-serial-btn" onclick="saveSerial()">SAVE SERIAL NUMBER</button>
//       </div>

//       <!-- presets for single device -->
//       <div class="form-group">
//         <div class="toolbar-row" style="gap:8px">
//           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('1', event)">1HP</button>
//           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('3', event)">3HP</button>
//           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('5', event)">5HP</button>
//           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('7.5', event)">7.5HP</button>
//           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('10', event)">10HP</button>
//         </div>
//       </div>

//     <hr style="margin:20px 0;border:1px solid #ccc">
//     <h4 style="text-align:center;color:#06c;margin-bottom:15px">READ DRIVE</h4>
//     <div class="params-display-box">
//       <div class="param-item">
//         <span class="param-value" id="motorHpRead">--</span>
//         <span class="param-unit">HP</span>
//       </div>
//       <div class="param-separator">|</div>
//       <div class="param-item">
//         <span class="param-value" id="freqMaxRead">--</span>
//         <span class="param-unit">Hz</span>
//       </div>
//       <div class="param-separator">|</div>
//       <div class="param-item">
//         <span class="param-value" id="controlTypeRead">--</span>
//       </div>
//       <div class="param-separator">|</div>
//       <div class="param-item">
//         <span class="param-value" id="ratedVoltageRead">--</span>
//         <span class="param-unit">V</span>
//       </div>
//     </div>
//     <button type="button" class="retrieve-btn" onclick="retrieveParams()">RETRIEVE FROM DRIVE</button>
//     <div class="settings-buttons"><button type="button" class="settings-btn settings-btn-close" onclick="closeSettings()">CLOSE</button></div>
//     </form></div></div>

// <script>
// // Fault names
// const faultNames={0:"NO Fault",1:"DC UV Fault",2:"DC OV Fault",3:"OC in Run",4:"Inverse OL",5:"Over Temp",6:"Output SC",7:"Earth Fault",8:"Unbalance",9:"EXT 1 FLT",10:"Phase Fail",11:"COMM Fail",12:"SURGE PV",13:"Drive OFF",14:"Motor Stall",15:"Over Speed",16:"EXT 2 FLT",17:"Load DisCntd",18:"DRY RUN!",19:"WATER Level",20:"CONTROL Err",21:"DC LOW",22:"DC HIGH"};
// let prevFaults={}; let acknowledgedFaults={};

// // Collapsible toolbar logic
// function toggleToolbar(id){
//   const body=document.getElementById(id+'-body'); if(!body) return;
//   const key='toolbar.'+id;
//   const collapsed=body.classList.toggle('hidden');
//   try{ localStorage.setItem(key,collapsed?'collapsed':'expanded'); }catch(e){}
// }
// function restoreToolbar(id){
//   const body=document.getElementById(id+'-body'); if(!body) return;
//   const key='toolbar.'+id;
//   let state=null; try{ state=localStorage.getItem(key);}catch(e){}
//   if(state==='collapsed'){ body.classList.add('hidden'); }
// }

// function flashButton(el, cls='btn-flash-ok', ms=1000){
//   if(!el) return;
//   el.classList.add(cls);
//   clearTimeout(el._flashTimer);
//   el._flashTimer = setTimeout(()=> el.classList.remove(cls), ms);
// }

// function sendPMSMPresetSingle(hp, ev){
//   const id=document.getElementById('settingsSlaveId')?.value;
//   const btn = ev?.currentTarget || document.querySelector('.send-motor-btn');
//   // Just set the motor HP value without sending config
//   fetch('/settings?id='+id+'&serial=&motor=MOTOR+1&hp='+encodeURIComponent(hp))
//     .then(r=>{
//       if(r.ok){
//         flashButton(btn,'btn-flash-ok');
//         document.getElementById('motorHpRead').textContent=hp;
//         alert('✓ Motor HP set to '+hp+' HP');
//       }else{
//         flashButton(btn,'btn-flash-err');
//         alert('✗ Failed to set motor HP');
//       }
//     })
//     .catch(e=>{ flashButton(btn,'btn-flash-err'); alert('Network Error: '+e); });
// }

// // Client-side helper: map motor type code to display name
// function getMotorTypeName(motorType) {
//   if (!motorType) return 'PMSM';
//   if (motorType === 'MOTOR 1') return 'PMSM';
//   if (motorType === 'MOTOR 2') return 'ACIM';
//   if (motorType === 'MOTOR 3') return 'CHOKE';
//   return motorType;
// }

// function getTransformerSerials() {
//   // Returns an object: { '01': 'TX123', '02': 'TX456', ... }
//   const out = {};
//   document.querySelectorAll('.transformer-serial').forEach(input => {
//     out[input.getAttribute('data-id')] = input.value.trim();
//   });
//   return out;
// }

// // Local sheet storage (client-side in browser)
// let localSheetData = [];
// let logSessionId = Date.now();

// // Clear log (reset for new session)
// function clearLog() {
//   if (confirm('Clear local sheet data? This cannot be undone.')) {
//     localSheetData = [];
//     logSessionId = Date.now();
//     alert('Local sheet cleared');
//   }
// }

// async function appendToLocalSheet() {
//   try {
//     const dataResp = await fetch('/data');
//     const data = await dataResp.json();
//     // const now = new Date().toISOString();
//     const istTime = new Date().toLocaleString("en-IN", {
//       timeZone: "Asia/Kolkata",
//       hour12: true
//     });
//     // Get ONLY currently online slaves (like your sheet logic)
//     const onlineSlaves = (data || []).filter(function(s){ return s.online && s.fault === 0; }).map(function(s){
//       return {
//         Timestamp: istTime,
//         "Slave ID": s.id,
//         "Serial Number": s.DriveSerialNumber || '--',
//         "Motor Type": s.motorType ? getMotorTypeName(s.motorType) : 'PMSM',
//         "Motor HP": s.motorHP || 'Not Set',
//         "Freq Max": s.freqMax || '--',
//         "Rated Voltage": (s.voltage ? (s.voltage / 1.41).toFixed(1) : '--'),
//         Freq: s.frequency || 0,
//         Current: s.current || 0,
//         Voltage: s.voltage || 0,
//         Temperature: s.temperature || 0,
//         "Run Time": s.runtime || '--',
//         "Actual Head": s.actualHead || 0,
//         "Actual Flow": s.actualFlow || 0,
//         "Total Run Hours": s.totalRunHours || 0,
//         KWH: s.kwh || 0,
//         "Total Flow": s.totalFlow || 0,
//         "PV Current": s.pvCurrent || 0,
//         "Software Version": s.softwareVersion || '--',
//         "Motor RPM": s.motorRPM || 0,
//         "Motor VLL": s.motorVLL || '--',
//         "Current W Phase": s.currentWPhase || 0,
//         "Current V Phase": s.currentVPhase || 0,
//         "Current U Phase": s.currentUPhase || 0,
//         "Drive Mode": s.driveMode || 0,
//         "Additional Status": s.additionalStatus || 0,
//         "Transformer Serial Number": (getTransformerSerials()[s.id] || '--')
//       };
//     });
    

//     if (onlineSlaves.length === 0) {
//       alert('No healthy online slaves to log');
//       return;
//     }
    
//     // Append to existing log
//     localSheetData.push(...onlineSlaves);
    
//     // Show confirmation (like your sheet success)
//     alert('✓ Appended ' + onlineSlaves.length + ' slaves to local sheet\nTotal entries: ' + localSheetData.length);
    
//   } catch(e) {
//     alert('Failed to fetch data: ' + e);
//   }
// }

// function getExcludedIds() {
//   const excluded = [];
//   document.querySelectorAll('.sheet-exclude:checked').forEach(cb => {
//     let id = cb.getAttribute('data-id');
//     // Fix common issues: "s.id" → "", "3" → "03", etc.
//     if (id === 's.id' || !id) {
//       // Fallback: get from parent card
//       const card = cb.closest('.slave-card');
//       id = card ? card.getAttribute('data-slave-id') || card.id.replace('slave-', '') : '';
//     }
//     if (id) {
//       excluded.push(id.padStart(2, '0'));  // Ensure "03" format
//     }
//   });
//   console.log(' EXCLUDED:', excluded);  // DEBUG
//   return excluded;
// }

// function downloadLocalSheet() {
//   if (!localSheetData.length) {
//     alert('No data to download');
//     return;
//   }

//   // Build CSV header matching the exact column list requested
//   let csv = 'Timestamp,Slave ID,Serial Number,Motor Type,Motor HP,Freq Max,Output Voltage,Run Freq,Current,DC Voltage,Temperature,Run Time,Actual Head,Actual Flow,Total Run Hours,KWH,Total Flow,PV Current,Software Version,Motor RPM,Motor VLL,Current W Phase,Current V Phase,Current U Phase,Drive Mode,Additional Status,Transformer Serial Number\n';

//   localSheetData.forEach(row => {
//     csv += '"' + row.Timestamp + '",' +
//            '"' + row['Slave ID'] + '",' +
//            '"' + row['Serial Number'] + '",' +
//            '"' + row['Motor Type'] + '",' +
//            '"' + row['Motor HP'] + '",' +
//            '"' + row['Freq Max'] + '",' +
//            '"' + row['Rated Voltage'] + '",' +
//            row.Freq + ',' +
//            row.Current + ',' +
//            row.Voltage + ',' +
//            row.Temperature + ',' +
//            '"' + (row['Run Time'] || '') + '",' +
//            (row['Actual Head'] || 0) + ',' +
//            (row['Actual Flow'] || 0) + ',' +
//            (row['Total Run Hours'] || 0) + ',' +
//            (row.KWH || row.kwh || 0) + ',' +
//            (row['Total Flow'] || 0) + ',' +
//            (row['PV Current'] || 0) + ',' +
//            '"' + (row['Software Version'] || '') + '",' +
//            (row['Motor RPM'] || 0) + ',' +
//            '"' + (row['Motor VLL'] || '') + '",' +
//            (row['Current W Phase'] || 0) + ',' +
//            (row['Current V Phase'] || 0) + ',' +
//            (row['Current U Phase'] || 0) + ',' +
//            (row['Drive Mode'] || 0) + ',' +
//            (row['Additional Status'] || 0) + ',' +
//            '"' + (row['Transformer Serial Number'] || '') + '"\n';
//   });
  
//   const blob = new Blob([csv], { type: 'text/csv;charset=utf-8;' });
//   const url = URL.createObjectURL(blob);
//   const a = document.createElement('a');
//   a.href = url;
//   a.download = 'master_log_' + new Date().toLocaleString('en-IN', { timeZone: 'Asia/Kolkata', year: 'numeric', month: '2-digit', day: '2-digit', hour: '2-digit', minute: '2-digit', second: '2-digit', hour12: false }).replace(/(\/|,|:| )/g, (m) => m === '/' ? '-' : m === ',' ? '_' : m === ':' ? '-' : '_') + '.csv';
//   a.click();
//   URL.revokeObjectURL(url);
//   localSheetData = [];
//   alert('✓ Log downloaded and cleared successfully');
// }

// // Backwards-compatible shim for UI button
// function downloadCurrentLog(){ downloadLocalSheet(); }

// // Serial builder (global)
// function updateGlobalSerialField(){
//   const customer=document.getElementById('g_serialCustomer').value;
//   const voltage=document.getElementById('g_serialVoltage').value;
//   const current=document.getElementById('g_serialCurrent').value;
//   const userInput=(document.getElementById('g_serialUserInput').value||'').padStart(5,'0');
//   const now=new Date(); const month=String(now.getMonth()+1).padStart(2,'0'); const year=String(now.getFullYear()).slice(-2);
//   const fullSerial=customer+voltage+current+month+year+userInput;
//   document.getElementById('g_serialNumber').value=fullSerial;
// }
// function initGlobalSerial(){ updateGlobalSerialField(); }

// // Modal serial builder (existing)
// function updateSerialField(){
//   const customer=document.getElementById('serialCustomer').value;
//   const voltage=document.getElementById('serialVoltage').value;
//   const current=document.getElementById('serialCurrent').value;
//   const userInput=(document.getElementById('serialUserInput').value||'').padStart(5,'0');
//   const now=new Date(); const month=String(now.getMonth()+1).padStart(2,'0'); const year=String(now.getFullYear()).slice(-2);
//   const fullSerial=customer+voltage+current+month+year+userInput;
//   document.getElementById('serialNumber').value=fullSerial;
// }
// function initSerialBuilder(){ updateSerialField(); }

// // Settings open/close
// function openSettings(id,serial,motor,hp){
//   document.getElementById('settingsSlaveId').value=id;
//   const titleEl=document.getElementById('settingsTitle');
//   const subEl=document.getElementById('settingsSubtitle');
//   if(titleEl) titleEl.textContent='PCB ' + id;
//   if(subEl) subEl.textContent=(serial && serial.length)?('Drive Serial: ' + serial):'';
//   document.getElementById('serialUserInput').value='';
//   // preset UI no longer uses selects; values shown in card
//   document.getElementById('freqMaxRead').textContent='--';
//   document.getElementById('controlTypeRead').textContent='--';
//   document.getElementById('ratedVoltageRead').textContent='--';
//   document.getElementById('motorHpRead').textContent='--';
//   document.querySelectorAll('.send-motor-btn').forEach(b=>b.disabled=false);
//   document.querySelectorAll('.retrieve-btn').forEach(b=>b.disabled=false);
//   initSerialBuilder();
//   document.getElementById('settingsModal').classList.add('show');
// }
// function closeSettings(){ document.getElementById('settingsModal').classList.remove('show'); }

// // Fault and stop helpers
// function acknowledgeFault(id){ acknowledgedFaults[id]=true; const el=document.getElementById('faultAlert-'+id); if(el)el.classList.remove('show'); }
// function openStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.add('show'); }
// function closeStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.remove('show'); }
// function showToast(id,msg,kind='info',duration=2500){
//   const el=document.getElementById('toast-'+id); if(!el)return;
//   el.classList.remove('toast-info','toast-ok','toast-warn','toast-error');
//   if(kind==='ok') el.classList.add('toast-ok'); else if(kind==='warn') el.classList.add('toast-warn');
//   else if(kind==='error') el.classList.add('toast-error'); else el.classList.add('toast-info');
//   el.textContent=msg; el.style.display='block';
//   clearTimeout(el._hideTimer); el._hideTimer=setTimeout(()=>{el.style.display='none';},duration);
// }

// function instantStop(id){
//   closeStopOverlay(id);
//   fetch('/stop?id='+id)
//     .then(r=>{ if(r.ok){ showToast(id,'Drive stopped','ok',2200); } else { showToast(id,'Stop failed','error',3000); } })
//     .catch(()=> showToast(id,'Network error','error',3000));
// }

// // Serial save (single device)
//  function saveSerial(){
//    const id=document.getElementById('settingsSlaveId').value;
//    const serial=document.getElementById('serialNumber').value;
//    if(!serial || serial.length<14){ alert('Please complete all serial number fields'); return; }
//    const userInput=document.getElementById('serialUserInput').value;
//    if(!userInput || userInput.trim()===''){ alert('Please enter the 5-digit user serial number'); return; }
//    fetch('/saveserial?id='+id+'&serial='+encodeURIComponent(serial))
//      .then(r=>{ if(r.ok){ alert('✓ Serial number saved: '+serial); const sn=document.getElementById('serial-'+id); if(sn) sn.textContent=serial; } else { alert('✗ Failed to save serial number'); } })
//      .catch(e=>{ alert('Network Error: '+e); });
//  }

// // Single device preset (modal)
// async function sendPMSMPresetAll(hp, ev){
//   const motor='MOTOR 1';
//   const btn = ev?.currentTarget;
//   try{
//     const r=await fetch('/sendmotor-broadcast',{
//       method:'POST', headers:{'Content-Type':'application/json'},
//       body: JSON.stringify({motor, hp, target:'online'})
//     });
//     if(!r.ok){ flashButton(btn,'btn-flash-err'); alert('✗ Broadcast failed ('+r.status+')'); return; }
//     const res=await r.json();
//     flashButton(btn,'btn-flash-ok');
//     alert('✓ '+hp+' HP sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices. Now reading…');
//     await refreshAllParams((res && res.affectedIds)?res.affectedIds:[]);
//   }catch(e){
//     flashButton(btn,'btn-flash-err');
//     alert('Network Error: '+e);
//   }
// }


// function retrieveParams(){
//   const id = document.getElementById('settingsSlaveId')?.value;
//   const retrieveBtn = document.querySelector('.retrieve-btn');
//   const sendBtn = document.querySelector('.send-motor-btn');

//   if(retrieveBtn){ retrieveBtn.textContent='READING...'; retrieveBtn.disabled=true; }
//   if(sendBtn){ sendBtn.disabled=true; }

//   fetch('/readparams?id='+id)
//     .then(r=>r.json())
//     .then(data=>{
//       if(data && data.success){
//         document.getElementById('motorHpRead').textContent=data.motorHP||'--';
//         document.getElementById('freqMaxRead').textContent=data.freqMax||'0';
//         document.getElementById('controlTypeRead').textContent=data.controlType||'0';
//         document.getElementById('ratedVoltageRead').textContent=data.ratedVoltage||'0';
//         const fm=document.getElementById('freqmax-'+id);
//         const rv=document.getElementById('ratedvolt-'+id);
//         if(fm) fm.textContent=(data.freqMax||'0')+' Hz';
//         if(rv) rv.textContent=(data.ratedVoltage||'0')+' V';
//         alert('✓ Data retrieved successfully!');
//       }else{
//         alert('Failed: '+((data && (data.error||data.message))||'Unknown'));
//       }
//     })
//     .catch(e=> alert('Network Error: '+e))
//     .finally(()=>{
//       if(retrieveBtn){ retrieveBtn.disabled=false; retrieveBtn.textContent='RETRIEVE FROM DRIVE'; }
//       if(sendBtn){ sendBtn.disabled=false; sendBtn.textContent='SEND MOTOR CONFIG TO DRIVE'; }
//     });
// }

// // preset for all online (main)
// async function sendPMSMPresetAll(hp, ev){
//   const btn = ev?.currentTarget;
//   try{
//     const dataResp = await fetch('/data');
//     const data = await dataResp.json();
//     const onlineSlaves = (data || []).filter(s => s.online);
    
//     let count = 0;
//     for(let s of onlineSlaves){
//       await fetch('/settings?id='+s.id+'&serial=&motor=MOTOR+1&hp='+encodeURIComponent(hp));
//       count++;
//     }
    
//     flashButton(btn,'btn-flash-ok');
//     alert('✓ Motor HP set to '+hp+' HP for '+count+' online devices');
//   }catch(e){
//     flashButton(btn,'btn-flash-err');
//     alert('Network Error: '+e);
//   }
// }


// // Global actions
// async function startAllOnline(){
//   try{
//     const r=await fetch('/start-all-online',{method:'POST'});
//     if(!r.ok){ alert('✗ Start-all failed ('+r.status+')'); return; }
//     const res=await r.json();
//     alert('✓ Start sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
//   }catch(e){ alert('Network Error: '+e); }
// }
// async function stopAllOnline(){
//   try{
//     const r=await fetch('/stop-all-online',{method:'POST'});
//     if(!r.ok){ alert('✗ Stop-all failed ('+r.status+')'); return; }
//     const res=await r.json();
//     alert('✓ Stop sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
//   }catch(e){ alert('Network Error: '+e); }
// }


// async function retrieveAllParamsMain(){
//   try{
//     const d=await fetch('/data').then(r=>r.json());
//     const ids=(d||[]).filter(x=>x.online).map(x=>x.id);
//     if(!ids.length){ alert('No online devices'); return; }
//     alert('Reading parameters from '+ids.length+' devices...');
//     await refreshAllParams(ids);
//     alert('✓ Parameters updated for all online devices');
//   }catch(e){ alert('Network Error: '+e); }
// }

// // ids: array of slave IDs to read
// // maxRetries: how many times to retry failed ones (default 2)
// async function refreshAllParams(ids, maxRetries = 2) {
//   // If ids not given, build from /data (same as before)
//   let targetIds = ids;
//   if (!targetIds || !targetIds.length) {
//     const d = await fetch('/data').then(r => r.json());
//     targetIds = (d || []).filter(x => x.online).map(x => x.id);
//   }

//   let pending = [...targetIds];
//   let attempt = 0;

//   while (pending.length && attempt <= maxRetries) {
//     const currentBatch = [...pending];
//     const failed = [];

//     await Promise.all(currentBatch.map(async id => {
//       try {
//         const data = await fetch('/readparams?id=' + id).then(r => r.json());
//         if (data && data.success) {
//           const fm = document.getElementById('freqmax-' + id);
//           const rv = document.getElementById('ratedvolt-' + id);
//           if (fm) fm.textContent = (data.freqMax || '0') + ' Hz';
//           if (rv) rv.textContent = (data.ratedVoltage || '0') + ' V';
//         } else {
//           failed.push(id); // logical failure => retry
//         }
//       } catch (e) {
//         failed.push(id);   // network/error => retry
//       }
//     }));

//     pending = failed;
//     attempt++;
//   }

//   // If still pending after retries, you can optionally notify:
//   if (pending.length) {
//     alert('Some devices could not provide params even after retry: ' + pending.join(', '));
//   }
// }

// // Serial bulk assign
// async function assignSerialsToOnline(){
//   const startSerial=document.getElementById('g_serialNumber').value;
//   if(!startSerial || startSerial.length<14){ alert('Please complete serial fields'); return; }
//   try{
//     const r=await fetch('/assign-serials-bulk',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({startSerial, policy:'online'})});
//     if(!r.ok){ throw new Error('HTTP '+r.status); }
//     const data=await r.json();
//     if(data && data.map){
//       Object.entries(data.map).forEach(([id,serial])=>{
//         const el=document.getElementById('serial-'+id);
//         if(el) el.textContent=serial;
//       });
//       alert('✓ Serial numbers assigned to '+Object.keys(data.map).length+' devices');
//     }else{ alert('No devices updated'); }
//   }catch(e){ alert('Network Error: '+e); }
// }

// // Periodic data refresh
// function updateData(){
//   fetch('/data').then(r=>r.json()).then(data=>{
//     (data||[]).forEach(s=>{
//       const card=document.getElementById('slave-'+s.id);
//       if(!card)return;
//       const mt=document.getElementById('motortype-'+s.id);
//       const mh=document.getElementById('motorhp-'+s.id);
//       const fm=document.getElementById('freqmax-'+s.id);
//       const rv=document.getElementById('ratedvolt-'+s.id);
//       const sn=document.getElementById('serial-'+s.id);
//       if(mt)mt.textContent=s.motorType||'Not Set';
//       if(mh)mh.textContent=s.motorHP?(s.motorHP+' HP'):'Not Set';
//       if(fm)fm.textContent=(s.freqMax && s.freqMax!=='--')?(s.freqMax+' Hz'):'--';
//       if(rv)rv.textContent=(s.ratedVolt && s.ratedVolt!=='--')?(s.ratedVolt+' V'):'--';
//       if(sn)sn.textContent=s.DriveSerialNumber||'--';

//       if(s.online){
//         card.classList.remove('offline'); card.classList.add('online');
//         card.classList.remove('fault','running');
//         const faultAlert=document.getElementById('faultAlert-'+s.id);
//         const faultCodeEl=document.getElementById('faultCode-'+s.id);
//         const faultNameEl=document.getElementById('faultName-'+s.id);
//         if(s.fault>0){
//           card.classList.add('fault');
//           if(faultCodeEl)faultCodeEl.textContent=s.fault;
//           if(faultNameEl)faultNameEl.textContent=(faultNames[s.fault]||'Unknown');
//           if(!acknowledgedFaults[s.id]&&faultAlert){ faultAlert.classList.add('show'); }
//           prevFaults[s.id]=s.fault;
//         }else{
//           const fa=document.getElementById('faultAlert-'+s.id);
//           if(fa)fa.classList.remove('show');
//           acknowledgedFaults[s.id]=false;
//           if(s.isRunning)card.classList.add('running');
//           prevFaults[s.id]=0;
//         }
//         const f=document.getElementById('freq-'+s.id);
//         const v=document.getElementById('volt-'+s.id);
//         const t=document.getElementById('temp-'+s.id);
//         const c=document.getElementById('curr-'+s.id);
//         const r=document.getElementById('runtime-'+s.id);
//         if(f)f.textContent=s.frequency;
//         if(v)v.textContent=s.voltage;
//         if(t)t.textContent=s.temperature;
//         if(c)c.textContent=s.current;
//         if(r)r.textContent=s.runtime;
//       }else{
//         card.classList.remove('online','fault','running'); card.classList.add('offline');
//       }
//     });
//   });
// }

// // Initialize
// restoreToolbar('tb-serial');
// restoreToolbar('tb-pmsm');
// initGlobalSerial();

// let excludedIds = new Set();

// // Toggle exclude state when clicking near the left badge area
// document.addEventListener('click', (ev) => {
//   const card = ev.target.closest('.slave-card');
//   if (!card) return;

//   const rect = card.getBoundingClientRect();
//   const clickX = ev.clientX - rect.left;

//   // Only treat clicks in the left 50px as "badge click"
//   if (clickX > 50) return;

//   const sid = card.getAttribute('data-slave-id');
//   if (!sid) return;

//   if (excludedIds.has(sid)) {
//     excludedIds.delete(sid);
//     card.classList.remove('excluded');
//   } else {
//     excludedIds.add(sid);
//     card.classList.add('excluded');
//   }
// });

// // Add this ONCE in your <script> after slaveGrid is built
// document.addEventListener('change', function(e) {
//   if (e.target.classList.contains('sheet-exclude')) {
//     const card = e.target.closest('.slave-card');
//     if (e.target.checked) {
//       card.classList.add('excluded');
//     } else {
//       card.classList.remove('excluded');
//     }
//     console.log(' Exclude toggled:', e.target.getAttribute('data-id'), e.target.checked);
//   }
// });


// // Used in sendSheetThenStopAll()
// function getExcludedIds() {
//   return Array.from(excludedIds);
// }

// setInterval(updateData,1000);
// </script>
// </body></html>
// )rawliteral";
//   return html;
// }

// void handleAssignSerialsBulk() {
//   if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
//   String body = server.arg("plain");
//   StaticJsonDocument<512> doc;
//   if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

//   String startSerial = doc["startSerial"] | "";
//   String policy = doc["policy"] | "online";
//   if (startSerial.length() < 14) { server.send(400, "application/json", "{\"success\":false,\"error\":\"serial_too_short\"}"); return; }

//   String prefix = startSerial.substring(0, startSerial.length() - 5);
//   int base = startSerial.substring(startSerial.length() - 5).toInt();

//   DynamicJsonDocument resp(2048);
//   JsonObject map = resp.createNestedObject("map");

//   int i = 0;
//   for (auto &s : slaves) {
//     if (policy == "online") {
//       bool online = (s.rawJson.length() > 0);
//       if (!online) continue;
//     }
//     char buf[6]; snprintf(buf, sizeof(buf), "%05d", base + i);
//     String serial = prefix + String(buf);

//     // Update your state
//     s.serialNumber = serial;
//     s.DriveSerialNumber = serial;

//     map[s.id] = serial;
//     i++;
//   }
//   resp["success"] = true;
//   String out; serializeJson(resp, out);
//   server.send(200, "application/json", out);
// }

// void handleSendMotorBroadcast() {
//   if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
//   String body = server.arg("plain");
//   StaticJsonDocument<512> doc;
//   if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

//   String motor = doc["motor"] | "";
//   String hp    = doc["hp"]    | "";
//   String target= doc["target"]| "online";

//   DynamicJsonDocument resp(2048);
//   JsonArray affected = resp.createNestedArray("affectedIds");

//   for (auto &s : slaves) {
//     if (target == "online") {
//       bool online = (s.rawJson.length() > 0);
//       if (!online) continue;
//     }
//     // Update cached UI state
//     s.motorType = motor;
//     s.motorHP   = hp;

//     // If pushing to slaves over IP/HTTP is required, do it here; otherwise master-only state is enough for UI
//     // Example: if each slave has IP stored as s.ip:
//     if (s.ip.length()) {
//       HTTPClient http;
//       String url = String("http://") + s.ip + "/setmotor?motor=" + urlEncode(motor) + "&hp=" + hp;
//       http.begin(url);
//       http.setTimeout(3000);
//       http.GET(); // ignore response; we'll verify by readback
//       http.end();
//     }
//     affected.add(s.id);
//   }
//   resp["success"] = true;
//   String out; serializeJson(resp, out);
//   server.send(200, "application/json", out);
// }

// // Utility for URL encoding (if not already present)
// String urlEncode(const String &s) {
//   String out;
//   char c;
//   char code0, code1, code2;
//   for (int i = 0; i < (int)s.length(); i++) {
//     c = s.charAt(i);
//     if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += c;
//     else if (c == ' ') out += '+';
//     else {
//       code1 = (c & 0xF) + '0';
//       if ((c & 0xF) > 9) code1 = (c & 0xF) - 10 + 'A';
//       code0 = (c >> 4) + '0';
//       if ((c >> 4) > 9) code0 = (c >> 4) - 10 + 'A';
//       code2 = '\0';
//       out += '%'; out += code0; out += code1;
//     }
//   }
//   return out;
// }

// void handleStartAllOnline() {
//   DynamicJsonDocument resp(1024);
//   JsonArray arr = resp.createNestedArray("affectedIds");
//   for (auto &s : slaves) {
//     bool online = (s.rawJson.length() > 0);
//     if (!online) continue;
//     // Reuse your existing start path:
//     // If slaves accept master’s HTTP command by id:
//     // http://<master-ip>/start?id=<id> is local; for direct-to-slave over IP, use s.ip
//     if (s.ip.length()) {
//       HTTPClient http;
//       String url = String("http://") + s.ip + "/start";
//       http.begin(url);
//       http.setTimeout(1000);
//       http.GET();
//       http.end();
//       arr.add(s.id);
//     } else {
//       // fallback: call internal command by id to your own route
//       // build a synthetic request if you have a helper; otherwise skip
//     }
//   }
//   resp["success"] = true;
//   String out; serializeJson(resp, out);
//   server.send(200, "application/json", out);
// }

// void handleStopAllOnline() {
//   DynamicJsonDocument resp(1024);
//   JsonArray arr = resp.createNestedArray("affectedIds");
//   for (auto &s : slaves) {
//     bool online = (s.rawJson.length() > 0);
//     if (!online) continue;
//     if (s.ip.length()) {
//       HTTPClient http;
//       String url = String("http://") + s.ip + "/stop";
//       http.begin(url);
//       http.setTimeout(1000);
//       http.GET();
//       http.end();
//       arr.add(s.id);
//     }
//   }
//   resp["success"] = true;
//   String out; serializeJson(resp, out);
//   server.send(200, "application/json", out);
// }
// // ========== Build JSON ==========
// String buildDataJSON() {
//   String json = "[";
//   bool first = true;
  
//   for (auto &s : slaves) {
//     if (!first) json += ",";
//     first = false;
    
//     StaticJsonDocument<4096> doc;
//     DeserializationError err = deserializeJson(doc, s.rawJson);
//     bool online = (!err && s.rawJson.length() > 0);
    
//     json += "{\"id\":\"" + s.id + "\",\"online\":" + String(online ? "true" : "false");
    
//     // ALWAYS include motor config (even if offline)
//     json += ",\"motorType\":\"" + getMotorTypeName(s.motorType) + "\"";
//     json += ",\"motorHP\":\"" + s.motorHP + "\"";
//     json += ",\"DriveSerialNumber\":\"" + s.DriveSerialNumber + "\"";
//     json += ",\"freqMax\":\"" + (s.paramsValid ? String(s.freqMax) : "--") + "\"";
//     json += ",\"ratedVolt\":\"" + (s.paramsValid ? String(s.ratedVoltage) : "--") + "\"";
    
//     if (online) {
//       JsonObject d = doc["drive_data"];
//       int motorFreq = (int)d["Motor_Run_Freq"];
//       bool isRunning = (motorFreq > 0);
//       int faultCode = (int)d["fault_state"];
      
//       unsigned long currentRunTime = s.totalRunTime;
//       if (s.wasRunning && s.runStartTime > 0) {
//         currentRunTime += ((millis() / 1000) - s.runStartTime);
//       }
      
//       json += ",\"frequency\":" + String(motorFreq);
//       json += ",\"voltage\":\"" + String((float)d["DC_volts"] / 10.0, 1) + "\"";
//       json += ",\"temperature\":\"" + String((float)d["device_temperature"] / 10.0, 1) + "\"";
//       json += ",\"current\":\"" + String((float)d["motor_current"] / 100.0, 2) + "\"";
//       json += ",\"fault\":" + String(faultCode);
//       json += ",\"faultName\":\"" + getFaultName(faultCode) + "\"";
//       json += ",\"isRunning\":" + String(isRunning ? "true" : "false");
//       json += ",\"runtime\":\"" + formatRunTime(currentRunTime) + "\"";
//       json += ",\"actualHead\":\"" + String((float)d["Actual_Head"] / 10.0, 1) + "\"";
//       json += ",\"actualFlow\":\"" + String((float)d["Actual_Flow"] / 10.0, 1) + "\"";
//       json += ",\"totalRunHours\":" + String((int)d["Total_Run_Hours"]);
//       json += ",\"kwh\":\"" + String((float)d["KWH"] / 10.0, 2) + "\"";
//       json += ",\"totalFlow\":" + String((int)d["Total_Flow"]);
//       json += ",\"pvCurrent\":\"" + String((float)d["PV_Current"] / 100.0, 2) + "\"";
//       json += ",\"softwareVersion\":\"" + String((int)d["Software_version"]) + "\"";
//       json += ",\"motorRPM\":" + String((int)d["Motor_RPM"]);
//       json += ",\"motorVLL\":\"" + String((float)d["motor_vll"] / 10.0, 1) + "\"";
//       json += ",\"currentWPhase\":\"" + String((float)d["motor_current_w_ph"] / 100.0, 2) + "\"";
//       json += ",\"currentVPhase\":\"" + String((float)d["motor_current_v_ph"] / 100.0, 2) + "\"";
//       json += ",\"currentUPhase\":\"" + String((float)d["motor_current_u_ph"] / 100.0, 2) + "\"";
//       json += ",\"driveMode\":" + String((int)d["drive_mode"]);
//       json += ",\"additionalStatus\":" + String((int)d["Additional_status"]);

//     }
    
//     json += "}";
//   }
  
//   json += "]";
//   return json;
// }

// void setup() {
//   Serial.begin(115200);
//   delay(500);

//   initializeSlaves();

//   // FIXED: AP first with MAX 8 CLIENTS (was default 4)
//   WiFi.mode(WIFI_AP_STA);
//   WiFi.softAPConfig(IPAddress(192,168,4,1), IPAddress(192,168,4,1), IPAddress(255,255,255,0));
//   WiFi.softAP(AP_SSID, AP_PASS, 1, 0, 10);  // ← CHANNEL 1, HIDDEN 0, MAX_CLIENTS 8
  
//   Serial.print("AP IP: ");
//   // Serial.println(WiFi.softAPIP());

//   // STA connection
//   WiFi.setHostname("master");
//   WiFi.begin(STA_SSID, STA_PASS);
//   Serial.print("Connecting");
//   unsigned long start = millis();
//   while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
//     delay(300);
//     Serial.print(".");
//   }
//   if (WiFi.status() == WL_CONNECTED) {
//     // Serial.println("\nWiFi OK: " + WiFi.localIP().toString());
//     configTime(0, 0, "pool.ntp.org");
//   }

//   if (MDNS.begin("master")) {
//     MDNS.addService("http", "tcp", 80);
//     // Serial.println("mDNS: http://master.local");
//   } else {
//     // Serial.println("mDNS failed to start");
//     return;
//   }

//   // All your existing routes
//   server.on("/submit", HTTP_POST, handleSubmit);
//   server.on("/", HTTP_GET, []() { server.send(200, "text/html", buildIndexPage()); });
//   server.on("/data", HTTP_GET, []() { server.send(200, "application/json", buildDataJSON()); });
//   server.on("/settings", HTTP_GET, handleSettings);
//   server.on("/sendmotor", HTTP_GET, handleSendMotorConfig);
//   server.on("/readparams", HTTP_GET, handleReadMotorParams);
//   server.on("/start", HTTP_GET, handleStart);
//   server.on("/stop", HTTP_GET, handleStop);
//   server.on("/reset", HTTP_GET, handleReset);
//   server.on("/saveserial", handleSaveSerial); 
//   // server.on("/sendtosheet", handleSendToSheet);
//   server.on("/assign-serials-bulk", HTTP_POST, handleAssignSerialsBulk);
//   server.on("/sendmotor-broadcast", HTTP_POST, handleSendMotorBroadcast);
//   server.on("/start-all-online", HTTP_POST, handleStartAllOnline);
//   server.on("/stop-all-online", HTTP_POST, handleStopAllOnline);
//   // server.on("/sheet-then-stop-all-online", HTTP_POST, handleSheetThenStopAllOnline);
  
//   server.begin();
//   // Serial.println("Server started! Max 8 slave connections.");
// }

// void loop() {
//   server.handleClient();
//   // debugPrintSlots();
// }

// // =======================12/01/2026=======================
// #include <dummy.h>
// #include <WiFi.h>
// #include <WebServer.h>
// #include <HTTPClient.h>
// #include <ArduinoJson.h>
// #include <vector>
// #include <ESPmDNS.h>

// // --------- USER CONFIG ----------
// // const char* STA_SSID = "HEXMOTO_OFFICE2G";
// // const char* STA_PASS = "Hexmoto*Finance#1";

// const char* STA_SSID = "Hexmoto_EXT";
// const char* STA_PASS = "HEX@12345678";

// const char* AP_SSID  = "MasterAP";                
// const char* AP_PASS  = "masterap123";             

// // const char* GOOGLE_SHEETS_URL = "";
// // const char* GOOGLE_SHEETS_URL = "https://script.google.com/macros/s/AKfycbwGfYebBCZoxZOrvvkVCgrW0WTG1WyFQLjJ8R_h39DHdGdpMt8ykG5gGxN3l92l0NwqBA/exec";

// WebServer server(80);

// // ---------- SLAVE IDS ----------
// const int TOTAL_SLAVES = 10;
// // String SLAVE_IDS[] = {"01", "02", "03", "04", "05", "06", "07", "08", "09", "10"};
// String SLAVE_IDS[] = {"01", "02", "03", "04", "05"};

// // ---------- Fault Names Mapping ----------
// String getFaultName(int faultCode) {
//   switch(faultCode) {
//     case 0: return "NO Fault";
//     case 1: return "DC UV Fault";
//     case 2: return "DC OV Fault";
//     case 3: return "OC in Run";
//     case 4: return "Inverse OL";
//     case 5: return "Over Temp";
//     case 6: return "Output SC";
//     case 7: return "Earth Fault";
//     case 8: return "Unbalance";
//     case 9: return "EXT 1 FLT";
//     case 10: return "Phase Fail";
//     case 11: return "COMM Fail";
//     case 12: return "SURGE PV";
//     case 13: return "Drive OFF";
//     case 14: return "Motor Stall";
//     case 15: return "Over Speed";
//     case 16: return "EXT 2 FLT";
//     case 17: return "Load DisCntd";
//     case 18: return "DRY RUN!";
//     case 19: return "WATER Level";
//     case 20: return "CONTROL Err";
//     case 21: return "DC LOW";
//     case 22: return "DC HIGH";
//     default: return "Unknown Fault";
//   }
// }

// // ---------- Motor Type Name Mapping ----------
// String getMotorTypeName(const String &motorType) {
//   if (motorType == "MOTOR 1") return "PMSM";
//   if (motorType == "MOTOR 2") return "ACIM";
//   if (motorType == "MOTOR 3") return "CHOKE";
//   return motorType; // Return as-is if unknown
// }

// // ---------- Slave Data Structure ----------
// struct SlaveData {
//   String id;
//   String ip;
//   String DriveSerialNumber;          // ← Serial number stored here!
//   String lastUpdate;
//   String rawJson;
//   String gs_status;
//   unsigned long runStartTime;
//   unsigned long totalRunTime;
//   bool wasRunning;
//   String serialNumber;
//   String motorType;
//   String motorHP;
//   uint16_t freqMax;
//   uint16_t controlType;
//   uint16_t ratedVoltage;
//   bool paramsValid;
// };

// std::vector<SlaveData> slaves;

// // ---------- Initialize All Slaves ----------
// void initializeSlaves() {
//   for (int i = 0; i < TOTAL_SLAVES; i++) {
//     SlaveData s;
//     s.id = SLAVE_IDS[i];
//     s.ip = "";
//     s.lastUpdate = "";
//     s.rawJson = "";
//     s.gs_status = "N/A";
//     s.runStartTime = 0;
//     s.totalRunTime = 0;
//     s.wasRunning = false;
//     s.serialNumber = "";
//     s.DriveSerialNumber ="";
//     s.motorType = "MOTOR 1";
//     s.motorHP = "1";
//     s.freqMax = 0;
//     s.controlType = 0;
//     s.ratedVoltage = 0;
//     s.paramsValid = false;
//     slaves.push_back(s);
//   }
//   // Serial.println("Initialized " + String(TOTAL_SLAVES) + " slave placeholders");
// }


// // ---------- Find or Create Slave ----------
// SlaveData* findOrCreateSlave(const String &id, const String &ip = "") {
//   for (auto &s : slaves) {
//     if (s.id == id) {
//       if (ip.length() > 0) s.ip = ip;
//       return &s;
//     }
//   }
//   // Serial.println("WARNING: Slave ID '" + id + "' not found in predefined list!");
//   return nullptr;
// }


// // ---------- Time Utility ----------
// String nowISO() {
//   time_t t = time(nullptr);
//   struct tm *tm = localtime(&t);
//   char buf[64];
//   if (tm) strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
//   else strcpy(buf, "unknown");
//   return String(buf);
// }

// // ---------- Format Run Time (MM:SS) ----------
// String formatRunTime(unsigned long seconds) {
//   unsigned long minutes = seconds / 60;
//   unsigned long secs = seconds % 60;
//   char buf[8];
//   sprintf(buf, "%02lu:%02lu", minutes, secs);
//   return String(buf);
// }

// // ---------- Flatten JSON ----------
// String flattenJSON(const String &input) {
//   StaticJsonDocument<2048> inDoc;
//   DeserializationError err = deserializeJson(inDoc, input);
//   if (err) return input;

//   StaticJsonDocument<2048> flat;
//   for (JsonPair kv : inDoc.as<JsonObject>()) {
//     if (String(kv.key().c_str()) != "drive_data") {
//       flat[kv.key()] = kv.value();
//     }
//   }

//   if (inDoc.containsKey("drive_data")) {
//     JsonObject data = inDoc["drive_data"].as<JsonObject>();
//     for (JsonPair kv : data) {
//       flat[kv.key()] = kv.value();
//     }
//   }

//   String output;
//   serializeJson(flat, output);
//   return output;
// }


// void handleSaveSerial() {
//   if (!server.hasArg("id") || !server.hasArg("serial")) {
//     // Serial.println("✗ Missing parameters");
//     server.send(400, "text/plain", "Missing parameters");
//     return;
//   }
  
//   String sid = server.arg("id");
//   String serial = server.arg("serial");
  
//   // Store in master
//   bool found = false;
//   for (auto &s : slaves) {
//     if (s.id == sid) {
//       s.serialNumber = serial;
//       s.DriveSerialNumber = serial;
//       // Serial.println("Assined Serial number is : " + s.DriveSerialNumber);
//       // Serial.println("✓ Serial number saved successfully in master");
//       // Serial.println("=============================");
//       found = true;
//       break;
//     }
//   }
  
//   if (!found) {
//     // Serial.println("✗ Slave not found in list");
//     // Serial.println("=============================");
//     server.send(404, "text/plain", "Slave not found");
//     return;
//   }
  
//   server.send(200, "text/plain", "Serial number saved");
// }

// // ---------- Handle POST from Slave ----------
// void handleSubmit() {
//   if (server.method() != HTTP_POST) {
//     server.send(405, "text/plain", "Method Not Allowed");
//     return;
//   }

//   String body = server.arg("plain");
//   if (body.isEmpty()) {
//     server.send(400, "text/plain", "Empty body");
//     return;
//   }

//   Serial.println("\n=== HANDLE SUBMIT ===");
//   Serial.print("Body: ");
//   Serial.println(body);

//   // Bigger doc to avoid overflow when many fields
//   StaticJsonDocument<4096> doc;
//   DeserializationError err = deserializeJson(doc, body);

//   String sid;

//   if (!err && doc.containsKey("slave_id")) {
//     sid = String((const char*)doc["slave_id"]);

//     Serial.print("Raw slave_id: ");
//     Serial.println(sid);

//     // Normalize forms like "slave-1" or "1" to "01"
//     if (sid.startsWith("slave-")) {
//       String numPart = sid.substring(6);
//       int num = numPart.toInt();
//       sid = (num < 10) ? "0" + String(num) : String(num);
//     } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
//       sid = "0" + sid;
//     }
//   } else {
//     if (err) {
//       Serial.print("JSON ERROR in handleSubmit: ");
//       Serial.println(err.c_str());
//     }
//     sid = server.client().remoteIP().toString();
//   }

//   Serial.print("Normalized SID: ");
//   Serial.println(sid);

//   String slaveIP = server.client().remoteIP().toString();
//   SlaveData* rec = findOrCreateSlave(sid, slaveIP);

//   if (!rec) {
//     Serial.println("WARNING: Slave ID not found in predefined list!");
//   }

//   if (rec) {
//     rec->lastUpdate = nowISO();
//     rec->rawJson = body;

//     Serial.print("Slot ");
//     Serial.print(rec->id);
//     Serial.print(" rawJson len = ");
//     Serial.println(rec->rawJson.length());

//     if (!err) {
//       JsonObject d = doc["drive_data"];
//       int motorFreq = (int)d["Motor_Run_Freq"];
//       bool isRunning = (motorFreq > 0);

//       unsigned long now = millis() / 1000;

//       if (isRunning && !rec->wasRunning) {
//         rec->runStartTime = now;
//         rec->wasRunning = true;
//       } else if (!isRunning && rec->wasRunning) {
//         if (rec->runStartTime > 0) {
//           rec->totalRunTime += (now - rec->runStartTime);
//         }
//         rec->wasRunning = false;
//         rec->runStartTime = 0;
//       }
//     }

//     Serial.println("✓ Updated slave " + sid);
//   }

//   // No per-submit Google Sheets call here; sheet logging is done elsewhere.
//   String gsStatus = "NOT SENT";
//   if (rec) rec->gs_status = gsStatus;

//   StaticJsonDocument<256> resp;
//   resp["status"] = "received";
//   resp["slave"] = sid;
//   String respStr;
//   serializeJson(resp, respStr);
//   server.send(200, "application/json", respStr);
// }


// // ---------- Handle Settings Update ----------
// void handleSettings() {
//   if (!server.hasArg("id") || !server.hasArg("serial") || !server.hasArg("motor") || !server.hasArg("hp")) {
//     server.send(400, "text/plain", "Missing parameters");
//     return;
//   }
  
//   String sid = server.arg("id");
//   String serial = server.arg("serial");
//   String motor = server.arg("motor");
//   String hp = server.arg("hp");
  
//   for (auto &s : slaves) {
//     if (s.id == sid) {
//       s.serialNumber = serial;
//       s.motorType = motor;
//       s.motorHP = hp;
//       // Serial.println("Settings updated for " + sid);
//       server.send(200, "text/plain", "OK");
//       return;
//     }
//   }
//   server.send(404, "text/plain", "Not found");
// }

// void handleSendMotorConfig() {
//   if (!server.hasArg("id") || !server.hasArg("motor") || !server.hasArg("hp")) {
//     server.send(400, "text/plain", "Missing parameters");
//     return;
//   }
  
//   String sid = server.arg("id");
//   String motor = server.arg("motor");
//   String hp = server.arg("hp");
  
//   // Serial.println("\n=== Send Motor Config ===");
//   // Serial.println("Slave ID: " + sid);
  
//   String slaveIP = "";
//   for (auto &s : slaves) {
//     if (s.id == sid && s.ip.length() > 0) {
//       slaveIP = s.ip;
//       s.motorType = motor;
//       s.motorHP = hp;
//       Serial.println("Found slave IP: " + slaveIP);
//       break;
//     }
//   }
  
//   if (slaveIP.length() == 0) {
//     Serial.println("ERROR: Slave not found or offline");
//     server.send(404, "text/plain", "Slave offline or not found");
//     return;
//   }
  
//   HTTPClient http;
//   String url = "http://" + slaveIP + "/setmotor?motor=" + encodeURIComponent(motor) + "&hp=" + hp;
//   // Serial.println("Sending to: " + url);
  
//   http.begin(url);
//   http.setTimeout(5000);
  
//   // Serial.println("Waiting for response...");
//   int code = http.GET();
//   // Serial.println("HTTP Code: " + String(code));
  
//   String response = "";
//   if (code > 0) {
//     response = http.getString();
//     // Serial.println("Response: " + response);
//   } else {
//     // Serial.println("HTTP Error: " + http.errorToString(code));
//     return;
//   }
  
//   http.end();
  
//   if (code == 200) {
//     server.send(200, "text/plain", "response");
//   } else {
//     server.send(500, "text/plain", "Failed: HTTP " + String(code) + " - " + http.errorToString(code));
//   }
// }


// // Helper function to URL encode
// String encodeURIComponent(String str) {
//   String encoded = "";
//   char c;
//   for (int i = 0; i < str.length(); i++) {
//     c = str.charAt(i);
//     if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
//       encoded += c;
//     } else if (c == ' ') {
//       encoded += "%20";
//     } else {
//       char buf[4];
//       sprintf(buf, "%%%02X", c);
//       encoded += buf;
//     }
//   }
//   return encoded;
// }

// // ---------- Handle Read Motor Params from Slave ----------
// void handleReadMotorParams() {
//   if (!server.hasArg("id")) {
//     server.send(400, "application/json", "{\"error\":\"Missing id\"}");
//     return;
//   }
  
//   String sid = server.arg("id");
  
//   String slaveIP = "";
//   SlaveData* slaveData = nullptr;
  
//   for (auto &s : slaves) {
//     if (s.id == sid && s.ip.length() > 0) {
//       slaveIP = s.ip;
//       slaveData = &s;
//       break;
//     }
//   }
  
//   if (slaveIP.length() == 0) {
//     server.send(404, "application/json", "{\"error\":\"Slave offline\"}");
//     return;
//   }
  
//   HTTPClient http;
//   String url = "http://" + slaveIP + "/getparams";
//   // Serial.println("Reading motor params from: " + url);
//   http.begin(url);
//   // http.setTimeout(3000);
//   http.setTimeout(3000);
//   int code = http.GET();
//   String response = http.getString();
//   http.end();
  
//   // Serial.println("Response code: " + String(code));
//   // Serial.println("Response body: " + response);
  
//   if (code == 200 && slaveData) {
//     // Parse and store the parameters
//     StaticJsonDocument<1024> doc;
//     DeserializationError err = deserializeJson(doc, response);
    
//     if (!err && doc.containsKey("success") && doc["success"]) {
//       slaveData->freqMax = doc["freqMax"] | 0;
//       slaveData->controlType = doc["controlType"] | 0;
//       slaveData->ratedVoltage = doc["ratedVoltage"] | 0;
//       slaveData->paramsValid = true;
      

//     } else {
//       // Serial.println("✗ Failed to parse JSON or success=false");
//       return;
//     }
    
//     server.send(200, "application/json", response);
//   } else {
//     // Serial.println("✗ HTTP request failed");
//     server.send(500, "application/json", "{\"error\":\"Failed to read\"}");
//   }
// }


// // ---------- Send Command to Slave ----------
// void handleCommand(const String &cmd) {
//   if (!server.hasArg("id")) {
//     server.send(400, "text/plain", "Missing ID");
//     return;
//   }
//   String sid = server.arg("id");

//   for (auto &s : slaves) {
//     if (s.id == sid && s.ip.length() > 0) {
//       HTTPClient http;
//       String url = "http://" + s.ip + "/" + cmd;
//       http.begin(url);
//       int code = http.GET();
//       http.end();
//       server.send(200, "text/plain", "OK");
//       return;
//     }
//   }
//   server.send(404, "text/plain", "Not found");
// }

// // void handleTrigger() { handleCommand("trigger"); }
// void handleStart()   { handleCommand("start"); }
// void handleStop()    { handleCommand("stop"); }

// void handleReset() {
//   if (!server.hasArg("id")) {
//     server.send(400, "text/plain", "Missing id");
//     return;
//   }

//   String sid = server.arg("id");

//   // Find slave and reset runtime
//   bool found = false;
//   for (auto &s : slaves) {
//     if (s.id == sid) {
//       // Reset runtime counters
//       s.totalRunTime = 0;
//       s.runStartTime = 0;
//       s.wasRunning = false;
//       // Serial.println("✓ Runtime reset to 00:00 for slave " + sid);
//       found = true;
//       break;
//     }
//   }

//   if (found) {
//     server.send(200, "text/plain", "Runtime reset");
//   } else {
//     // Serial.println("✗ Slave not found");
//     server.send(404, "text/plain", "Slave not found");
//   }
  
// }

// // :root{
// //   --panel-bg:#7fa9b8; --display-bg:#000080; --led-color:#ffff00; --led-glow:#ff4400;
// //   --label-bg:rgba(255,255,255,0.85); --label-text:#000080; --card-bg:#a8c5d1;
// //   --border-metal:#2c3e50; --fault-color:#ff0000
// // }

// String buildIndexPage() {
//   String html = "<!doctype html><html><head><meta charset='utf-8'><title>ESP32 Master</title>";
//   html += R"rawliteral(
// <style>
// @import url('https://fonts.googleapis.com/css2?family=Rajdhani:wght@500;700&display=swap');

// :root{
//   --border-metal:#2c3e50; --fault-color:#ff0000
// }

// body{font-family:'Segoe UI',Arial,sans-serif;background:linear-gradient(135deg,#051f3b 0%,#7fa9b8 100%);margin:0;padding:20px;display:flex;flex-direction:column;align-items:center;min-height:100vh}
// .panel{width:95%;max-width:1400px}
// h1{text-align:center;color:#1a3a4a;text-shadow:2px 2px 4px rgba(255, 255, 255, 0.2);font-size:28px;margin-bottom:12px}

// /* Collapsible toolbars */
// .toolbar-wrap{
//   width:100%; box-sizing:border-box; margin:8px 0 12px 0;
//   border:3px solid #06c; border-radius:12px; overflow:hidden;
//   background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);
//   box-shadow:0 6px 22px rgba(0,102,204,0.18)
// }
// .toolbar-head{ display:flex; align-items:center; justify-content:space-between; padding:8px 12px; background:#e9f2ff; border-bottom:1px solid #cfe3ff }
// .toolbar-toggle{
//   background:#06c; color:#fff; border:none; border-radius:6px;
//   font-size:12px; font-weight:800; cursor:pointer; padding:6px 10px
// }
// .toolbar-body{ padding:12px 14px }
// .toolbar-body.hidden{ display:none }

// /* Toolbar content elements */
// .toolbar-row{display:flex;gap:10px;flex-wrap:wrap;align-items:flex-end}
// .tfield{display:flex;flex-direction:column;gap:4px}
// .tlabel{font-size:13px;font-weight:900;color:#495057;text-transform:uppercase;letter-spacing: 0.06em;}
// .tselect,.tinput{padding:6px 8px;border:2px solid #ced4da;border-radius:6px;font-size:13px;min-width:100px}
// .tgenerated{
//   background:#e9ecef; font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif;font-size:26px;font-weight:900;color:#06c;
//   letter-spacing:2px;text-align:center;border:2px solid #ced4da;border-radius:8px;padding:8px 10px;min-width:260px
// }
// .tbtn{padding: 8px 12px;border:none;border-radius:8px;font-size:12px;font-weight:900;color:#fff;cursor:pointer;letter-spacing: 0.04em}
// .tbtn-assign{background:#28a745}
// .tbtn-motor{background:#ff8c00}

// /* Local sheet buttons styling */
// .tbtn[onclick*="appendToLocalSheet"] { background: #28a745 !important; }
// .tbtn[onclick*="downloadCurrentLog"] { background: #17a2b8 !important; }
// .tbtn[onclick*="clearLog"] { background: #6c757d !important; font-size: 11px; }

// /* Grid and Cards */
// .grid{display:block;padding:8px 10px}
// .slave-card{
//   position:relative;width:100%;margin:14px 0;border:2px solid var(--border-metal);border-radius:8px;
//   background:linear-gradient(180deg, rgba(168,197,209,0.55) 0%, rgba(168,197,209,0.35) 100%);
//   padding:18px 18px 18px 82px; box-sizing:border-box;
//   box-shadow: inset 0 1px 0 rgba(255,255,255,0.35), 0 2px 8px rgba(0,0,0,0.08)
// }
// .slave-card::before{
//   content: attr(data-slave-id); position:absolute; left:18px; top:14px;
//   width:36px;height:20px;border:2px solid var(--border-metal);border-radius:4px;
//   display:flex;align-items:center;justify-content:center;font-weight:700;font-size:11px;color:#1a3a4a;background:#fff
// }

// /* When excluded, show wrong mark instead of ID */
// .slave-card.excluded::before {
//   content: "✖";          /* or "X" or "❌" */
//   background: #ffdddd;
//   color: #a22;
// }
// .row-inner{border:2px solid var(--border-metal); border-radius:10px;background:#eaf3ff; padding:10px 12px;box-shadow: inset 0 1px 0 rgba(255,255,255,0.6)}

// /* Single-line metrics */
// .meter-strip{
//   background:linear-gradient(180deg,#000080 0%, #001b8a 100%);
//   border:2px solid var(--border-metal); border-radius:10px;
//   padding:6px 8px; display:flex; align-items:center; gap:8px; flex-wrap:nowrap; justify-content:space-between;
//   box-shadow: inset 0 0 12px rgba(0,0,0,0.45); margin-bottom:10px
// }
// .meter-pill{
//   background:linear-gradient(180deg,#0013c0 0%, #00108f 100%);
//   border:2px solid var(--border-metal); border-radius:8px;
//   padding:6px 8px; flex: 1 1 0; min-width: 0; max-width: 20%; color:#fff;
//   display:flex; flex-direction:column; align-items:center; box-shadow: inset 0 0 10px rgba(0,0,0,0.35)
// }
// .pill-title{ font-size:10px; font-weight:900; text-transform:uppercase; letter-spacing:0.5px }
// .pill-row{ display:flex; gap:4px; align-items:baseline; margin-top:1px }
// .pill-val{
//   font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif; font-size:26px; font-weight:700; color:var(--led-color); letter-spacing: 0.04em; line-height: 1;
//   text-shadow:none, 0 0 1px #fff3
// }
// .pill-unit{ font-size:16px; font-weight:900; opacity:0.9 }

// /* Info + buttons */
// .row-info{ display:grid; grid-template-columns:1.2fr 1fr; gap:14px; align-items:start }
// .info-grid{ display:grid; grid-template-columns:1fr 1fr; gap:8px }

// /* Compact inline meta row */
// .info-inline{
//   background:rgba(255,255,255,0.6);
//   border:1px solid #b8c6d0;
//   border-radius:6px;
//   padding:6px 8px;
//   display:flex;
//   align-items:center;
//   gap:10px;
//   font-size:12px;
//   font-weight:700;
//   color:#1a3a4a;
// }
// .info-inline .meta{ display:flex; align-items:baseline; gap:6px; white-space:nowrap }
// .info-inline .sep{ opacity:0.6 }
// /* Small DC-power badge shown beside the serial inside the info-inline box */
// .serial-dcpower{ background: #eaf3ff; border:1px solid #b8c6d0; color:#056; font-weight:900; border-radius:6px; padding:4px 8px; margin-left:6px; font-size:12px }

// /* Micro buttons */
// .micro-buttons{ display:flex; gap:8px; flex-wrap:wrap; justify-content:flex-end }
// .micro{
//   padding:6px 10px; font-size:11px; font-weight:900; border-radius:6px; border:2px solid var(--border-metal);
//   color:#fff; cursor:pointer; box-shadow: inset 0 1px 0 rgba(255,255,255,0.25), 0 2px 6px rgba(0,0,0,0.15)
// }
// .micro-start{ background:#28a745 } .micro-stop{ background:#ff8c00 } .micro-reset{ background:#06c } .micro-settings{ background:#6c757d }
// .micro:hover{ transform:translateY(-1px) } .micro:active{ transform:translateY(1px) }

// /* Overlays, toasts, state */
// .fault-overlay,.stop-overlay{
//   position:absolute; z-index:110; left:0; right:0; top:0; bottom:0; border-radius:10px;   padding:12px; border-radius:10px;
//   display:none;
//   overflow:auto;           /* scroll if content is taller than card */
// }
// .fault-overlay{ background:linear-gradient(135deg,#ff5555 0%,#ff0000 100%); border:3px solid #8b0000; display:none; overflow:auto; box-shadow:0 8px 25px rgba(255,0,0,0.6) }
// .fault-overlay.show{display:flex;flex-direction:column;align-items:center;justify-content:center}
// .fault-header{text-align:center;margin-bottom:10px} .fault-icon{font-size:40px;margin-bottom:8px}
// .fault-title{font-size:18px;font-weight:bold;color:#fff;text-transform:uppercase;text-shadow:2px 2px 4px rgba(0,0,0,0.3)}
// .fault-details{background:rgba(255,255,255,0.95);border-radius:8px;padding:12px;margin:10px 0;width:100%;max-width:520px}
// .fault-info{display:flex;justify-content:space-between;margin:8px 0;font-size:14px}
// .fault-label{font-weight:bold;color:#333} .fault-value{color:#f00;font-weight:900;font-size:16px}
// .fault-ack-btn{width:100%;max-width:520px;padding:10px;background:#fff;color:#f00;border:3px solid #f00;border-radius:8px;font-weight:bold;font-size:14px;cursor:pointer;margin-top:10px;text-transform:uppercase}

// .stop-overlay{ background:rgba(0,0,0,0.55); backdrop-filter:blur(2px); border:2px solid #ff8c00; display:none; align-items:center; justify-content:center }
// .stop-overlay.show{ display:flex }
// .stop-overlay-content{
//   background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%); border:4px solid #ff8c00; border-radius:12px;
//   padding:14px; width:100%; max-width:520px; box-shadow:0 10px 40px rgba(255,140,0,0.35)
// }
// .stop-overlay-title{ text-align:center; font-size:18px; font-weight:900; color:#ff8c00; margin-bottom:8px; text-transform:uppercase }
// .stop-overlay-message{ text-align:center; font-size:13px; color:#333; margin-bottom:12px }
// .stop-overlay-buttons{ display:flex; flex-direction:column; gap:8px }
// .stop-overlay-btn{ width:100%; padding:10px; border:none; border-radius:8px; font-size:13px; font-weight:bold; cursor:pointer; text-transform:uppercase }
// .stop-overlay-btn-sheet{ background:#28a745; color:#fff } .stop-overlay-btn-stop{ background:#ff8c00; color:#fff } .stop-overlay-btn-cancel{ background:#6c757d; color:#fff }

// .inline-toast{
//   position:absolute; z-index:120; left:90px; right:26px; top:8px;
//   padding:8px 10px; border-radius:8px; display:none; text-align:center;
//   border:2px solid transparent; font-weight:700; font-size:12px
// }
// .toast-info{background:#d1ecf1;color:#0c5460;border-color:#bee5eb}
// .toast-ok{background:#d4edda;color:#155724;border-color:#c3e6cb}
// .toast-warn{background:#fff3cd;color:#856404;border-color:#ffeeba}
// .toast-error{background:#f8d7da;color:#721c24;border-color:#f5c6cb}

// .slave-card.online{ border-color:#ffcc00 } .slave-card.running{ border-color:#0c4 } .slave-card.offline{ border-color:#c44 }
// .offline-msg{ text-align:center; font-weight:bold; color:#900; font-size:16px; padding:12px; background:rgba(255,200,200,0.5); border-radius:8px }

// /* Settings modal (unchanged structure) */
// .settings-modal{display:none;position:fixed;z-index:2000;left:0;top:0;width:100%;height:100%;background:rgba(0,0,0,0.7);animation:fadeIn 0.3s;overflow-y:auto}
// .settings-modal.show{display:flex;align-items:center;justify-content:center}
// @keyframes fadeIn{from{opacity:0}to{opacity:1}}
// .settings-content{background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);border:4px solid #06c;border-radius:15px;padding:30px;max-width:600px;width:90%;max-height:90vh;overflow-y:auto;box-shadow:0 10px 50px rgba(0,102,204,0.5)}
// .settings-header{text-align:center;margin-bottom:20px}
// .settings-title{font-size:28px;font-weight:900;color:#06c;margin:6px 0;text-transform:uppercase}
// .settings-subtitle{font-size:18px;font-weight:700;color:#333;margin-bottom:6px}
// .form-group{margin-bottom:20px}
// .form-row{display:flex;gap:15px;margin-bottom:20px}
// .form-group-half{flex:1}
// .form-input,.form-select{width:100%;padding:10px;border:2px solid #ccc;border-radius:6px;font-size:14px;box-sizing:border-box}
// .serial-builder{background:#f8f9fa;border:2px solid #dee2e6;border-radius:8px;padding:15px;margin:10px 0}
// .serial-row{display:flex;gap:10px;margin-bottom:10px}
// .serial-field{flex:1;display:flex;flex-direction:column}
// .serial-sublabel{font-size:11px;font-weight:bold;color:#495057;margin-bottom:4px;text-transform:uppercase}
// .form-select-sm,.form-input-sm{width:100%;padding:6px;border:1px solid #ced4da;border-radius:4px;font-size:13px}
// .save-serial-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
// .send-motor-btn{width:100%;padding:12px;background:#ff8c00;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;margin:20px 0}
// .retrieve-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
// .params-display-box{display:flex;align-items:center;justify-content:space-between;background:linear-gradient(135deg,#f8f9fa 0%, #e9ecef 100%);border:2px solid #06c;border-radius:10px;padding:15px 20px;margin:15px 0;box-shadow:0 4px 12px rgba(0, 102, 204, 0.15)}
// .param-item{display:flex;align-items:baseline;gap:6px;flex:1;justify-content:center}
// .param-label{font-size:12px;font-weight:bold;color:#495057;text-transform:uppercase}
// .param-value{font-family:'Orbitron', monospace;font-size:22px;font-weight:900;color:#06c;min-width:50px;text-align:center}
// .param-unit{font-size:14px;font-weight:bold;color:#6c757d}
// .param-separator{font-size:24px;color:#dee2e6;font-weight:300;padding:0 10px}
// .settings-buttons{display:flex;gap:10px;margin-top:10px}
// .settings-btn{flex:1;padding:12px;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;background:#6c757d;color:#fff}


// /* Base transition for smooth color changes */
// .tbtn, .micro, .stop-overlay-btn, .save-serial-btn, .send-motor-btn, .retrieve-btn{
//   transition: background-color 160ms ease, transform 80ms ease, box-shadow 160ms ease;
// }

// /* Hover and active (press) feedback */
// .tbtn:hover, .micro:hover, .stop-overlay-btn:hover, .save-serial-btn:hover, .send-motor-btn:hover, .retrieve-btn:hover{
//   filter: brightness(1.25);
//   box-shadow: 0 2px 8px rgba(0,0,0,0.18);
// }
// .tbtn:active, .micro:active, .stop-overlay-btn:active, .save-serial-btn:active, .send-motor-btn:active, .retrieve-btn:active{
//   transform: translateY(1px);
//   filter: brightness(0.95);
// }

// /* Disabled state clarity */
// .tbtn:disabled, .micro:disabled, .stop-overlay-btn:disabled, .save-serial-btn:disabled, .send-motor-btn:disabled, .retrieve-btn:disabled{
//   opacity: 0.55;
//   cursor: not-allowed;
//   box-shadow: none;
// }

// // .transformer-serial-bar {
// //   margin-top: 4px;
// // }

// // .transformer-serial {
// //   width: 170px;
// //   font-size: 13px;
// //   padding: 6px 10px;
// //   border-radius: 999px;
// //   border: 2px solid rgba(255,255,255,0.9);
// //   background: rgba(255,255,255,0.15);
// //   color: #013a63;
// //   outline: none;
// //   box-shadow: 0 2px 4px rgba(0,0,0,0.25);
// //   transition: border-color 120ms ease, box-shadow 120ms ease, background 120ms ease;
// // }

// .transformer-serial::placeholder {
//   color: rgba(1,42,74,0.65);
//   font-style: italic;
// }

// .transformer-serial:focus {
//   border-color: #06c;
//   background: rgba(255,255,255,0.9);
//   box-shadow: 0 0 0 2px rgba(0,102,204,0.25);
// }


// /* One-second flash utility colors */
// .btn-flash-ok{ background-color:#28a745 !important; }   /* green flash */ 
// .btn-flash-warn{ background-color:#ff8c00 !important; } /* orange flash */
// .btn-flash-err{ background-color:#dc3545 !important; }  /* red flash */


// /* Responsive */
// @media (max-width:1100px){ .pill-val{ font-size:15px } }
// @media (max-width:980px){
//   .meter-strip{ gap:6px; padding:6px }
//   .pill-title{ font-size:9px }
//   .pill-val{ font-size:14px }
//   .pill-unit{ font-size:14px }
//   .row-info{ grid-template-columns:1fr; gap:10px }
//   .micro-buttons{ justify-content:flex-start }
// }
// /* Optional compact view */
// .compact .toolbar-wrap{ display:none }
// .compact .info-inline{ display:none }
// </style>
// </head><body>
// <div class='panel'>
//   <div class="viewbar">
//     <label><input type="checkbox" id="compactToggle" onchange="document.body.classList.toggle('compact', this.checked)"> Compact view</label>
//   </div>

//   <!-- Collapsible Serial Number Builder -->
//   <div class="toolbar-wrap" id="tb-serial">
//     <div class="toolbar-head">
//       <button class="toolbar-toggle" onclick="toggleToolbar('tb-serial')">Hide/Show</button>
//     </div>
//     <div class="toolbar-body" id="tb-serial-body">
//       <div class="toolbar-row">
//         <div class="tfield"><label class="tlabel">Customer</label>
//           <select id="g_serialCustomer" class="tselect" onchange="updateGlobalSerialField()">
//             <option value="B">Regular (B)</option>
//             <option value="P">Elcozen (P)</option>
//           </select>
//         </div>
//         <div class="tfield"><label class="tlabel">Voltage</label>
//           <select id="g_serialVoltage" class="tselect" onchange="updateGlobalSerialField()">
//             <option value="20">20V</option><option value="45">45V</option><option value="46">46V</option>
//             <option value="50">50V</option><option value="80">80V</option><option value="90">90V</option>
//           </select>
//         </div>
//         <div class="tfield"><label class="tlabel">Current</label>
//           <select id="g_serialCurrent" class="tselect" onchange="updateGlobalSerialField()">
//             <option value="08">8A</option><option value="10">10A</option><option value="12">12A</option><option value="13">13A</option>
//             <option value="15">15A</option><option value="20">20A</option>
//           </select>
//         </div>
//         <div class="tfield"><label class="tlabel">User Serial (6 digits)</label>
//           <input id="g_serialUserInput" class="tinput" maxlength="6" placeholder="000001" oninput="updateGlobalSerialField()">
//         </div>
//         <div class="tfield" style="flex:1;min-width:260px">
//           <label class="tlabel">Generated Serial</label>
//           <input id="g_serialNumber" class="tgenerated" readonly>
//         </div>
//         <button class="tbtn tbtn-assign" onclick="assignSerialsToOnline()">Assign to all online</button>
//         <button class="tbtn tbtn-assign" onclick="appendToLocalSheet()">Append to Local Sheet</button>
//         <button class="tbtn" onclick="downloadCurrentLog()" style="background:#17a2b8">Download Log</button>
//         <button class="tbtn" onclick="clearLog()">✖ Clear Local Log</button>
//       </div>
//     </div>
//   </div>

//   <!-- Collapsible Presets and Global Actions -->
//   <div class="toolbar-wrap" id="tb-pmsm">
//     <div class="toolbar-head">
//       <button class="toolbar-toggle" onclick="toggleToolbar('tb-pmsm')">Hide/Show</button>
//     </div>
//     <div class="toolbar-body" id="tb-pmsm-body">
//       <div class="toolbar-row" style="gap:8px">
//         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('1', event)"> 1HP</button>
//         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('3', event)"> 3HP</button>
//         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('5', event)"> 5HP</button>
//         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('7.5', event)"> 7.5HP</button>
//         <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('10', event)"> 10HP</button>

//         <button class="tbtn tbtn-assign" onclick="startAllOnline()">Start all online</button>
//         <button class="tbtn tbtn-assign" onclick="stopAllOnline()">Stop all online</button>
//         <!-- <button class="tbtn tbtn-assign" onclick="sendSheetThenStopAll()">Send to sheet + Stop all</button> -->
//         <button class="tbtn tbtn-assign" onclick="retrieveAllParamsMain()">Retrieve all</button>
//       </div>
//     </div>
//   </div>

//   <div class='grid' id='slaveGrid'>
// )rawliteral";

//   // Build device cards
//   for (auto &s : slaves) {
//     StaticJsonDocument<2048> doc;
//     DeserializationError err = deserializeJson(doc, s.rawJson);
//     bool online = (!err && s.rawJson.length() > 0);

//     int faultState = 0;
//     bool isRunning = false;
//     if (online) {
//       JsonObject d = doc["drive_data"];
//       faultState = (int)d["fault_state"];
//       isRunning = ((int)d["Motor_Run_Freq"] > 0);
//     }

//     unsigned long currentRunTime = s.totalRunTime;
//     if (s.wasRunning && s.runStartTime > 0) {
//       currentRunTime += ((millis() / 1000) - s.runStartTime);
//     }
//     String runtimeStr = formatRunTime(currentRunTime);

//     String cardClass = "slave-card";
//     if (online) {
//       cardClass += " online";
//       if (faultState > 0) cardClass += " fault";
//       else if (isRunning) cardClass += " running";
//     } else {
//       cardClass += " offline";
//     }

//     html += "<div class='" + cardClass + "' id='slave-" + s.id + "' data-fault-code='" + String(faultState) + "' data-slave-id='" + s.id + "'>";

//     // Fault overlay
//     String faultClass = "fault-overlay";
//     if (faultState > 0) faultClass += " show";
//     html += "<div class='" + faultClass + "' id='faultAlert-" + s.id + "'>";
//     html += "  <div class='fault-details'>";
//     html += "    <div class='fault-info'><span class='fault-label'>Name:</span><span class='fault-value' id='faultName-" + s.id + "'>" + getFaultName(faultState) + "</span></div>";
//     html += "  </div>";
//     html += "  <button class='fault-ack-btn' onclick=\"acknowledgeFault('" + s.id + "')\">ACKNOWLEDGE</button>";
//     html += "</div>";

//     // // Stop overlay
//     // html += "<div class='stop-overlay' id='stopOverlay-" + s.id + "'>";
//     // html += "  <div class='stop-overlay-content'>";
//     // html += "    <div class='stop-overlay-buttons'>";
//     // // html += "      <button class='stop-overlay-btn stop-overlay-btn-sheet' onclick=\"sendToSheetAndStop('" + s.id + "')\">SEND TO SHEET & STOP</button>";
//     // html += "      <button class='stop-overlay-btn stop-overlay-btn-stop' onclick=\"instantStop('" + s.id + "')\">STOP IMMEDIATELY</button>";
//     // html += "      <button class='stop-overlay-btn stop-overlay-btn-cancel' onclick=\"closeStopOverlay('" + s.id + "')\">CANCEL</button>";
//     // html += "    </div>";
//     // html += "  </div>";
//     // html += "</div>";

//     html += "<div class='inline-toast' id='toast-" + s.id + "'></div>";

//     // Inner panel
//     html += "<div class='row-inner'>";
//     html += "<div class='meter-strip'>";

//     if (online) {
//       JsonObject d = doc["drive_data"];
//       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='volt-" + s.id + "'>" + String((float)d["DC_volts"] / 10.0, 1) + "</div><div class='pill-unit'>V</div></div></div>";
//       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='freq-" + s.id + "'>" + String((int)d["Motor_Run_Freq"]) + "</div><div class='pill-unit'>Hz</div></div></div>";
//       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='curr-" + s.id + "'>" + String((float)d["motor_current"] / 100.0, 2) + "</div><div class='pill-unit'>A</div></div></div>";
//       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='temp-" + s.id + "'>" + String((float)d["device_temperature"] / 10.0, 1) + "</div><div class='pill-unit'>°C</div></div></div>";
//       html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val runtime-digits' id='runtime-" + s.id + "'>" + runtimeStr + "</div><div class='pill-unit'></div></div></div>";
//     } else {
//       html += "  <div class='meter-pill'><div class='pill-title'>OFFLINE</div><div class='pill-row'><div class='pill-val'>--</div></div></div>";
//     }

//     html += "</div>"; // meter-strip

//     html += "  <div class='row-info'>";
//     html += "    <div class='info-grid'>";

//     // Motor type and HP remain in grid for visibility
//     // prepare DC power text for display (use -- when offline or missing)
//     String dcPowerText = "--";
//     if (online) {
//       JsonObject d2 = doc["drive_data"];
//       if (d2.containsKey("DC_power")) dcPowerText = String((float)d2["DC_power"] / 10.0, 1) + "kW"; // scaled to kW (raw/10 then /1000) — non-breaking space
//     }
//     html += "      <div class='info-inline'>";
//     // html += "        <span id='freqmax-" + s.id + "'>--</span></span>";
//     // html += "        <span class='sep'>|</span>";
//     // html += "        <span id='ratedvolt-" + s.id + "'>--</span></span>";
//     // html += "        <span class='sep'>|</span>";
//     html += "        <span id='serial-" + s.id + "'>" + (s.DriveSerialNumber.length() ? s.DriveSerialNumber : "--") + "</span>";
//     // show instantaneous DC power next to serial (same box)
//     html += "        <span class='serial-dcpower' id='dcpower-" + s.id + "'>" + dcPowerText + "</span>";
//     html += "      </div>";
//     html += "<div class='transformer-serial-bar'>";
//     html += "  <input type='text' class='transformer-serial'  placeholder='Transformer Serial'  data-id='" + s.id + "'>";
//     html += "</div>";

//     html += "    </div>";
//     html += "    <div class='micro-buttons'>";
//     html += "      <button class='micro micro-start' onclick=\"fetch('/start?id=" + s.id + "')\">START</button>";
//     // html += "      <button class='micro micro-stop' onclick=\"openStopOverlay('" + s.id + "')\">STOP</button>";
//     html += "      <button class='micro micro-stop' onclick=\"fetch('/stop?id=" + s.id + "')\">STOP</button>";
//     html += "      <button class='micro micro-reset' onclick=\"fetch('/reset?id=" + s.id + "')\">RESET</button>";
//     html += "      <button class='micro micro-settings' onclick=\"openSettings('" + s.id + "','" + s.DriveSerialNumber + "','" + s.motorType + "','" + s.motorHP + "')\">SETTINGS</button>";
//     html += "    </div>";
//     html += "  </div>"; // row-info

//     html += "</div>"; // row-inner
//     html += "</div>"; // slave-card
//   }

//   html += "</div></div>";
//   html += R"rawliteral(
// <!-- Settings modal (single-device config preserved) -->
// <div id="settingsModal" class="settings-modal">
//   <div class="settings-content">
//     <div class="settings-header">
//       <div class="settings-title" id="settingsTitle">⚙ SETTINGS</div>
//       <div class="settings-subtitle" id="settingsSubtitle"></div>
//     </div>
//     <form id="settingsForm">
//       <input type="hidden" id="settingsSlaveId">

//       <!-- Serial Builder (unchanged) -->
//       <div class="form-group">
//         <div class="serial-builder">
//           <div class="serial-row">
//             <div class="serial-field">
//               <label class="serial-sublabel">Customer:</label>
//               <select id="serialCustomer" class="form-select-sm" onchange="updateSerialField()">
//                 <option value="B">Regular (B)</option>
//                 <option value="P">Elcozen (P)</option>
//               </select>
//             </div>
//             <div class="serial-field">
//               <label class="serial-sublabel">Voltage:</label>
//               <select id="serialVoltage" class="form-select-sm" onchange="updateSerialField()">
//                 <option value="20">20V</option>
//                 <option value="45">45V</option>
//                 <option value="46">46V</option>
//                 <option value="50">50V</option>
//                 <option value="80">80V</option>
//                 <option value="90">90V</option>
//               </select>
//             </div>
//             <div class="serial-field">
//               <label class="serial-sublabel">Current:</label>
//               <select id="serialCurrent" class="form-select-sm" onchange="updateSerialField()">
//                 <option value="08">8A</option>
//                 <option value="10">10A</option>
//                 <option value="12">12A</option>
//                 <option value="13">13A</option>
//                 <option value="15">15A</option>
//                 <option value="20">20A</option>
//               </select>
//             </div>
//             <div class="serial-field">
//               <label class="serial-sublabel">User Serial (6 digits):</label>
//               <input type="text" id="serialUserInput" class="form-input-sm" placeholder="000001" maxlength="6" oninput="updateSerialField()">
//             </div>
//           </div>
//         </div>
//         <input type="text" id="serialNumber" class="form-input" readonly style="background:#e9ecef;font-family:'Orbitron',monospace;font-size:18px;font-weight:900;color:#06c;letter-spacing:2px;text-align:center">
//         <button type="button" class="save-serial-btn" onclick="saveSerial()">SAVE SERIAL NUMBER</button>
//       </div>

//       <!-- presets for single device -->
//       <div class="form-group">
//         <div class="toolbar-row" style="gap:8px">
//           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('1', event)">1HP</button>
//           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('3', event)">3HP</button>
//           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('5', event)">5HP</button>
//           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('7.5', event)">7.5HP</button>
//           <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('10', event)">10HP</button>
//         </div>
//       </div>

//     <hr style="margin:20px 0;border:1px solid #ccc">
//     <h4 style="text-align:center;color:#06c;margin-bottom:15px">READ DRIVE</h4>
//     <div class="params-display-box">
//       <div class="param-item">
//         <span class="param-value" id="motorHpRead">--</span>
//         <span class="param-unit">HP</span>
//       </div>
//       <div class="param-separator">|</div>
//       <div class="param-item">
//         <span class="param-value" id="freqMaxRead">--</span>
//         <span class="param-unit">Hz</span>
//       </div>
//       <div class="param-separator">|</div>
//       <div class="param-item">
//         <span class="param-value" id="controlTypeRead">--</span>
//       </div>
//       <div class="param-separator">|</div>
//       <div class="param-item">
//         <span class="param-value" id="ratedVoltageRead">--</span>
//         <span class="param-unit">V</span>
//       </div>
//     </div>
//     <button type="button" class="retrieve-btn" onclick="retrieveParams()">RETRIEVE FROM DRIVE</button>
//     <div class="settings-buttons"><button type="button" class="settings-btn settings-btn-close" onclick="closeSettings()">CLOSE</button></div>
//     </form></div></div>

// <script>
// // Fault names
// const faultNames={0:"NO Fault",1:"DC UV Fault",2:"DC OV Fault",3:"OC in Run",4:"Inverse OL",5:"Over Temp",6:"Output SC",7:"Earth Fault",8:"Unbalance",9:"EXT 1 FLT",10:"Phase Fail",11:"COMM Fail",12:"SURGE PV",13:"Drive OFF",14:"Motor Stall",15:"Over Speed",16:"EXT 2 FLT",17:"Load DisCntd",18:"DRY RUN!",19:"WATER Level",20:"CONTROL Err",21:"DC LOW",22:"DC HIGH"};
// let prevFaults={}; let acknowledgedFaults={};

// // Collapsible toolbar logic
// function toggleToolbar(id){
//   const body=document.getElementById(id+'-body'); if(!body) return;
//   const key='toolbar.'+id;
//   const collapsed=body.classList.toggle('hidden');
//   try{ localStorage.setItem(key,collapsed?'collapsed':'expanded'); }catch(e){}
// }
// function restoreToolbar(id){
//   const body=document.getElementById(id+'-body'); if(!body) return;
//   const key='toolbar.'+id;
//   let state=null; try{ state=localStorage.getItem(key);}catch(e){}
//   if(state==='collapsed'){ body.classList.add('hidden'); }
// }

// function flashButton(el, cls='btn-flash-ok', ms=1000){
//   if(!el) return;
//   el.classList.add(cls);
//   clearTimeout(el._flashTimer);
//   el._flashTimer = setTimeout(()=> el.classList.remove(cls), ms);
// }

// function sendPMSMPresetSingle(hp, ev){
//   const id=document.getElementById('settingsSlaveId')?.value;
//   const btn = ev?.currentTarget || document.querySelector('.send-motor-btn');
//   // Just set the motor HP value without sending config
//   fetch('/settings?id='+id+'&serial=&motor=MOTOR+1&hp='+encodeURIComponent(hp))
//     .then(r=>{
//       if(r.ok){
//         flashButton(btn,'btn-flash-ok');
//         document.getElementById('motorHpRead').textContent=hp;
//         alert('✓ Motor HP set to '+hp+' HP');
//       }else{
//         flashButton(btn,'btn-flash-err');
//         alert('✗ Failed to set motor HP');
//       }
//     })
//     .catch(e=>{ flashButton(btn,'btn-flash-err'); alert('Network Error: '+e); });
// }

// // Client-side helper: map motor type code to display name
// function getMotorTypeName(motorType) {
//   if (!motorType) return 'PMSM';
//   if (motorType === 'MOTOR 1') return 'PMSM';
//   if (motorType === 'MOTOR 2') return 'ACIM';
//   if (motorType === 'MOTOR 3') return 'CHOKE';
//   return motorType;
// }

// function getTransformerSerials() {
//   // Returns an object: { '01': 'TX123', '02': 'TX456', ... }
//   const out = {};
//   document.querySelectorAll('.transformer-serial').forEach(input => {
//     out[input.getAttribute('data-id')] = input.value.trim();
//   });
//   return out;
// }

// // Local sheet storage (client-side in browser)
// let localSheetData = [];
// let logSessionId = Date.now();

// // Clear log (reset for new session)
// function clearLog() {
//   if (confirm('Clear local sheet data? This cannot be undone.')) {
//     localSheetData = [];
//     logSessionId = Date.now();
//     alert('Local sheet cleared');
//   }
// }

// async function appendToLocalSheet() {
//   try {
//     const dataResp = await fetch('/data');
//     const data = await dataResp.json();
//     // const now = new Date().toISOString();
//     const istTime = new Date().toLocaleString("en-IN", {
//       timeZone: "Asia/Kolkata",
//       hour12: true
//     });
//     // Get ONLY currently online slaves (like your sheet logic)
//     const onlineSlaves = (data || []).filter(function(s){ return s.online && s.fault === 0; }).map(function(s){
//       return {
//         Timestamp: istTime,
//         "Slave ID": s.id,
//         "Serial Number": s.DriveSerialNumber || '--',
//         "Motor Type": s.motorType ? getMotorTypeName(s.motorType) : 'PMSM',
//         "Motor HP": s.motorHP || 'Not Set',
//         "Freq Max": s.freqMax || '--',
//         "Rated Voltage": (s.voltage ? (s.voltage / 1.41).toFixed(1) : '--'),
//         Freq: s.frequency || 0,
//         Current: s.current || 0,
//         Voltage: s.voltage || 0,
//         Temperature: s.temperature || 0,
//         "Run Time": s.runtime || '--',
//         "Actual Head": s.actualHead || 0,
//         "Actual Flow": s.actualFlow || 0,
//         "Total Run Hours": s.totalRunHours || 0,
//         KWH: s.kwh || 0,
//         "Total Flow": s.totalFlow || 0,
//         "PV Current": s.pvCurrent || 0,
//         "Software Version": s.softwareVersion || '--',
//         "Motor RPM": s.motorRPM || 0,
//         "Motor VLL": s.motorVLL || '--',
//         "Current W Phase": s.currentWPhase || 0,
//         "Current V Phase": s.currentVPhase || 0,
//         "Current U Phase": s.currentUPhase || 0,
//         "Drive Mode": s.driveMode || 0,
//         "DC Power": s.dcPower || 0,
//         "Additional Status": s.additionalStatus || 0,
//         "Transformer Serial Number": (getTransformerSerials()[s.id] || '--')
//       };    });
    

//     if (onlineSlaves.length === 0) {
//       alert('No healthy online slaves to log');
//       return;
//     }
    
//     // Append to existing log
//     localSheetData.push(...onlineSlaves);
    
//     // Show confirmation (like your sheet success)
//     alert('✓ Appended ' + onlineSlaves.length + ' slaves to local sheet\nTotal entries: ' + localSheetData.length);
    
//   } catch(e) {
//     alert('Failed to fetch data: ' + e);
//   }
// }

// function getExcludedIds() {
//   const excluded = [];
//   document.querySelectorAll('.sheet-exclude:checked').forEach(cb => {
//     let id = cb.getAttribute('data-id');
//     // Fix common issues: "s.id" → "", "3" → "03", etc.
//     if (id === 's.id' || !id) {
//       // Fallback: get from parent card
//       const card = cb.closest('.slave-card');
//       id = card ? card.getAttribute('data-slave-id') || card.id.replace('slave-', '') : '';
//     }
//     if (id) {
//       excluded.push(id.padStart(2, '0'));  // Ensure "03" format
//     }
//   });
//   console.log(' EXCLUDED:', excluded);  // DEBUG
//   return excluded;
// }

// function downloadLocalSheet() {
//   if (!localSheetData.length) {
//     alert('No data to download');
//     return;
//   }

//   // Build CSV header matching the exact column list requested
//   let csv = 'Timestamp,Slave ID,Serial Number,Motor Type,Motor HP,Freq Max,Output Voltage,Run Freq,Current,DC Voltage,DC Power (kW),Temperature,Run Time,Actual Head,Actual Flow,Total Run Hours,KWH,Total Flow,PV Current,Software Version,Motor RPM,Motor VLL,Current W Phase,Current V Phase,Current U Phase,Drive Mode,Additional Status,Transformer Serial Number\n';

//   localSheetData.forEach(row => {
//     csv += '"' + row.Timestamp + '",' +
//            '"' + row['Slave ID'] + '",' +
//            '"' + row['Serial Number'] + '",' +
//            '"' + row['Motor Type'] + '",' +
//            '"' + row['Motor HP'] + '",' +
//            '"' + row['Freq Max'] + '",' +
//            '"' + row['Rated Voltage'] + '",' +
//            row.Freq + ',' +
//            row.Current + ',' +
//            row.Voltage + ',' +
//            Number(row['DC Power'] || 0).toFixed(1) + ',' +
//            row.Temperature + ',' +
//            '"' + (row['Run Time'] || '') + '",' +
//            (row['Actual Head'] || 0) + ',' +
//            (row['Actual Flow'] || 0) + ',' +
//            (row['Total Run Hours'] || 0) + ',' +
//            (row.KWH || row.kwh || 0) + ',' +
//            (row['Total Flow'] || 0) + ',' +
//            (row['PV Current'] || 0) + ',' +
//            '"' + (row['Software Version'] || '') + '",' +
//            (row['Motor RPM'] || 0) + ',' +
//            '"' + (row['Motor VLL'] || '') + '",' +
//            (row['Current W Phase'] || 0) + ',' +
//            (row['Current V Phase'] || 0) + ',' +
//            (row['Current U Phase'] || 0) + ',' +
//            (row['Drive Mode'] || 0) + ',' +
//            (row['Additional Status'] || 0) + ',' +
//            '"' + (row['Transformer Serial Number'] || '') + '"\n';
//   });
  
//   const blob = new Blob([csv], { type: 'text/csv;charset=utf-8;' });
//   const url = URL.createObjectURL(blob);
//   const a = document.createElement('a');
//   a.href = url;
//   a.download = 'master_log_' + new Date().toLocaleString('en-IN', { timeZone: 'Asia/Kolkata', year: 'numeric', month: '2-digit', day: '2-digit', hour: '2-digit', minute: '2-digit', second: '2-digit', hour12: false }).replace(/(\/|,|:| )/g, (m) => m === '/' ? '-' : m === ',' ? '_' : m === ':' ? '-' : '_') + '.csv';
//   a.click();
//   URL.revokeObjectURL(url);
//   localSheetData = [];
//   alert('✓ Log downloaded and cleared successfully');
// }

// // Backwards-compatible shim for UI button
// function downloadCurrentLog(){ downloadLocalSheet(); }

// // Serial builder (global)
// function updateGlobalSerialField(){
//   const customer=document.getElementById('g_serialCustomer').value;
//   const voltage=document.getElementById('g_serialVoltage').value;
//   const current=document.getElementById('g_serialCurrent').value;
//   const userInput=(document.getElementById('g_serialUserInput').value||'').padStart(6,'0');
//   const now=new Date(); const month=String(now.getMonth()+1).padStart(2,'0'); const year=String(now.getFullYear()).slice(-2);
//   const fullSerial=customer+voltage+current+month+year+userInput;
//   document.getElementById('g_serialNumber').value=fullSerial;
// }
// function initGlobalSerial(){ updateGlobalSerialField(); }

// // Modal serial builder (existing)
// function updateSerialField(){
//   const customer=document.getElementById('serialCustomer').value;
//   const voltage=document.getElementById('serialVoltage').value;
//   const current=document.getElementById('serialCurrent').value;
//   const userInput=(document.getElementById('serialUserInput').value||'').padStart(6,'0');
//   const now=new Date(); const month=String(now.getMonth()+1).padStart(2,'0'); const year=String(now.getFullYear()).slice(-2);
//   const fullSerial=customer+voltage+current+month+year+userInput;
//   document.getElementById('serialNumber').value=fullSerial;
// }
// function initSerialBuilder(){ updateSerialField(); }

// // Settings open/close
// function openSettings(id,serial,motor,hp){
//   document.getElementById('settingsSlaveId').value=id;
//   const titleEl=document.getElementById('settingsTitle');
//   const subEl=document.getElementById('settingsSubtitle');
//   if(titleEl) titleEl.textContent='PCB ' + id;
//   if(subEl) subEl.textContent=(serial && serial.length)?('Drive Serial: ' + serial):'';
//   document.getElementById('serialUserInput').value='';
//   // preset UI no longer uses selects; values shown in card
//   document.getElementById('freqMaxRead').textContent='--';
//   document.getElementById('controlTypeRead').textContent='--';
//   document.getElementById('ratedVoltageRead').textContent='--';
//   document.getElementById('motorHpRead').textContent='--';
//   document.querySelectorAll('.send-motor-btn').forEach(b=>b.disabled=false);
//   document.querySelectorAll('.retrieve-btn').forEach(b=>b.disabled=false);
//   initSerialBuilder();
//   document.getElementById('settingsModal').classList.add('show');
// }
// function closeSettings(){ document.getElementById('settingsModal').classList.remove('show'); }

// // Fault and stop helpers
// function acknowledgeFault(id){ acknowledgedFaults[id]=true; const el=document.getElementById('faultAlert-'+id); if(el)el.classList.remove('show'); }
// function openStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.add('show'); }
// function closeStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.remove('show'); }
// function showToast(id,msg,kind='info',duration=2500){
//   const el=document.getElementById('toast-'+id); if(!el)return;
//   el.classList.remove('toast-info','toast-ok','toast-warn','toast-error');
//   if(kind==='ok') el.classList.add('toast-ok'); else if(kind==='warn') el.classList.add('toast-warn');
//   else if(kind==='error') el.classList.add('toast-error'); else el.classList.add('toast-info');
//   el.textContent=msg; el.style.display='block';
//   clearTimeout(el._hideTimer); el._hideTimer=setTimeout(()=>{el.style.display='none';},duration);
// }

// function instantStop(id){
//   closeStopOverlay(id);
//   fetch('/stop?id='+id)
//     .then(r=>{ if(r.ok){ showToast(id,'Drive stopped','ok',2200); } else { showToast(id,'Stop failed','error',3000); } })
//     .catch(()=> showToast(id,'Network error','error',3000));
// }

// // Serial save (single device)
//  function saveSerial(){
//    const id=document.getElementById('settingsSlaveId').value;
//    const serial=document.getElementById('serialNumber').value;
//    if(!serial || serial.length<15){ alert('Please complete all serial number fields'); return; }
//    const userInput=document.getElementById('serialUserInput').value;
//    if(!userInput || userInput.trim()==='' || userInput.trim().length<6){ alert('Please enter the 6-digit user serial number'); return; }
//    fetch('/saveserial?id='+id+'&serial='+encodeURIComponent(serial))
//      .then(r=>{ if(r.ok){ alert('✓ Serial number saved: '+serial); const sn=document.getElementById('serial-'+id); if(sn) sn.textContent=serial; } else { alert('✗ Failed to save serial number'); } })
//      .catch(e=>{ alert('Network Error: '+e); });
//  }

// // Single device preset (modal)
// async function sendPMSMPresetAll(hp, ev){
//   const motor='MOTOR 1';
//   const btn = ev?.currentTarget;
//   try{
//     const r=await fetch('/sendmotor-broadcast',{
//       method:'POST', headers:{'Content-Type':'application/json'},
//       body: JSON.stringify({motor, hp, target:'online'})
//     });
//     if(!r.ok){ flashButton(btn,'btn-flash-err'); alert('✗ Broadcast failed ('+r.status+')'); return; }
//     const res=await r.json();
//     flashButton(btn,'btn-flash-ok');
//     alert('✓ '+hp+' HP sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices. Now reading…');
//     await refreshAllParams((res && res.affectedIds)?res.affectedIds:[]);
//   }catch(e){
//     flashButton(btn,'btn-flash-err');
//     alert('Network Error: '+e);
//   }
// }


// function retrieveParams(){
//   const id = document.getElementById('settingsSlaveId')?.value;
//   const retrieveBtn = document.querySelector('.retrieve-btn');
//   const sendBtn = document.querySelector('.send-motor-btn');

//   if(retrieveBtn){ retrieveBtn.textContent='READING...'; retrieveBtn.disabled=true; }
//   if(sendBtn){ sendBtn.disabled=true; }

//   fetch('/readparams?id='+id)
//     .then(r=>r.json())
//     .then(data=>{
//       if(data && data.success){
//         document.getElementById('motorHpRead').textContent=data.motorHP||'--';
//         document.getElementById('freqMaxRead').textContent=data.freqMax||'0';
//         document.getElementById('controlTypeRead').textContent=data.controlType||'0';
//         document.getElementById('ratedVoltageRead').textContent=data.ratedVoltage||'0';
//         const fm=document.getElementById('freqmax-'+id);
//         const rv=document.getElementById('ratedvolt-'+id);
//         if(fm) fm.textContent=(data.freqMax||'0')+' Hz';
//         if(rv) rv.textContent=(data.ratedVoltage||'0')+' V';
//         alert('✓ Data retrieved successfully!');
//       }else{
//         alert('Failed: '+((data && (data.error||data.message))||'Unknown'));
//       }
//     })
//     .catch(e=> alert('Network Error: '+e))
//     .finally(()=>{
//       if(retrieveBtn){ retrieveBtn.disabled=false; retrieveBtn.textContent='RETRIEVE FROM DRIVE'; }
//       if(sendBtn){ sendBtn.disabled=false; sendBtn.textContent='SEND MOTOR CONFIG TO DRIVE'; }
//     });
// }

// // preset for all online (main)
// async function sendPMSMPresetAll(hp, ev){
//   const btn = ev?.currentTarget;
//   try{
//     const dataResp = await fetch('/data');
//     const data = await dataResp.json();
//     const onlineSlaves = (data || []).filter(s => s.online);
    
//     let count = 0;
//     for(let s of onlineSlaves){
//       await fetch('/settings?id='+s.id+'&serial=&motor=MOTOR+1&hp='+encodeURIComponent(hp));
//       count++;
//     }
    
//     flashButton(btn,'btn-flash-ok');
//     alert('✓ Motor HP set to '+hp+' HP for '+count+' online devices');
//   }catch(e){
//     flashButton(btn,'btn-flash-err');
//     alert('Network Error: '+e);
//   }
// }


// // Global actions
// async function startAllOnline(){
//   try{
//     const r=await fetch('/start-all-online',{method:'POST'});
//     if(!r.ok){ alert('✗ Start-all failed ('+r.status+')'); return; }
//     const res=await r.json();
//     alert('✓ Start sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
//   }catch(e){ alert('Network Error: '+e); }
// }
// async function stopAllOnline(){
//   try{
//     const r=await fetch('/stop-all-online',{method:'POST'});
//     if(!r.ok){ alert('✗ Stop-all failed ('+r.status+')'); return; }
//     const res=await r.json();
//     alert('✓ Stop sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
//   }catch(e){ alert('Network Error: '+e); }
// }


// async function retrieveAllParamsMain(){
//   try{
//     const d=await fetch('/data').then(r=>r.json());
//     const ids=(d||[]).filter(x=>x.online).map(x=>x.id);
//     if(!ids.length){ alert('No online devices'); return; }
//     alert('Reading parameters from '+ids.length+' devices...');
//     await refreshAllParams(ids);
//     alert('✓ Parameters updated for all online devices');
//   }catch(e){ alert('Network Error: '+e); }
// }

// // ids: array of slave IDs to read
// // maxRetries: how many times to retry failed ones (default 2)
// async function refreshAllParams(ids, maxRetries = 2) {
//   // If ids not given, build from /data (same as before)
//   let targetIds = ids;
//   if (!targetIds || !targetIds.length) {
//     const d = await fetch('/data').then(r => r.json());
//     targetIds = (d || []).filter(x => x.online).map(x => x.id);
//   }

//   let pending = [...targetIds];
//   let attempt = 0;

//   while (pending.length && attempt <= maxRetries) {
//     const currentBatch = [...pending];
//     const failed = [];

//     await Promise.all(currentBatch.map(async id => {
//       try {
//         const data = await fetch('/readparams?id=' + id).then(r => r.json());
//         if (data && data.success) {
//           const fm = document.getElementById('freqmax-' + id);
//           const rv = document.getElementById('ratedvolt-' + id);
//           if (fm) fm.textContent = (data.freqMax || '0') + ' Hz';
//           if (rv) rv.textContent = (data.ratedVoltage || '0') + ' V';
//         } else {
//           failed.push(id); // logical failure => retry
//         }
//       } catch (e) {
//         failed.push(id);   // network/error => retry
//       }
//     }));

//     pending = failed;
//     attempt++;
//   }

//   // If still pending after retries, you can optionally notify:
//   if (pending.length) {
//     alert('Some devices could not provide params even after retry: ' + pending.join(', '));
//   }
// }

// // Serial bulk assign
// async function assignSerialsToOnline(){
//   const startSerial=document.getElementById('g_serialNumber').value;
//   if(!startSerial || startSerial.length<15){ alert('Please complete serial fields'); return; }
//   try{
//     const r=await fetch('/assign-serials-bulk',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({startSerial, policy:'online'})});
//     if(!r.ok){ throw new Error('HTTP '+r.status); }
//     const data=await r.json();
//     if(data && data.map){
//       Object.entries(data.map).forEach(([id,serial])=>{
//         const el=document.getElementById('serial-'+id);
//         if(el) el.textContent=serial;
//       });
//       alert('✓ Serial numbers assigned to '+Object.keys(data.map).length+' devices');
//     }else{ alert('No devices updated'); }
//   }catch(e){ alert('Network Error: '+e); }
// }

// // Periodic data refresh
// function updateData(){
//   fetch('/data').then(r=>r.json()).then(data=>{
//     (data||[]).forEach(s=>{
//       const card=document.getElementById('slave-'+s.id);
//       if(!card)return;
//       const mt=document.getElementById('motortype-'+s.id);
//       const mh=document.getElementById('motorhp-'+s.id);
//       const fm=document.getElementById('freqmax-'+s.id);
//       const rv=document.getElementById('ratedvolt-'+s.id);
//       const sn=document.getElementById('serial-'+s.id);
//       if(mt)mt.textContent=s.motorType||'Not Set';
//       if(mh)mh.textContent=s.motorHP?(s.motorHP+' HP'):'Not Set';
//       if(fm)fm.textContent=(s.freqMax && s.freqMax!=='--')?(s.freqMax+' Hz'):'--';
//       if(rv)rv.textContent=(s.ratedVolt && s.ratedVolt!=='--')?(s.ratedVolt+' V'):'--';
//       if(sn)sn.textContent=s.DriveSerialNumber||'--';

//       if(s.online){
//         card.classList.remove('offline'); card.classList.add('online');
//         card.classList.remove('fault','running');
//         const faultAlert=document.getElementById('faultAlert-'+s.id);
//         const faultCodeEl=document.getElementById('faultCode-'+s.id);
//         const faultNameEl=document.getElementById('faultName-'+s.id);
//         if(s.fault>0){
//           card.classList.add('fault');
//           if(faultCodeEl)faultCodeEl.textContent=s.fault;
//           if(faultNameEl)faultNameEl.textContent=(faultNames[s.fault]||'Unknown');
//           if(!acknowledgedFaults[s.id]&&faultAlert){ faultAlert.classList.add('show'); }
//           prevFaults[s.id]=s.fault;
//         }else{
//           const fa=document.getElementById('faultAlert-'+s.id);
//           if(fa)fa.classList.remove('show');
//           acknowledgedFaults[s.id]=false;
//           if(s.isRunning)card.classList.add('running');
//           prevFaults[s.id]=0;
//         }
//         const f=document.getElementById('freq-'+s.id);
//         const v=document.getElementById('volt-'+s.id);
//         const t=document.getElementById('temp-'+s.id);
//         const c=document.getElementById('curr-'+s.id);
//         const p=document.getElementById('dcpower-'+s.id);
//         const r=document.getElementById('runtime-'+s.id);
//         if(f)f.textContent=s.frequency;
//         if(v)v.textContent=s.voltage;
//         if(t)t.textContent=s.temperature;
//         if(c)c.textContent=s.current;
//         if(p) p.textContent = (typeof s.dcPower !== 'undefined' && s.dcPower !== null) ? (Number(s.dcPower).toFixed(1) + 'kW') : '--';
//         if(r)r.textContent=s.runtime;
//       }else{
//         card.classList.remove('online','fault','running'); card.classList.add('offline');
//       }
//     });
//   });
// }

// // Initialize
// restoreToolbar('tb-serial');
// restoreToolbar('tb-pmsm');
// initGlobalSerial();

// let excludedIds = new Set();

// // Toggle exclude state when clicking near the left badge area
// document.addEventListener('click', (ev) => {
//   const card = ev.target.closest('.slave-card');
//   if (!card) return;

//   const rect = card.getBoundingClientRect();
//   const clickX = ev.clientX - rect.left;

//   // Only treat clicks in the left 50px as "badge click"
//   if (clickX > 50) return;

//   const sid = card.getAttribute('data-slave-id');
//   if (!sid) return;

//   if (excludedIds.has(sid)) {
//     excludedIds.delete(sid);
//     card.classList.remove('excluded');
//   } else {
//     excludedIds.add(sid);
//     card.classList.add('excluded');
//   }
// });

// // Add this ONCE in your <script> after slaveGrid is built
// document.addEventListener('change', function(e) {
//   if (e.target.classList.contains('sheet-exclude')) {
//     const card = e.target.closest('.slave-card');
//     if (e.target.checked) {
//       card.classList.add('excluded');
//     } else {
//       card.classList.remove('excluded');
//     }
//     console.log(' Exclude toggled:', e.target.getAttribute('data-id'), e.target.checked);
//   }
// });


// // Used in sendSheetThenStopAll()
// function getExcludedIds() {
//   return Array.from(excludedIds);
// }

// setInterval(updateData,1000);
// </script>
// </body></html>
// )rawliteral";
//   return html;
// }

// void handleAssignSerialsBulk() {
//   if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
//   String body = server.arg("plain");
//   StaticJsonDocument<512> doc;
//   if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

//   String startSerial = doc["startSerial"] | "";
//   String policy = doc["policy"] | "online";
//   if (startSerial.length() < 14) { server.send(400, "application/json", "{\"success\":false,\"error\":\"serial_too_short\"}"); return; }

//   String prefix = startSerial.substring(0, startSerial.length() - 5);
//   int base = startSerial.substring(startSerial.length() - 5).toInt();

//   DynamicJsonDocument resp(2048);
//   JsonObject map = resp.createNestedObject("map");

//   int i = 0;
//   for (auto &s : slaves) {
//     if (policy == "online") {
//       bool online = (s.rawJson.length() > 0);
//       if (!online) continue;
//     }
//     char buf[6]; snprintf(buf, sizeof(buf), "%05d", base + i);
//     String serial = prefix + String(buf);

//     // Update your state
//     s.serialNumber = serial;
//     s.DriveSerialNumber = serial;

//     map[s.id] = serial;
//     i++;
//   }
//   resp["success"] = true;
//   String out; serializeJson(resp, out);
//   server.send(200, "application/json", out);
// }

// void handleSendMotorBroadcast() {
//   if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
//   String body = server.arg("plain");
//   StaticJsonDocument<512> doc;
//   if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

//   String motor = doc["motor"] | "";
//   String hp    = doc["hp"]    | "";
//   String target= doc["target"]| "online";

//   DynamicJsonDocument resp(2048);
//   JsonArray affected = resp.createNestedArray("affectedIds");

//   for (auto &s : slaves) {
//     if (target == "online") {
//       bool online = (s.rawJson.length() > 0);
//       if (!online) continue;
//     }
//     // Update cached UI state
//     s.motorType = motor;
//     s.motorHP   = hp;

//     // If pushing to slaves over IP/HTTP is required, do it here; otherwise master-only state is enough for UI
//     // Example: if each slave has IP stored as s.ip:
//     if (s.ip.length()) {
//       HTTPClient http;
//       String url = String("http://") + s.ip + "/setmotor?motor=" + urlEncode(motor) + "&hp=" + hp;
//       http.begin(url);
//       http.setTimeout(3000);
//       http.GET(); // ignore response; we'll verify by readback
//       http.end();
//     }
//     affected.add(s.id);
//   }
//   resp["success"] = true;
//   String out; serializeJson(resp, out);
//   server.send(200, "application/json", out);
// }

// // Utility for URL encoding (if not already present)
// String urlEncode(const String &s) {
//   String out;
//   char c;
//   char code0, code1, code2;
//   for (int i = 0; i < (int)s.length(); i++) {
//     c = s.charAt(i);
//     if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += c;
//     else if (c == ' ') out += '+';
//     else {
//       code1 = (c & 0xF) + '0';
//       if ((c & 0xF) > 9) code1 = (c & 0xF) - 10 + 'A';
//       code0 = (c >> 4) + '0';
//       if ((c >> 4) > 9) code0 = (c >> 4) - 10 + 'A';
//       code2 = '\0';
//       out += '%'; out += code0; out += code1;
//     }
//   }
//   return out;
// }

// void handleStartAllOnline() {
//   DynamicJsonDocument resp(1024);
//   JsonArray arr = resp.createNestedArray("affectedIds");
//   for (auto &s : slaves) {
//     bool online = (s.rawJson.length() > 0);
//     if (!online) continue;
//     // Reuse your existing start path:
//     // If slaves accept master’s HTTP command by id:
//     // http://<master-ip>/start?id=<id> is local; for direct-to-slave over IP, use s.ip
//     if (s.ip.length()) {
//       HTTPClient http;
//       String url = String("http://") + s.ip + "/start";
//       http.begin(url);
//       http.setTimeout(1000);
//       http.GET();
//       http.end();
//       arr.add(s.id);
//     } else {
//       // fallback: call internal command by id to your own route
//       // build a synthetic request if you have a helper; otherwise skip
//     }
//   }
//   resp["success"] = true;
//   String out; serializeJson(resp, out);
//   server.send(200, "application/json", out);
// }

// void handleStopAllOnline() {
//   DynamicJsonDocument resp(1024);
//   JsonArray arr = resp.createNestedArray("affectedIds");
//   for (auto &s : slaves) {
//     bool online = (s.rawJson.length() > 0);
//     if (!online) continue;
//     if (s.ip.length()) {
//       HTTPClient http;
//       String url = String("http://") + s.ip + "/stop";
//       http.begin(url);
//       http.setTimeout(1000);
//       http.GET();
//       http.end();
//       arr.add(s.id);
//     }
//   }
//   resp["success"] = true;
//   String out; serializeJson(resp, out);
//   server.send(200, "application/json", out);
// }
// // ========== Build JSON ==========
// String buildDataJSON() {
//   String json = "[";
//   bool first = true;
  
//   for (auto &s : slaves) {
//     if (!first) json += ",";
//     first = false;
    
//     StaticJsonDocument<4096> doc;
//     DeserializationError err = deserializeJson(doc, s.rawJson);
//     bool online = (!err && s.rawJson.length() > 0);
    
//     json += "{\"id\":\"" + s.id + "\",\"online\":" + String(online ? "true" : "false");
    
//     // ALWAYS include motor config (even if offline)
//     json += ",\"motorType\":\"" + getMotorTypeName(s.motorType) + "\"";
//     json += ",\"motorHP\":\"" + s.motorHP + "\"";
//     json += ",\"DriveSerialNumber\":\"" + s.DriveSerialNumber + "\"";
//     json += ",\"freqMax\":\"" + (s.paramsValid ? String(s.freqMax) : "--") + "\"";
//     json += ",\"ratedVolt\":\"" + (s.paramsValid ? String(s.ratedVoltage) : "--") + "\"";
    
//     if (online) {
//       JsonObject d = doc["drive_data"];
//       int motorFreq = (int)d["Motor_Run_Freq"];
//       bool isRunning = (motorFreq > 0);
//       int faultCode = (int)d["fault_state"];
      
//       unsigned long currentRunTime = s.totalRunTime;
//       if (s.wasRunning && s.runStartTime > 0) {
//         currentRunTime += ((millis() / 1000) - s.runStartTime);
//       }
      
//       json += ",\"frequency\":" + String(motorFreq);
//       json += ",\"voltage\":\"" + String((float)d["DC_volts"] / 10.0, 1) + "\"";
//       json += ",\"temperature\":\"" + String((float)d["device_temperature"] / 10.0, 1) + "\"";
//       json += ",\"current\":\"" + String((float)d["motor_current"] / 100.0, 2) + "\"";
//       json += ",\"fault\":" + String(faultCode);
//       json += ",\"faultName\":\"" + getFaultName(faultCode) + "\"";
//       json += ",\"isRunning\":" + String(isRunning ? "true" : "false");
//       json += ",\"runtime\":\"" + formatRunTime(currentRunTime) + "\"";
//       json += ",\"actualHead\":\"" + String((float)d["Actual_Head"] / 10.0, 1) + "\"";
//       json += ",\"actualFlow\":\"" + String((float)d["Actual_Flow"] / 10.0, 1) + "\"";
//       json += ",\"totalRunHours\":" + String((int)d["Total_Run_Hours"]);
//       json += ",\"kwh\":\"" + String((float)d["KWH"] / 10.0, 2) + "\"";
//       json += ",\"totalFlow\":" + String((int)d["Total_Flow"]);
//       json += ",\"pvCurrent\":\"" + String((float)d["PV_Current"] / 100.0, 2) + "\"";
//       json += ",\"softwareVersion\":\"" + String((int)d["Software_version"]) + "\"";
//       json += ",\"motorRPM\":" + String((int)d["Motor_RPM"]);
//       json += ",\"motorVLL\":\"" + String((float)d["motor_vll"] / 10.0, 1) + "\"";
//       json += ",\"currentWPhase\":\"" + String((float)d["motor_current_w_ph"] / 100.0, 2) + "\"";
//       json += ",\"currentVPhase\":\"" + String((float)d["motor_current_v_ph"] / 100.0, 2) + "\"";
//       json += ",\"currentUPhase\":\"" + String((float)d["motor_current_u_ph"] / 100.0, 2) + "\"";
//       json += ",\"driveMode\":" + String((int)d["drive_mode"]);
//       json += ",\"additionalStatus\":" + String((int)d["Additional_status"]);
//       json += ",\"dcPower\":" + String((float)d["DC_power"] / 10.0, 1); // instantaneous DC power (scaled /10)

//     }
    
//     json += "}";
//   }
  
//   json += "]";
//   return json;
// }

// void setup() {
//   Serial.begin(115200);
//   delay(500);

//   initializeSlaves();

//   // FIXED: AP first with MAX 8 CLIENTS (was default 4)
//   WiFi.mode(WIFI_AP_STA);
//   WiFi.softAPConfig(IPAddress(192,168,4,1), IPAddress(192,168,4,1), IPAddress(255,255,255,0));
//   WiFi.softAP(AP_SSID, AP_PASS, 1, 0, 10);  // ← CHANNEL 1, HIDDEN 0, MAX_CLIENTS 8
  
//   Serial.print("AP IP: ");
//   // Serial.println(WiFi.softAPIP());

//   // STA connection
//   WiFi.setHostname("master");
//   WiFi.begin(STA_SSID, STA_PASS);
//   Serial.print("Connecting");
//   unsigned long start = millis();
//   while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
//     delay(300);
//     Serial.print(".");
//   }
//   if (WiFi.status() == WL_CONNECTED) {
//     // Serial.println("\nWiFi OK: " + WiFi.localIP().toString());
//     configTime(0, 0, "pool.ntp.org");
//   }

//   if (MDNS.begin("master")) {
//     MDNS.addService("http", "tcp", 80);
//     // Serial.println("mDNS: http://master.local");
//   } else {
//     // Serial.println("mDNS failed to start");
//     return;
//   }

//   // All your existing routes
//   server.on("/submit", HTTP_POST, handleSubmit);
//   server.on("/", HTTP_GET, []() { server.send(200, "text/html", buildIndexPage()); });
//   server.on("/data", HTTP_GET, []() { server.send(200, "application/json", buildDataJSON()); });
//   server.on("/settings", HTTP_GET, handleSettings);
//   server.on("/sendmotor", HTTP_GET, handleSendMotorConfig);
//   server.on("/readparams", HTTP_GET, handleReadMotorParams);
//   server.on("/start", HTTP_GET, handleStart);
//   server.on("/stop", HTTP_GET, handleStop);
//   server.on("/reset", HTTP_GET, handleReset);
//   server.on("/saveserial", handleSaveSerial); 
//   // server.on("/sendtosheet", handleSendToSheet);
//   server.on("/assign-serials-bulk", HTTP_POST, handleAssignSerialsBulk);
//   server.on("/sendmotor-broadcast", HTTP_POST, handleSendMotorBroadcast);
//   server.on("/start-all-online", HTTP_POST, handleStartAllOnline);
//   server.on("/stop-all-online", HTTP_POST, handleStopAllOnline);
//   // server.on("/sheet-then-stop-all-online", HTTP_POST, handleSheetThenStopAllOnline);
  
//   server.begin();
//   // Serial.println("Server started! Max 8 slave connections.");
// }

// void loop() {
//   server.handleClient();
//   // debugPrintSlots();
// }




// =================================================================================================================

// =======================12/01/2026=======================
#include <dummy.h>
#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <vector>
#include <ESPmDNS.h>

// --------- USER CONFIG ----------
// const char* STA_SSID = "HEXMOTO_OFFICE2G";
// const char* STA_PASS = "Hexmoto*Finance#1";

const char* STA_SSID = "Hexmoto_EXT";
const char* STA_PASS = "HEX@12345678";

const char* AP_SSID  = "MasterAP";                
const char* AP_PASS  = "masterap123";             

// const char* GOOGLE_SHEETS_URL = "";
// const char* GOOGLE_SHEETS_URL = "https://script.google.com/macros/s/AKfycbwGfYebBCZoxZOrvvkVCgrW0WTG1WyFQLjJ8R_h39DHdGdpMt8ykG5gGxN3l92l0NwqBA/exec";

WebServer server(80);

// ---------- SLAVE IDS ----------
const int TOTAL_SLAVES = 5;
// String SLAVE_IDS[] = {"01", "02", "03", "04", "05", "06", "07", "08", "09", "10"};
String SLAVE_IDS[] = {"01", "02", "03", "04", "05"};

// ---------- Fault Names Mapping ----------
String getFaultName(int faultCode) {
  switch(faultCode) {
    case 0: return "NO Fault";
    case 1: return "DC UV Fault";
    case 2: return "DC OV Fault";
    case 3: return "OC in Run";
    case 4: return "Inverse OL";
    case 5: return "Over Temp";
    case 6: return "Output SC";
    case 7: return "Earth Fault";
    case 8: return "Unbalance";
    case 9: return "EXT 1 FLT";
    case 10: return "Phase Fail";
    case 11: return "COMM Fail";
    case 12: return "SURGE PV";
    case 13: return "Drive OFF";
    case 14: return "Motor Stall";
    case 15: return "Over Speed";
    case 16: return "EXT 2 FLT";
    case 17: return "Load DisCntd";
    case 18: return "DRY RUN!";
    case 19: return "WATER Level";
    case 20: return "CONTROL Err";
    case 21: return "DC LOW";
    case 22: return "DC HIGH";
    default: return "Unknown Fault";
  }
}

// ---------- Motor Type Name Mapping ----------
String getMotorTypeName(const String &motorType) {
  if (motorType == "MOTOR 1") return "PMSM";
  if (motorType == "MOTOR 2") return "ACIM";
  if (motorType == "MOTOR 3") return "CHOKE";
  return motorType; // Return as-is if unknown
}

// ---------- Slave Data Structure ----------
struct SlaveData {
  String id;
  String ip;
  String DriveSerialNumber;          // ← Serial number stored here!
  String lastUpdate;
  String rawJson;
  String gs_status;
  unsigned long runStartTime;
  unsigned long totalRunTime;
  bool wasRunning;
  String serialNumber;
  String motorType;
  String motorHP;
  uint16_t freqMax;
  uint16_t controlType;
  uint16_t ratedVoltage;
  bool paramsValid;
};

std::vector<SlaveData> slaves;

// ---------- Initialize All Slaves ----------
void initializeSlaves() {
  for (int i = 0; i < TOTAL_SLAVES; i++) {
    SlaveData s;
    s.id = SLAVE_IDS[i];
    s.ip = "";
    s.lastUpdate = "";
    s.rawJson = "";
    s.gs_status = "N/A";
    s.runStartTime = 0;
    s.totalRunTime = 0;
    s.wasRunning = false;
    s.serialNumber = "";
    s.DriveSerialNumber ="";
    s.motorType = "MOTOR 1";
    s.motorHP = "1";
    s.freqMax = 0;
    s.controlType = 0;
    s.ratedVoltage = 0;
    s.paramsValid = false;
    slaves.push_back(s);
  }
  // Serial.println("Initialized " + String(TOTAL_SLAVES) + " slave placeholders");
}


// ---------- Find or Create Slave ----------
SlaveData* findOrCreateSlave(const String &id, const String &ip = "") {
  for (auto &s : slaves) {
    if (s.id == id) {
      if (ip.length() > 0) s.ip = ip;
      return &s;
    }
  }
  // Serial.println("WARNING: Slave ID '" + id + "' not found in predefined list!");
  return nullptr;
}


// ---------- Time Utility ----------
String nowISO() {
  time_t t = time(nullptr);
  struct tm *tm = localtime(&t);
  char buf[64];
  if (tm) strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
  else strcpy(buf, "unknown");
  return String(buf);
}

// ---------- Format Run Time (MM:SS) ----------
String formatRunTime(unsigned long seconds) {
  unsigned long minutes = seconds / 60;
  unsigned long secs = seconds % 60;
  char buf[8];
  sprintf(buf, "%02lu:%02lu", minutes, secs);
  return String(buf);
}

// ---------- Flatten JSON ----------
String flattenJSON(const String &input) {
  StaticJsonDocument<2048> inDoc;
  DeserializationError err = deserializeJson(inDoc, input);
  if (err) return input;

  StaticJsonDocument<2048> flat;
  for (JsonPair kv : inDoc.as<JsonObject>()) {
    if (String(kv.key().c_str()) != "drive_data") {
      flat[kv.key()] = kv.value();
    }
  }

  if (inDoc.containsKey("drive_data")) {
    JsonObject data = inDoc["drive_data"].as<JsonObject>();
    for (JsonPair kv : data) {
      flat[kv.key()] = kv.value();
    }
  }

  String output;
  serializeJson(flat, output);
  return output;
}


void handleSaveSerial() {
  if (!server.hasArg("id") || !server.hasArg("serial")) {
    // Serial.println("✗ Missing parameters");
    server.send(400, "text/plain", "Missing parameters");
    return;
  }
  
  String sid = server.arg("id");
  String serial = server.arg("serial");
  
  // Store in master
  bool found = false;
  for (auto &s : slaves) {
    if (s.id == sid) {
      s.serialNumber = serial;
      s.DriveSerialNumber = serial;
      // Serial.println("Assined Serial number is : " + s.DriveSerialNumber);
      // Serial.println("✓ Serial number saved successfully in master");
      // Serial.println("=============================");
      found = true;
      break;
    }
  }
  
  if (!found) {
    // Serial.println("✗ Slave not found in list");
    // Serial.println("=============================");
    server.send(404, "text/plain", "Slave not found");
    return;
  }
  
  server.send(200, "text/plain", "Serial number saved");
}

// ---------- Handle POST from Slave ----------
void handleSubmit() {
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
    return;
  }

  String body = server.arg("plain");
  if (body.isEmpty()) {
    server.send(400, "text/plain", "Empty body");
    return;
  }

  Serial.println("\n=== HANDLE SUBMIT ===");
  Serial.print("Body: ");
  Serial.println(body);

  // Bigger doc to avoid overflow when many fields
  StaticJsonDocument<4096> doc;
  DeserializationError err = deserializeJson(doc, body);

  String sid;

  if (!err && doc.containsKey("slave_id")) {
    sid = String((const char*)doc["slave_id"]);

    Serial.print("Raw slave_id: ");
    Serial.println(sid);

    // Normalize forms like "slave-1" or "1" to "01"
    if (sid.startsWith("slave-")) {
      String numPart = sid.substring(6);
      int num = numPart.toInt();
      sid = (num < 10) ? "0" + String(num) : String(num);
    } else if (sid.length() == 1 && sid.charAt(0) >= '1' && sid.charAt(0) <= '9') {
      sid = "0" + sid;
    }
  } else {
    if (err) {
      Serial.print("JSON ERROR in handleSubmit: ");
      Serial.println(err.c_str());
    }
    sid = server.client().remoteIP().toString();
  }

  Serial.print("Normalized SID: ");
  Serial.println(sid);

  String slaveIP = server.client().remoteIP().toString();
  SlaveData* rec = findOrCreateSlave(sid, slaveIP);

  if (!rec) {
    Serial.println("WARNING: Slave ID not found in predefined list!");
  }

  if (rec) {
    rec->lastUpdate = nowISO();
    rec->rawJson = body;

    Serial.print("Slot ");
    Serial.print(rec->id);
    Serial.print(" rawJson len = ");
    Serial.println(rec->rawJson.length());

    if (!err) {
      JsonObject d = doc["drive_data"];
      int motorFreq = (int)d["Motor_Run_Freq"];
      bool isRunning = (motorFreq > 0);

      unsigned long now = millis() / 1000;

      if (isRunning && !rec->wasRunning) {
        rec->runStartTime = now;
        rec->wasRunning = true;
      } else if (!isRunning && rec->wasRunning) {
        if (rec->runStartTime > 0) {
          rec->totalRunTime += (now - rec->runStartTime);
        }
        rec->wasRunning = false;
        rec->runStartTime = 0;
      }
    }

    Serial.println("✓ Updated slave " + sid);
  }

  // No per-submit Google Sheets call here; sheet logging is done elsewhere.
  String gsStatus = "NOT SENT";
  if (rec) rec->gs_status = gsStatus;

  StaticJsonDocument<256> resp;
  resp["status"] = "received";
  resp["slave"] = sid;
  String respStr;
  serializeJson(resp, respStr);
  server.send(200, "application/json", respStr);
}


// ---------- Handle Settings Update ----------
void handleSettings() {
  if (!server.hasArg("id") || !server.hasArg("serial") || !server.hasArg("motor") || !server.hasArg("hp")) {
    server.send(400, "text/plain", "Missing parameters");
    return;
  }
  
  String sid = server.arg("id");
  String serial = server.arg("serial");
  String motor = server.arg("motor");
  String hp = server.arg("hp");
  
  for (auto &s : slaves) {
    if (s.id == sid) {
      s.serialNumber = serial;
      s.motorType = motor;
      s.motorHP = hp;
      // Serial.println("Settings updated for " + sid);
      server.send(200, "text/plain", "OK");
      return;
    }
  }
  server.send(404, "text/plain", "Not found");
}

void handleSendMotorConfig() {
  if (!server.hasArg("id") || !server.hasArg("motor") || !server.hasArg("hp")) {
    server.send(400, "text/plain", "Missing parameters");
    return;
  }
  
  String sid = server.arg("id");
  String motor = server.arg("motor");
  String hp = server.arg("hp");
  
  // Serial.println("\n=== Send Motor Config ===");
  // Serial.println("Slave ID: " + sid);
  
  String slaveIP = "";
  for (auto &s : slaves) {
    if (s.id == sid && s.ip.length() > 0) {
      slaveIP = s.ip;
      s.motorType = motor;
      s.motorHP = hp;
      Serial.println("Found slave IP: " + slaveIP);
      break;
    }
  }
  
  if (slaveIP.length() == 0) {
    Serial.println("ERROR: Slave not found or offline");
    server.send(404, "text/plain", "Slave offline or not found");
    return;
  }
  
  HTTPClient http;
  String url = "http://" + slaveIP + "/setmotor?motor=" + encodeURIComponent(motor) + "&hp=" + hp;
  // Serial.println("Sending to: " + url);
  
  http.begin(url);
  http.setTimeout(5000);
  
  // Serial.println("Waiting for response...");
  int code = http.GET();
  // Serial.println("HTTP Code: " + String(code));
  
  String response = "";
  if (code > 0) {
    response = http.getString();
    // Serial.println("Response: " + response);
  } else {
    // Serial.println("HTTP Error: " + http.errorToString(code));
    return;
  }
  
  http.end();
  
  if (code == 200) {
    server.send(200, "text/plain", "response");
  } else {
    server.send(500, "text/plain", "Failed: HTTP " + String(code) + " - " + http.errorToString(code));
  }
}


// Helper function to URL encode
String encodeURIComponent(String str) {
  String encoded = "";
  char c;
  for (int i = 0; i < str.length(); i++) {
    c = str.charAt(i);
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
      encoded += c;
    } else if (c == ' ') {
      encoded += "%20";
    } else {
      char buf[4];
      sprintf(buf, "%%%02X", c);
      encoded += buf;
    }
  }
  return encoded;
}

// ---------- Handle Read Motor Params from Slave ----------
void handleReadMotorParams() {
  if (!server.hasArg("id")) {
    server.send(400, "application/json", "{\"error\":\"Missing id\"}");
    return;
  }
  
  String sid = server.arg("id");
  
  String slaveIP = "";
  SlaveData* slaveData = nullptr;
  
  for (auto &s : slaves) {
    if (s.id == sid && s.ip.length() > 0) {
      slaveIP = s.ip;
      slaveData = &s;
      break;
    }
  }
  
  if (slaveIP.length() == 0) {
    server.send(404, "application/json", "{\"error\":\"Slave offline\"}");
    return;
  }
  
  HTTPClient http;
  String url = "http://" + slaveIP + "/getparams";
  // Serial.println("Reading motor params from: " + url);
  http.begin(url);
  // http.setTimeout(3000);
  http.setTimeout(3000);
  int code = http.GET();
  String response = http.getString();
  http.end();
  
  // Serial.println("Response code: " + String(code));
  // Serial.println("Response body: " + response);
  
  if (code == 200 && slaveData) {
    // Parse and store the parameters
    StaticJsonDocument<1024> doc;
    DeserializationError err = deserializeJson(doc, response);
    
    if (!err && doc.containsKey("success") && doc["success"]) {
      slaveData->freqMax = doc["freqMax"] | 0;
      slaveData->controlType = doc["controlType"] | 0;
      slaveData->ratedVoltage = doc["ratedVoltage"] | 0;
      slaveData->paramsValid = true;
      

    } else {
      // Serial.println("✗ Failed to parse JSON or success=false");
      return;
    }
    
    server.send(200, "application/json", response);
  } else {
    // Serial.println("✗ HTTP request failed");
    server.send(500, "application/json", "{\"error\":\"Failed to read\"}");
  }
}


// ---------- Send Command to Slave ----------
void handleCommand(const String &cmd) {
  if (!server.hasArg("id")) {
    server.send(400, "text/plain", "Missing ID");
    return;
  }
  String sid = server.arg("id");

  for (auto &s : slaves) {
    if (s.id == sid && s.ip.length() > 0) {
      HTTPClient http;
      String url = "http://" + s.ip + "/" + cmd;
      http.begin(url);
      int code = http.GET();
      http.end();
      server.send(200, "text/plain", "OK");
      return;
    }
  }
  server.send(404, "text/plain", "Not found");
}

// void handleTrigger() { handleCommand("trigger"); }
void handleStart()   { handleCommand("start"); }
void handleStop()    { handleCommand("stop"); }

void handleReset() {
  if (!server.hasArg("id")) {
    server.send(400, "text/plain", "Missing id");
    return;
  }

  String sid = server.arg("id");

  // Find slave and reset runtime
  bool found = false;
  for (auto &s : slaves) {
    if (s.id == sid) {
      // Reset runtime counters
      s.totalRunTime = 0;
      s.runStartTime = 0;
      s.wasRunning = false;
      // Serial.println("✓ Runtime reset to 00:00 for slave " + sid);
      found = true;
      break;
    }
  }

  if (found) {
    server.send(200, "text/plain", "Runtime reset");
  } else {
    // Serial.println("✗ Slave not found");
    server.send(404, "text/plain", "Slave not found");
  }
  
}

// :root{
//   --panel-bg:#7fa9b8; --display-bg:#000080; --led-color:#ffff00; --led-glow:#ff4400;
//   --label-bg:rgba(255,255,255,0.85); --label-text:#000080; --card-bg:#a8c5d1;
//   --border-metal:#2c3e50; --fault-color:#ff0000
// }

String buildIndexPage() {
  String html = "<!doctype html><html><head><meta charset='utf-8'><title>ESP32 Master</title>";
  html += R"rawliteral(
<style>
@import url('https://fonts.googleapis.com/css2?family=Rajdhani:wght@500;700&display=swap');

:root{
  --border-metal:#2c3e50; --fault-color:#ff0000
}

body{font-family:'Segoe UI',Arial,sans-serif;background:linear-gradient(135deg,#051f3b 0%,#7fa9b8 100%);margin:0;padding:20px;display:flex;flex-direction:column;align-items:center;min-height:100vh}
.panel{width:95%;max-width:1400px}
h1{text-align:center;color:#1a3a4a;text-shadow:2px 2px 4px rgba(255, 255, 255, 0.2);font-size:28px;margin-bottom:12px}

/* Collapsible toolbars */
.toolbar-wrap{
  width:100%; box-sizing:border-box; margin:8px 0 12px 0;
  border:3px solid #06c; border-radius:12px; overflow:hidden;
  background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);
  box-shadow:0 6px 22px rgba(0,102,204,0.18)
}
.toolbar-head{ display:flex; align-items:center; justify-content:space-between; padding:8px 12px; background:#e9f2ff; border-bottom:1px solid #cfe3ff }
.toolbar-toggle{
  background:#06c; color:#fff; border:none; border-radius:6px;
  font-size:12px; font-weight:800; cursor:pointer; padding:6px 10px
}
.toolbar-body{ padding:12px 14px }
.toolbar-body.hidden{ display:none }

/* Toolbar content elements */
.toolbar-row{display:flex;gap:10px;flex-wrap:wrap;align-items:flex-end}
.tfield{display:flex;flex-direction:column;gap:4px}
.tlabel{font-size:13px;font-weight:900;color:#495057;text-transform:uppercase;letter-spacing: 0.06em;}
.tselect,.tinput{padding:6px 8px;border:2px solid #ced4da;border-radius:6px;font-size:13px;min-width:100px}
.tgenerated{
  background:#e9ecef; font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif;font-size:26px;font-weight:900;color:#06c;
  letter-spacing:2px;text-align:center;border:2px solid #ced4da;border-radius:8px;padding:8px 10px;min-width:260px
}
.tbtn{padding: 8px 12px;border:none;border-radius:8px;font-size:12px;font-weight:900;color:#fff;cursor:pointer;letter-spacing: 0.04em}
.tbtn-assign{background:#28a745}
.tbtn-motor{background:#ff8c00}

/* Local sheet buttons styling */
.tbtn[onclick*="appendToLocalSheet"] { background: #28a745 !important; }
.tbtn[onclick*="downloadCurrentLog"] { background: #17a2b8 !important; }
.tbtn[onclick*="clearLog"] { background: #6c757d !important; font-size: 11px; }

/* Grid and Cards */
.grid{display:block;padding:8px 10px}
.slave-card{
  position:relative;width:100%;margin:14px 0;border:2px solid var(--border-metal);border-radius:8px;
  background:linear-gradient(180deg, rgba(168,197,209,0.55) 0%, rgba(168,197,209,0.35) 100%);
  padding:18px 18px 18px 82px; box-sizing:border-box;
  box-shadow: inset 0 1px 0 rgba(255,255,255,0.35), 0 2px 8px rgba(0,0,0,0.08)
}
.slave-card::before{
  content: attr(data-slave-id); position:absolute; left:18px; top:14px;
  width:36px;height:20px;border:2px solid var(--border-metal);border-radius:4px;
  display:flex;align-items:center;justify-content:center;font-weight:700;font-size:11px;color:#1a3a4a;background:#fff
}

/* When excluded, show wrong mark instead of ID */
.slave-card.excluded::before {
  content: "✖";          /* or "X" or "❌" */
  background: #ffdddd;
  color: #a22;
}
.row-inner{border:2px solid var(--border-metal); border-radius:10px;background:#eaf3ff; padding:10px 12px;box-shadow: inset 0 1px 0 rgba(255,255,255,0.6)}

/* Single-line metrics */
.meter-strip{
  background:linear-gradient(180deg,#000080 0%, #001b8a 100%);
  border:2px solid var(--border-metal); border-radius:10px;
  padding:6px 8px; display:flex; align-items:center; gap:8px; flex-wrap:nowrap; justify-content:space-between;
  box-shadow: inset 0 0 12px rgba(0,0,0,0.45); margin-bottom:10px
}
.meter-pill{
  background:linear-gradient(180deg,#0013c0 0%, #00108f 100%);
  border:2px solid var(--border-metal); border-radius:8px;
  padding:6px 8px; flex: 1 1 0; min-width: 0; max-width: 20%; color:#fff;
  display:flex; flex-direction:column; align-items:center; box-shadow: inset 0 0 10px rgba(0,0,0,0.35)
}
.pill-title{ font-size:10px; font-weight:900; text-transform:uppercase; letter-spacing:0.5px }
.pill-row{ display:flex; gap:4px; align-items:baseline; margin-top:1px }
.pill-val{
  font-family: 'Rajdhani', system-ui, -apple-system, BlinkMacSystemFont, sans-serif; font-size:26px; font-weight:700; color:var(--led-color); letter-spacing: 0.04em; line-height: 1;
  text-shadow:none, 0 0 1px #fff3
}
.pill-unit{ font-size:16px; font-weight:900; opacity:0.9 }

/* Info + buttons */
.row-info{ display:grid; grid-template-columns:1.2fr 1fr; gap:14px; align-items:start }
.info-grid{ display:grid; grid-template-columns:1fr 1fr; gap:8px }

/* Compact inline meta row */
.info-inline{
  background:rgba(255,255,255,0.6);
  border:1px solid #b8c6d0;
  border-radius:6px;
  padding:6px 8px;
  display:flex;
  align-items:center;
  gap:10px;
  font-size:12px;
  font-weight:700;
  color:#1a3a4a;
}
.info-inline .meta{ display:flex; align-items:baseline; gap:6px; white-space:nowrap }
.info-inline .sep{ opacity:0.6 }
/* Small DC-power badge shown beside the serial inside the info-inline box */
.serial-dcpower{ background: #eaf3ff; border:1px solid #b8c6d0; color:#056; font-weight:900; border-radius:6px; padding:4px 8px; margin-left:6px; font-size:12px }

/* Micro buttons */
.micro-buttons{ display:flex; gap:8px; flex-wrap:wrap; justify-content:flex-end }
.micro{
  padding:6px 10px; font-size:11px; font-weight:900; border-radius:6px; border:2px solid var(--border-metal);
  color:#fff; cursor:pointer; box-shadow: inset 0 1px 0 rgba(255,255,255,0.25), 0 2px 6px rgba(0,0,0,0.15)
}
.micro-start{ background:#28a745 } .micro-stop{ background:#ff8c00 } .micro-reset{ background:#06c } .micro-settings{ background:#6c757d }
.micro:hover{ transform:translateY(-1px) } .micro:active{ transform:translateY(1px) }

/* Overlays, toasts, state */
.fault-overlay,.stop-overlay{
  position:absolute; z-index:110; left:0; right:0; top:0; bottom:0; border-radius:10px;   padding:12px; border-radius:10px;
  display:none;
  overflow:auto;           /* scroll if content is taller than card */
}
.fault-overlay{ background:linear-gradient(135deg,#ff5555 0%,#ff0000 100%); border:3px solid #8b0000; display:none; overflow:auto; box-shadow:0 8px 25px rgba(255,0,0,0.6) }
.fault-overlay.show{display:flex;flex-direction:column;align-items:center;justify-content:center}
.fault-header{text-align:center;margin-bottom:10px} .fault-icon{font-size:40px;margin-bottom:8px}
.fault-title{font-size:18px;font-weight:bold;color:#fff;text-transform:uppercase;text-shadow:2px 2px 4px rgba(0,0,0,0.3)}
.fault-details{background:rgba(255,255,255,0.95);border-radius:8px;padding:12px;margin:10px 0;width:100%;max-width:520px}
.fault-info{display:flex;justify-content:space-between;margin:8px 0;font-size:14px}
.fault-label{font-weight:bold;color:#333} .fault-value{color:#f00;font-weight:900;font-size:16px}
.fault-ack-btn{width:100%;max-width:520px;padding:10px;background:#fff;color:#f00;border:3px solid #f00;border-radius:8px;font-weight:bold;font-size:14px;cursor:pointer;margin-top:10px;text-transform:uppercase}

.stop-overlay{ background:rgba(0,0,0,0.55); backdrop-filter:blur(2px); border:2px solid #ff8c00; display:none; align-items:center; justify-content:center }
.stop-overlay.show{ display:flex }
.stop-overlay-content{
  background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%); border:4px solid #ff8c00; border-radius:12px;
  padding:14px; width:100%; max-width:520px; box-shadow:0 10px 40px rgba(255,140,0,0.35)
}
.stop-overlay-title{ text-align:center; font-size:18px; font-weight:900; color:#ff8c00; margin-bottom:8px; text-transform:uppercase }
.stop-overlay-message{ text-align:center; font-size:13px; color:#333; margin-bottom:12px }
.stop-overlay-buttons{ display:flex; flex-direction:column; gap:8px }
.stop-overlay-btn{ width:100%; padding:10px; border:none; border-radius:8px; font-size:13px; font-weight:bold; cursor:pointer; text-transform:uppercase }
.stop-overlay-btn-sheet{ background:#28a745; color:#fff } .stop-overlay-btn-stop{ background:#ff8c00; color:#fff } .stop-overlay-btn-cancel{ background:#6c757d; color:#fff }

.inline-toast{
  position:absolute; z-index:120; left:90px; right:26px; top:8px;
  padding:8px 10px; border-radius:8px; display:none; text-align:center;
  border:2px solid transparent; font-weight:700; font-size:12px
}
.toast-info{background:#d1ecf1;color:#0c5460;border-color:#bee5eb}
.toast-ok{background:#d4edda;color:#155724;border-color:#c3e6cb}
.toast-warn{background:#fff3cd;color:#856404;border-color:#ffeeba}
.toast-error{background:#f8d7da;color:#721c24;border-color:#f5c6cb}

.slave-card.online{ border-color:#ffcc00 } .slave-card.running{ border-color:#0c4 } .slave-card.offline{ border-color:#c44 }
.offline-msg{ text-align:center; font-weight:bold; color:#900; font-size:16px; padding:12px; background:rgba(255,200,200,0.5); border-radius:8px }

/* Settings modal (unchanged structure) */
.settings-modal{display:none;position:fixed;z-index:2000;left:0;top:0;width:100%;height:100%;background:rgba(0,0,0,0.7);animation:fadeIn 0.3s;overflow-y:auto}
.settings-modal.show{display:flex;align-items:center;justify-content:center}
@keyframes fadeIn{from{opacity:0}to{opacity:1}}
.settings-content{background:linear-gradient(135deg,#fff 0%,#f5f5f5 100%);border:4px solid #06c;border-radius:15px;padding:30px;max-width:600px;width:90%;max-height:90vh;overflow-y:auto;box-shadow:0 10px 50px rgba(0,102,204,0.5)}
.settings-header{text-align:center;margin-bottom:20px}
.settings-title{font-size:28px;font-weight:900;color:#06c;margin:6px 0;text-transform:uppercase}
.settings-subtitle{font-size:18px;font-weight:700;color:#333;margin-bottom:6px}
.form-group{margin-bottom:20px}
.form-row{display:flex;gap:15px;margin-bottom:20px}
.form-group-half{flex:1}
.form-input,.form-select{width:100%;padding:10px;border:2px solid #ccc;border-radius:6px;font-size:14px;box-sizing:border-box}
.serial-builder{background:#f8f9fa;border:2px solid #dee2e6;border-radius:8px;padding:15px;margin:10px 0}
.serial-row{display:flex;gap:10px;margin-bottom:10px}
.serial-field{flex:1;display:flex;flex-direction:column}
.serial-sublabel{font-size:11px;font-weight:bold;color:#495057;margin-bottom:4px;text-transform:uppercase}
.form-select-sm,.form-input-sm{width:100%;padding:6px;border:1px solid #ced4da;border-radius:4px;font-size:13px}
.save-serial-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
.send-motor-btn{width:100%;padding:12px;background:#ff8c00;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;margin:20px 0}
.retrieve-btn{width:100%;padding:12px;background:#28a745;color:#fff;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer}
.params-display-box{display:flex;align-items:center;justify-content:space-between;background:linear-gradient(135deg,#f8f9fa 0%, #e9ecef 100%);border:2px solid #06c;border-radius:10px;padding:15px 20px;margin:15px 0;box-shadow:0 4px 12px rgba(0, 102, 204, 0.15)}
.param-item{display:flex;align-items:baseline;gap:6px;flex:1;justify-content:center}
.param-label{font-size:12px;font-weight:bold;color:#495057;text-transform:uppercase}
.param-value{font-family:'Orbitron', monospace;font-size:22px;font-weight:900;color:#06c;min-width:50px;text-align:center}
.param-unit{font-size:14px;font-weight:bold;color:#6c757d}
.param-separator{font-size:24px;color:#dee2e6;font-weight:300;padding:0 10px}
.settings-buttons{display:flex;gap:10px;margin-top:10px}
.settings-btn{flex:1;padding:12px;border:none;border-radius:6px;font-size:14px;font-weight:bold;cursor:pointer;background:#6c757d;color:#fff}


/* Base transition for smooth color changes */
.tbtn, .micro, .stop-overlay-btn, .save-serial-btn, .send-motor-btn, .retrieve-btn{
  transition: background-color 160ms ease, transform 80ms ease, box-shadow 160ms ease;
}

/* Hover and active (press) feedback */
.tbtn:hover, .micro:hover, .stop-overlay-btn:hover, .save-serial-btn:hover, .send-motor-btn:hover, .retrieve-btn:hover{
  filter: brightness(1.25);
  box-shadow: 0 2px 8px rgba(0,0,0,0.18);
}
.tbtn:active, .micro:active, .stop-overlay-btn:active, .save-serial-btn:active, .send-motor-btn:active, .retrieve-btn:active{
  transform: translateY(1px);
  filter: brightness(0.95);
}

/* Disabled state clarity */
.tbtn:disabled, .micro:disabled, .stop-overlay-btn:disabled, .save-serial-btn:disabled, .send-motor-btn:disabled, .retrieve-btn:disabled{
  opacity: 0.55;
  cursor: not-allowed;
  box-shadow: none;
}

// .transformer-serial-bar {
//   margin-top: 4px;
// }

// .transformer-serial {
//   width: 170px;
//   font-size: 13px;
//   padding: 6px 10px;
//   border-radius: 999px;
//   border: 2px solid rgba(255,255,255,0.9);
//   background: rgba(255,255,255,0.15);
//   color: #013a63;
//   outline: none;
//   box-shadow: 0 2px 4px rgba(0,0,0,0.25);
//   transition: border-color 120ms ease, box-shadow 120ms ease, background 120ms ease;
// }

.transformer-serial::placeholder {
  color: rgba(1,42,74,0.65);
  font-style: italic;
}

.transformer-serial:focus {
  border-color: #06c;
  background: rgba(255,255,255,0.9);
  box-shadow: 0 0 0 2px rgba(0,102,204,0.25);
}


/* One-second flash utility colors */
.btn-flash-ok{ background-color:#28a745 !important; }   /* green flash */ 
.btn-flash-warn{ background-color:#ff8c00 !important; } /* orange flash */
.btn-flash-err{ background-color:#dc3545 !important; }  /* red flash */


/* Responsive */
@media (max-width:1100px){ .pill-val{ font-size:15px } }
@media (max-width:980px){
  .meter-strip{ gap:6px; padding:6px }
  .pill-title{ font-size:9px }
  .pill-val{ font-size:14px }
  .pill-unit{ font-size:14px }
  .row-info{ grid-template-columns:1fr; gap:10px }
  .micro-buttons{ justify-content:flex-start }
}
/* Optional compact view */
.compact .toolbar-wrap{ display:none }
.compact .info-inline{ display:none }
</style>
</head><body>
<div class='panel'>
  <div class="viewbar">
    <label><input type="checkbox" id="compactToggle" onchange="document.body.classList.toggle('compact', this.checked)"> Compact view</label>
  </div>

  <!-- Collapsible Serial Number Builder -->
  <div class="toolbar-wrap" id="tb-serial">
    <div class="toolbar-head">
      <button class="toolbar-toggle" onclick="toggleToolbar('tb-serial')">Hide/Show</button>
    </div>
    <div class="toolbar-body" id="tb-serial-body">
      <div class="toolbar-row">
        <div class="tfield"><label class="tlabel">Prefix</label>
          <select id="g_serialPrefix" class="tselect" onchange="updateGlobalSerialField()">
            <option value="300">300</option><option value="301">301</option><option value="302">302</option><option value="303">303</option><option value="304">304</option><option value="305">305</option><option value="306">306</option><option value="307">307</option><option value="308">308</option><option value="309">309</option><option value="310">310</option><option value="311">311</option><option value="312">312</option><option value="313">313</option><option value="314">314</option><option value="315">315</option><option value="316">316</option><option value="317">317</option><option value="318">318</option><option value="319">319</option><option value="320">320</option><option value="321">321</option><option value="322">322</option><option value="323">323</option><option value="324">324</option><option value="325">325</option><option value="326">326</option><option value="327">327</option><option value="328">328</option><option value="329">329</option><option value="330">330</option>
          </select>
        </div>
        <div class="tfield"><label class="tlabel">User Serial (6 digits)</label>
          <input id="g_serialUserInput" class="tinput" maxlength="6" placeholder="000001" oninput="updateGlobalSerialField()">
        </div>
        <div class="tfield" style="flex:1;min-width:260px">
          <label class="tlabel">Generated Serial</label>
          <input id="g_serialNumber" class="tgenerated" readonly>
        </div>
        <button class="tbtn tbtn-assign" onclick="assignSerialsToOnline()">Assign to all online</button>
        <button class="tbtn tbtn-assign" onclick="appendToLocalSheet()">Append to Local Sheet</button>
        <button class="tbtn" onclick="downloadCurrentLog()" style="background:#17a2b8">Download Log</button>
        <button class="tbtn" onclick="clearLog()">✖ Clear Local Log</button>
      </div>
    </div>
  </div>

  <!-- Collapsible Presets and Global Actions -->
  <div class="toolbar-wrap" id="tb-pmsm">
    <div class="toolbar-head">
      <button class="toolbar-toggle" onclick="toggleToolbar('tb-pmsm')">Hide/Show</button>
    </div>
    <div class="toolbar-body" id="tb-pmsm-body">
      <div class="toolbar-row" style="gap:8px">
        <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('1', event)"> 1HP</button>
        <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('3', event)"> 3HP</button>
        <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('5', event)"> 5HP</button>
        <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('7.5', event)"> 7.5HP</button>
        <button class="tbtn tbtn-motor" onclick="sendPMSMPresetAll('10', event)"> 10HP</button>

        <button class="tbtn tbtn-assign" onclick="startAllOnline()">Start all online</button>
        <button class="tbtn tbtn-assign" onclick="stopAllOnline()">Stop all online</button>
        <!-- <button class="tbtn tbtn-assign" onclick="sendSheetThenStopAll()">Send to sheet + Stop all</button> -->
        <button class="tbtn tbtn-assign" onclick="retrieveAllParamsMain()">Retrieve all</button>
      </div>
    </div>
  </div>

  <div class='grid' id='slaveGrid'>
)rawliteral";

  // Build device cards
  for (auto &s : slaves) {
    StaticJsonDocument<2048> doc;
    DeserializationError err = deserializeJson(doc, s.rawJson);
    bool online = (!err && s.rawJson.length() > 0);

    int faultState = 0;
    bool isRunning = false;
    if (online) {
      JsonObject d = doc["drive_data"];
      faultState = (int)d["fault_state"];
      isRunning = ((int)d["Motor_Run_Freq"] > 0);
    }

    unsigned long currentRunTime = s.totalRunTime;
    if (s.wasRunning && s.runStartTime > 0) {
      currentRunTime += ((millis() / 1000) - s.runStartTime);
    }
    String runtimeStr = formatRunTime(currentRunTime);

    String cardClass = "slave-card";
    if (online) {
      cardClass += " online";
      if (faultState > 0) cardClass += " fault";
      else if (isRunning) cardClass += " running";
    } else {
      cardClass += " offline";
    }

    html += "<div class='" + cardClass + "' id='slave-" + s.id + "' data-fault-code='" + String(faultState) + "' data-slave-id='" + s.id + "'>";

    // Fault overlay
    String faultClass = "fault-overlay";
    if (faultState > 0) faultClass += " show";
    html += "<div class='" + faultClass + "' id='faultAlert-" + s.id + "'>";
    html += "  <div class='fault-details'>";
    html += "    <div class='fault-info'><span class='fault-label'>Name:</span><span class='fault-value' id='faultName-" + s.id + "'>" + getFaultName(faultState) + "</span></div>";
    html += "  </div>";
    html += "  <button class='fault-ack-btn' onclick=\"acknowledgeFault('" + s.id + "')\">ACKNOWLEDGE</button>";
    html += "</div>";

    // // Stop overlay
    // html += "<div class='stop-overlay' id='stopOverlay-" + s.id + "'>";
    // html += "  <div class='stop-overlay-content'>";
    // html += "    <div class='stop-overlay-buttons'>";
    // // html += "      <button class='stop-overlay-btn stop-overlay-btn-sheet' onclick=\"sendToSheetAndStop('" + s.id + "')\">SEND TO SHEET & STOP</button>";
    // html += "      <button class='stop-overlay-btn stop-overlay-btn-stop' onclick=\"instantStop('" + s.id + "')\">STOP IMMEDIATELY</button>";
    // html += "      <button class='stop-overlay-btn stop-overlay-btn-cancel' onclick=\"closeStopOverlay('" + s.id + "')\">CANCEL</button>";
    // html += "    </div>";
    // html += "  </div>";
    // html += "</div>";

    html += "<div class='inline-toast' id='toast-" + s.id + "'></div>";

    // Inner panel
    html += "<div class='row-inner'>";
    html += "<div class='meter-strip'>";

    if (online) {
      JsonObject d = doc["drive_data"];
      html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='volt-" + s.id + "'>" + String((float)d["DC_volts"] / 10.0, 1) + "</div><div class='pill-unit'>V</div></div></div>";
      html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='freq-" + s.id + "'>" + String((int)d["Motor_Run_Freq"]) + "</div><div class='pill-unit'>Hz</div></div></div>";
      html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='curr-" + s.id + "'>" + String((float)d["motor_current"] / 100.0, 2) + "</div><div class='pill-unit'>A</div></div></div>";
      html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val' id='temp-" + s.id + "'>" + String((float)d["device_temperature"] / 10.0, 1) + "</div><div class='pill-unit'>°C</div></div></div>";
      html += "  <div class='meter-pill'><div class='pill-row'><div class='pill-val runtime-digits' id='runtime-" + s.id + "'>" + runtimeStr + "</div><div class='pill-unit'></div></div></div>";
    } else {
      html += "  <div class='meter-pill'><div class='pill-title'>OFFLINE</div><div class='pill-row'><div class='pill-val'>--</div></div></div>";
    }

    html += "</div>"; // meter-strip

    html += "  <div class='row-info'>";
    html += "    <div class='info-grid'>";

    // Motor type and HP remain in grid for visibility
    // prepare DC power text for display (use -- when offline or missing)
    String dcPowerText = "--";
    if (online) {
      JsonObject d2 = doc["drive_data"];
      if (d2.containsKey("DC_power")) dcPowerText = String((float)d2["DC_power"] / 10.0, 1) + "kW"; // scaled to kW (raw/10 then /1000) — non-breaking space
    }
    html += "      <div class='info-inline'>";
    // html += "        <span id='freqmax-" + s.id + "'>--</span></span>";
    // html += "        <span class='sep'>|</span>";
    // html += "        <span id='ratedvolt-" + s.id + "'>--</span></span>";
    // html += "        <span class='sep'>|</span>";
    html += "        <span id='serial-" + s.id + "'>" + (s.DriveSerialNumber.length() ? s.DriveSerialNumber : "--") + "</span>";
    // show instantaneous DC power next to serial (same box)
    html += "        <span class='serial-dcpower' id='dcpower-" + s.id + "'>" + dcPowerText + "</span>";
    html += "      </div>";
    html += "<div class='transformer-serial-bar'>";
    html += "  <input type='text' class='transformer-serial'  placeholder='Transformer Serial'  data-id='" + s.id + "'>";
    html += "</div>";

    html += "    </div>";
    html += "    <div class='micro-buttons'>";
    html += "      <button class='micro micro-start' onclick=\"fetch('/start?id=" + s.id + "')\">START</button>";
    // html += "      <button class='micro micro-stop' onclick=\"openStopOverlay('" + s.id + "')\">STOP</button>";
    html += "      <button class='micro micro-stop' onclick=\"fetch('/stop?id=" + s.id + "')\">STOP</button>";
    html += "      <button class='micro micro-reset' onclick=\"fetch('/reset?id=" + s.id + "')\">RESET</button>";
    html += "      <button class='micro micro-settings' onclick=\"openSettings('" + s.id + "','" + s.DriveSerialNumber + "','" + s.motorType + "','" + s.motorHP + "')\">SETTINGS</button>";
    html += "    </div>";
    html += "  </div>"; // row-info

    html += "</div>"; // row-inner
    html += "</div>"; // slave-card
  }

  html += "</div></div>";
  html += R"rawliteral(
<!-- Settings modal (single-device config preserved) -->
<div id="settingsModal" class="settings-modal">
  <div class="settings-content">
    <div class="settings-header">
      <div class="settings-title" id="settingsTitle">⚙ SETTINGS</div>
      <div class="settings-subtitle" id="settingsSubtitle"></div>
    </div>
    <form id="settingsForm">
      <input type="hidden" id="settingsSlaveId">

      <!-- Serial Builder (unchanged) -->
      <div class="form-group">
        <div class="serial-builder">
          <div class="serial-row">
            <div class="serial-field">
              <label class="serial-sublabel">Prefix:</label>
              <select id="serialPrefix" class="form-select-sm" onchange="updateSerialField()">
                <option value="300">300</option>
                <option value="301">301</option>
                <option value="302">302</option>
                <option value="303">303</option>
                <option value="304">304</option>
                <option value="305">305</option>
                <option value="306">306</option>
                <option value="307">307</option>
                <option value="308">308</option>
                <option value="309">309</option>
                <option value="310">310</option>
                <option value="311">311</option>
                <option value="312">312</option>
                <option value="313">313</option>
                <option value="314">314</option>
                <option value="315">315</option>
                <option value="316">316</option>
                <option value="317">317</option>
                <option value="318">318</option>
                <option value="319">319</option>
                <option value="320">320</option>
                <option value="321">321</option>
                <option value="322">322</option>
                <option value="323">323</option>
                <option value="324">324</option>
                <option value="325">325</option>
                <option value="326">326</option>
                <option value="327">327</option>
                <option value="328">328</option>
                <option value="329">329</option>
                <option value="330">330</option>
              </select>
            </div>
            <div class="serial-field">
              <label class="serial-sublabel">User Serial (4 digits):</label>
              <input type="text" id="serialUserInput" class="form-input-sm" placeholder="1721" maxlength="4" oninput="updateSerialField()">
            </div>
          </div>
        </div>
        <input type="text" id="serialNumber" class="form-input" readonly style="background:#e9ecef;font-family:'Orbitron',monospace;font-size:18px;font-weight:900;color:#06c;letter-spacing:2px;text-align:center">
        <button type="button" class="save-serial-btn" onclick="saveSerial()">SAVE SERIAL NUMBER</button>
      </div>

      <!-- presets for single device -->
      <div class="form-group">
        <div class="toolbar-row" style="gap:8px">
          <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('1', event)">1HP</button>
          <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('3', event)">3HP</button>
          <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('5', event)">5HP</button>
          <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('7.5', event)">7.5HP</button>
          <button type="button" class="tbtn tbtn-motor" onclick="sendPMSMPresetSingle('10', event)">10HP</button>
        </div>
      </div>

    <hr style="margin:20px 0;border:1px solid #ccc">
    <h4 style="text-align:center;color:#06c;margin-bottom:15px">READ DRIVE</h4>
    <div class="params-display-box">
      <div class="param-item">
        <span class="param-value" id="motorHpRead">--</span>
        <span class="param-unit">HP</span>
      </div>
      <div class="param-separator">|</div>
      <div class="param-item">
        <span class="param-value" id="freqMaxRead">--</span>
        <span class="param-unit">Hz</span>
      </div>
      <div class="param-separator">|</div>
      <div class="param-item">
        <span class="param-value" id="controlTypeRead">--</span>
      </div>
      <div class="param-separator">|</div>
      <div class="param-item">
        <span class="param-value" id="ratedVoltageRead">--</span>
        <span class="param-unit">V</span>
      </div>
    </div>
    <button type="button" class="retrieve-btn" onclick="retrieveParams()">RETRIEVE FROM DRIVE</button>
    <div class="settings-buttons"><button type="button" class="settings-btn settings-btn-close" onclick="closeSettings()">CLOSE</button></div>
    </form></div></div>

<script>
// Fault names
const faultNames={0:"NO Fault",1:"DC UV Fault",2:"DC OV Fault",3:"OC in Run",4:"Inverse OL",5:"Over Temp",6:"Output SC",7:"Earth Fault",8:"Unbalance",9:"EXT 1 FLT",10:"Phase Fail",11:"COMM Fail",12:"SURGE PV",13:"Drive OFF",14:"Motor Stall",15:"Over Speed",16:"EXT 2 FLT",17:"Load DisCntd",18:"DRY RUN!",19:"WATER Level",20:"CONTROL Err",21:"DC LOW",22:"DC HIGH"};
let prevFaults={}; let acknowledgedFaults={};

// Collapsible toolbar logic
function toggleToolbar(id){
  const body=document.getElementById(id+'-body'); if(!body) return;
  const key='toolbar.'+id;
  const collapsed=body.classList.toggle('hidden');
  try{ localStorage.setItem(key,collapsed?'collapsed':'expanded'); }catch(e){}
}
function restoreToolbar(id){
  const body=document.getElementById(id+'-body'); if(!body) return;
  const key='toolbar.'+id;
  let state=null; try{ state=localStorage.getItem(key);}catch(e){}
  if(state==='collapsed'){ body.classList.add('hidden'); }
}

function flashButton(el, cls='btn-flash-ok', ms=1000){
  if(!el) return;
  el.classList.add(cls);
  clearTimeout(el._flashTimer);
  el._flashTimer = setTimeout(()=> el.classList.remove(cls), ms);
}

function sendPMSMPresetSingle(hp, ev){
  const id=document.getElementById('settingsSlaveId')?.value;
  const btn = ev?.currentTarget || document.querySelector('.send-motor-btn');
  // Just set the motor HP value without sending config
  fetch('/settings?id='+id+'&serial=&motor=MOTOR+1&hp='+encodeURIComponent(hp))
    .then(r=>{
      if(r.ok){
        flashButton(btn,'btn-flash-ok');
        document.getElementById('motorHpRead').textContent=hp;
        alert('✓ Motor HP set to '+hp+' HP');
      }else{
        flashButton(btn,'btn-flash-err');
        alert('✗ Failed to set motor HP');
      }
    })
    .catch(e=>{ flashButton(btn,'btn-flash-err'); alert('Network Error: '+e); });
}

// Client-side helper: map motor type code to display name
function getMotorTypeName(motorType) {
  if (!motorType) return 'PMSM';
  if (motorType === 'MOTOR 1') return 'PMSM';
  if (motorType === 'MOTOR 2') return 'ACIM';
  if (motorType === 'MOTOR 3') return 'CHOKE';
  return motorType;
}

function getTransformerSerials() {
  // Returns an object: { '01': 'TX123', '02': 'TX456', ... }
  const out = {};
  document.querySelectorAll('.transformer-serial').forEach(input => {
    out[input.getAttribute('data-id')] = input.value.trim();
  });
  return out;
}

// Local sheet storage (client-side in browser)
let localSheetData = [];
let logSessionId = Date.now();

// Clear log (reset for new session)
function clearLog() {
  if (confirm('Clear local sheet data? This cannot be undone.')) {
    localSheetData = [];
    logSessionId = Date.now();
    alert('Local sheet cleared');
  }
}

async function appendToLocalSheet() {
  try {
    const dataResp = await fetch('/data');
    const data = await dataResp.json();
    // const now = new Date().toISOString();
    const istTime = new Date().toLocaleString("en-IN", {
      timeZone: "Asia/Kolkata",
      hour12: true
    });
    // Get ONLY currently online slaves (like your sheet logic)
    const onlineSlaves = (data || []).filter(function(s){ return s.online && s.fault === 0; }).map(function(s){
      return {
        Timestamp: istTime,
        "Slave ID": s.id,
        "Serial Number": s.DriveSerialNumber || '--',
        "Motor Type": s.motorType ? getMotorTypeName(s.motorType) : 'PMSM',
        "Motor HP": s.motorHP || 'Not Set',
        "Freq Max": s.freqMax || '--',
        "Rated Voltage": (s.voltage ? (s.voltage / 1.41).toFixed(1) : '--'),
        Freq: s.frequency || 0,
        Current: s.current || 0,
        Voltage: s.voltage || 0,
        Temperature: s.temperature || 0,
        "Run Time": s.runtime || '--',
        "Actual Head": s.actualHead || 0,
        "Actual Flow": s.actualFlow || 0,
        "Total Run Hours": s.totalRunHours || 0,
        KWH: s.kwh || 0,
        "Total Flow": s.totalFlow || 0,
        "PV Current": s.pvCurrent || 0,
        "Software Version": s.softwareVersion || '--',
        "Motor RPM": s.motorRPM || 0,
        "Motor VLL": s.motorVLL || '--',
        "Current W Phase": s.currentWPhase || 0,
        "Current V Phase": s.currentVPhase || 0,
        "Current U Phase": s.currentUPhase || 0,
        "Drive Mode": s.driveMode || 0,
        "DC Power": s.dcPower || 0,
        "Additional Status": s.additionalStatus || 0,
        "Transformer Serial Number": (getTransformerSerials()[s.id] || '--')
      };    });
    

    if (onlineSlaves.length === 0) {
      alert('No healthy online slaves to log');
      return;
    }
    
    // Append to existing log
    localSheetData.push(...onlineSlaves);
    
    // Show confirmation (like your sheet success)
    alert('✓ Appended ' + onlineSlaves.length + ' slaves to local sheet\nTotal entries: ' + localSheetData.length);
    
  } catch(e) {
    alert('Failed to fetch data: ' + e);
  }
}

function getExcludedIds() {
  const excluded = [];
  document.querySelectorAll('.sheet-exclude:checked').forEach(cb => {
    let id = cb.getAttribute('data-id');
    // Fix common issues: "s.id" → "", "3" → "03", etc.
    if (id === 's.id' || !id) {
      // Fallback: get from parent card
      const card = cb.closest('.slave-card');
      id = card ? card.getAttribute('data-slave-id') || card.id.replace('slave-', '') : '';
    }
    if (id) {
      excluded.push(id.padStart(2, '0'));  // Ensure "03" format
    }
  });
  console.log(' EXCLUDED:', excluded);  // DEBUG
  return excluded;
}

function downloadLocalSheet() {
  if (!localSheetData.length) {
    alert('No data to download');
    return;
  }

  // Build CSV header matching the exact column list requested
  let csv = 'Timestamp,Slave ID,Serial Number,Motor Type,Motor HP,Freq Max,Output Voltage,Run Freq,Current,DC Voltage,DC Power (kW),Temperature,Run Time,Actual Head,Actual Flow,Total Run Hours,KWH,Total Flow,PV Current,Software Version,Motor RPM,Motor VLL,Current W Phase,Current V Phase,Current U Phase,Drive Mode,Additional Status,Transformer Serial Number\n';

  localSheetData.forEach(row => {
    csv += '"' + row.Timestamp + '",' +
           '"' + row['Slave ID'] + '",' +
           '"' + row['Serial Number'] + '",' +
           '"' + row['Motor Type'] + '",' +
           '"' + row['Motor HP'] + '",' +
           '"' + row['Freq Max'] + '",' +
           '"' + row['Rated Voltage'] + '",' +
           row.Freq + ',' +
           row.Current + ',' +
           row.Voltage + ',' +
           Number(row['DC Power'] || 0).toFixed(1) + ',' +
           row.Temperature + ',' +
           '"' + (row['Run Time'] || '') + '",' +
           (row['Actual Head'] || 0) + ',' +
           (row['Actual Flow'] || 0) + ',' +
           (row['Total Run Hours'] || 0) + ',' +
           (row.KWH || row.kwh || 0) + ',' +
           (row['Total Flow'] || 0) + ',' +
           (row['PV Current'] || 0) + ',' +
           '"' + (row['Software Version'] || '') + '",' +
           (row['Motor RPM'] || 0) + ',' +
           '"' + (row['Motor VLL'] || '') + '",' +
           (row['Current W Phase'] || 0) + ',' +
           (row['Current V Phase'] || 0) + ',' +
           (row['Current U Phase'] || 0) + ',' +
           (row['Drive Mode'] || 0) + ',' +
           (row['Additional Status'] || 0) + ',' +
           '"' + (row['Transformer Serial Number'] || '') + '"\n';
  });
  
  const blob = new Blob([csv], { type: 'text/csv;charset=utf-8;' });
  const url = URL.createObjectURL(blob);
  const a = document.createElement('a');
  a.href = url;
  a.download = 'master_log_' + new Date().toLocaleString('en-IN', { timeZone: 'Asia/Kolkata', year: 'numeric', month: '2-digit', day: '2-digit', hour: '2-digit', minute: '2-digit', second: '2-digit', hour12: false }).replace(/(\/|,|:| )/g, (m) => m === '/' ? '-' : m === ',' ? '_' : m === ':' ? '-' : '_') + '.csv';
  a.click();
  URL.revokeObjectURL(url);
  localSheetData = [];
  alert('✓ Log downloaded and cleared successfully');
}

// Backwards-compatible shim for UI button
function downloadCurrentLog(){ downloadLocalSheet(); }

// Serial builder (global)
function updateGlobalSerialField(){
  const prefix=document.getElementById('g_serialPrefix').value;
  const userInput=(document.getElementById('g_serialUserInput').value||'').padStart(6,'0');
  const now=new Date();
  const monthNum=now.getMonth()+1;
  const month= monthNum < 10 ? String(monthNum) : monthNum === 10 ? 'A' : monthNum === 11 ? 'B' : 'C';
  const year=String(now.getFullYear()).slice(-2);
  const fullSerial=prefix+month+year+userInput;
  document.getElementById('g_serialNumber').value=fullSerial;
}
function initGlobalSerial(){ updateGlobalSerialField(); }

// Modal serial builder (existing)
function updateSerialField(){
  const prefix=document.getElementById('serialPrefix').value;
  const userInput=(document.getElementById('serialUserInput').value||'').padStart(6,'0');
  const now=new Date();
  const monthNum=now.getMonth()+1;
  const month= monthNum < 10 ? String(monthNum) : monthNum === 10 ? 'A' : monthNum === 11 ? 'B' : 'C';
  const year=String(now.getFullYear()).slice(-2);
  const fullSerial=prefix+month+year+userInput;
  document.getElementById('serialNumber').value=fullSerial;
}
function initSerialBuilder(){ updateSerialField(); }

// Settings open/close
function openSettings(id,serial,motor,hp){
  document.getElementById('settingsSlaveId').value=id;
  const titleEl=document.getElementById('settingsTitle');
  const subEl=document.getElementById('settingsSubtitle');
  if(titleEl) titleEl.textContent='PCB ' + id;
  if(subEl) subEl.textContent=(serial && serial.length)?('Drive Serial: ' + serial):'';
  document.getElementById('serialUserInput').value='';
  // preset UI no longer uses selects; values shown in card
  document.getElementById('freqMaxRead').textContent='--';
  document.getElementById('controlTypeRead').textContent='--';
  document.getElementById('ratedVoltageRead').textContent='--';
  document.getElementById('motorHpRead').textContent='--';
  document.querySelectorAll('.send-motor-btn').forEach(b=>b.disabled=false);
  document.querySelectorAll('.retrieve-btn').forEach(b=>b.disabled=false);
  initSerialBuilder();
  document.getElementById('settingsModal').classList.add('show');
}
function closeSettings(){ document.getElementById('settingsModal').classList.remove('show'); }

// Fault and stop helpers
function acknowledgeFault(id){ acknowledgedFaults[id]=true; const el=document.getElementById('faultAlert-'+id); if(el)el.classList.remove('show'); }
function openStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.add('show'); }
function closeStopOverlay(id){ const el=document.getElementById('stopOverlay-'+id); if(el)el.classList.remove('show'); }
function showToast(id,msg,kind='info',duration=2500){
  const el=document.getElementById('toast-'+id); if(!el)return;
  el.classList.remove('toast-info','toast-ok','toast-warn','toast-error');
  if(kind==='ok') el.classList.add('toast-ok'); else if(kind==='warn') el.classList.add('toast-warn');
  else if(kind==='error') el.classList.add('toast-error'); else el.classList.add('toast-info');
  el.textContent=msg; el.style.display='block';
  clearTimeout(el._hideTimer); el._hideTimer=setTimeout(()=>{el.style.display='none';},duration);
}

function instantStop(id){
  closeStopOverlay(id);
  fetch('/stop?id='+id)
    .then(r=>{ if(r.ok){ showToast(id,'Drive stopped','ok',2200); } else { showToast(id,'Stop failed','error',3000); } })
    .catch(()=> showToast(id,'Network error','error',3000));
}

// Serial save (single device)
 function saveSerial(){
   const id=document.getElementById('settingsSlaveId').value;
   const serial=document.getElementById('serialNumber').value;
   if(!serial || serial.length!==12){ alert('Please complete the serial number'); return; }
   const userInput=document.getElementById('serialUserInput').value;
   if(!userInput || userInput.trim()==='' || userInput.trim().length<5){ alert('Please enter the 5-digit user serial number'); return; }
   fetch('/saveserial?id='+id+'&serial='+encodeURIComponent(serial))
     .then(r=>{ if(r.ok){ alert('✓ Serial number saved: '+serial); const sn=document.getElementById('serial-'+id); if(sn) sn.textContent=serial; } else { alert('✗ Failed to save serial number'); } })
     .catch(e=>{ alert('Network Error: '+e); });
 }

// Single device preset (modal)
async function sendPMSMPresetAll(hp, ev){
  const motor='MOTOR 1';
  const btn = ev?.currentTarget;
  try{
    const r=await fetch('/sendmotor-broadcast',{
      method:'POST', headers:{'Content-Type':'application/json'},
      body: JSON.stringify({motor, hp, target:'online'})
    });
    if(!r.ok){ flashButton(btn,'btn-flash-err'); alert('✗ Broadcast failed ('+r.status+')'); return; }
    const res=await r.json();
    flashButton(btn,'btn-flash-ok');
    alert('✓ '+hp+' HP sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices. Now reading…');
    await refreshAllParams((res && res.affectedIds)?res.affectedIds:[]);
  }catch(e){
    flashButton(btn,'btn-flash-err');
    alert('Network Error: '+e);
  }
}


function retrieveParams(){
  const id = document.getElementById('settingsSlaveId')?.value;
  const retrieveBtn = document.querySelector('.retrieve-btn');
  const sendBtn = document.querySelector('.send-motor-btn');

  if(retrieveBtn){ retrieveBtn.textContent='READING...'; retrieveBtn.disabled=true; }
  if(sendBtn){ sendBtn.disabled=true; }

  fetch('/readparams?id='+id)
    .then(r=>r.json())
    .then(data=>{
      if(data && data.success){
        document.getElementById('motorHpRead').textContent=data.motorHP||'--';
        document.getElementById('freqMaxRead').textContent=data.freqMax||'0';
        document.getElementById('controlTypeRead').textContent=data.controlType||'0';
        document.getElementById('ratedVoltageRead').textContent=data.ratedVoltage||'0';
        const fm=document.getElementById('freqmax-'+id);
        const rv=document.getElementById('ratedvolt-'+id);
        if(fm) fm.textContent=(data.freqMax||'0')+' Hz';
        if(rv) rv.textContent=(data.ratedVoltage||'0')+' V';
        alert('✓ Data retrieved successfully!');
      }else{
        alert('Failed: '+((data && (data.error||data.message))||'Unknown'));
      }
    })
    .catch(e=> alert('Network Error: '+e))
    .finally(()=>{
      if(retrieveBtn){ retrieveBtn.disabled=false; retrieveBtn.textContent='RETRIEVE FROM DRIVE'; }
      if(sendBtn){ sendBtn.disabled=false; sendBtn.textContent='SEND MOTOR CONFIG TO DRIVE'; }
    });
}

// preset for all online (main)
async function sendPMSMPresetAll(hp, ev){
  const btn = ev?.currentTarget;
  try{
    const dataResp = await fetch('/data');
    const data = await dataResp.json();
    const onlineSlaves = (data || []).filter(s => s.online);
    
    let count = 0;
    for(let s of onlineSlaves){
      await fetch('/settings?id='+s.id+'&serial=&motor=MOTOR+1&hp='+encodeURIComponent(hp));
      count++;
    }
    
    flashButton(btn,'btn-flash-ok');
    alert('✓ Motor HP set to '+hp+' HP for '+count+' online devices');
  }catch(e){
    flashButton(btn,'btn-flash-err');
    alert('Network Error: '+e);
  }
}


// Global actions
async function startAllOnline(){
  try{
    const r=await fetch('/start-all-online',{method:'POST'});
    if(!r.ok){ alert('✗ Start-all failed ('+r.status+')'); return; }
    const res=await r.json();
    alert('✓ Start sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
  }catch(e){ alert('Network Error: '+e); }
}
async function stopAllOnline(){
  try{
    const r=await fetch('/stop-all-online',{method:'POST'});
    if(!r.ok){ alert('✗ Stop-all failed ('+r.status+')'); return; }
    const res=await r.json();
    alert('✓ Stop sent to '+((res && res.affectedIds)?res.affectedIds.length:0)+' devices');
  }catch(e){ alert('Network Error: '+e); }
}


async function retrieveAllParamsMain(){
  try{
    const d=await fetch('/data').then(r=>r.json());
    const ids=(d||[]).filter(x=>x.online).map(x=>x.id);
    if(!ids.length){ alert('No online devices'); return; }
    alert('Reading parameters from '+ids.length+' devices...');
    await refreshAllParams(ids);
    alert('✓ Parameters updated for all online devices');
  }catch(e){ alert('Network Error: '+e); }
}

// ids: array of slave IDs to read
// maxRetries: how many times to retry failed ones (default 2)
async function refreshAllParams(ids, maxRetries = 2) {
  // If ids not given, build from /data (same as before)
  let targetIds = ids;
  if (!targetIds || !targetIds.length) {
    const d = await fetch('/data').then(r => r.json());
    targetIds = (d || []).filter(x => x.online).map(x => x.id);
  }

  let pending = [...targetIds];
  let attempt = 0;

  while (pending.length && attempt <= maxRetries) {
    const currentBatch = [...pending];
    const failed = [];

    await Promise.all(currentBatch.map(async id => {
      try {
        const data = await fetch('/readparams?id=' + id).then(r => r.json());
        if (data && data.success) {
          const fm = document.getElementById('freqmax-' + id);
          const rv = document.getElementById('ratedvolt-' + id);
          if (fm) fm.textContent = (data.freqMax || '0') + ' Hz';
          if (rv) rv.textContent = (data.ratedVoltage || '0') + ' V';
        } else {
          failed.push(id); // logical failure => retry
        }
      } catch (e) {
        failed.push(id);   // network/error => retry
      }
    }));

    pending = failed;
    attempt++;
  }

  // If still pending after retries, you can optionally notify:
  if (pending.length) {
    alert('Some devices could not provide params even after retry: ' + pending.join(', '));
  }
}

// Serial bulk assign
async function assignSerialsToOnline(){
  const startSerial=document.getElementById('g_serialNumber').value;
  if(!startSerial || startSerial.length!==12){ alert('Please complete serial fields'); return; }
  try{
    const r=await fetch('/assign-serials-bulk',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({startSerial, policy:'online'})});
    if(!r.ok){ throw new Error('HTTP '+r.status); }
    const data=await r.json();
    if(data && data.map){
      Object.entries(data.map).forEach(([id,serial])=>{
        const el=document.getElementById('serial-'+id);
        if(el) el.textContent=serial;
      });
      alert('✓ Serial numbers assigned to '+Object.keys(data.map).length+' devices');
    }else{ alert('No devices updated'); }
  }catch(e){ alert('Network Error: '+e); }
}

// Periodic data refresh
function updateData(){
  fetch('/data').then(r=>r.json()).then(data=>{
    (data||[]).forEach(s=>{
      const card=document.getElementById('slave-'+s.id);
      if(!card)return;
      const mt=document.getElementById('motortype-'+s.id);
      const mh=document.getElementById('motorhp-'+s.id);
      const fm=document.getElementById('freqmax-'+s.id);
      const rv=document.getElementById('ratedvolt-'+s.id);
      const sn=document.getElementById('serial-'+s.id);
      if(mt)mt.textContent=s.motorType||'Not Set';
      if(mh)mh.textContent=s.motorHP?(s.motorHP+' HP'):'Not Set';
      if(fm)fm.textContent=(s.freqMax && s.freqMax!=='--')?(s.freqMax+' Hz'):'--';
      if(rv)rv.textContent=(s.ratedVolt && s.ratedVolt!=='--')?(s.ratedVolt+' V'):'--';
      if(sn)sn.textContent=s.DriveSerialNumber||'--';

      if(s.online){
        card.classList.remove('offline'); card.classList.add('online');
        card.classList.remove('fault','running');
        const faultAlert=document.getElementById('faultAlert-'+s.id);
        const faultCodeEl=document.getElementById('faultCode-'+s.id);
        const faultNameEl=document.getElementById('faultName-'+s.id);
        if(s.fault>0){
          card.classList.add('fault');
          if(faultCodeEl)faultCodeEl.textContent=s.fault;
          if(faultNameEl)faultNameEl.textContent=(faultNames[s.fault]||'Unknown');
          if(!acknowledgedFaults[s.id]&&faultAlert){ faultAlert.classList.add('show'); }
          prevFaults[s.id]=s.fault;
        }else{
          const fa=document.getElementById('faultAlert-'+s.id);
          if(fa)fa.classList.remove('show');
          acknowledgedFaults[s.id]=false;
          if(s.isRunning)card.classList.add('running');
          prevFaults[s.id]=0;
        }
        const f=document.getElementById('freq-'+s.id);
        const v=document.getElementById('volt-'+s.id);
        const t=document.getElementById('temp-'+s.id);
        const c=document.getElementById('curr-'+s.id);
        const p=document.getElementById('dcpower-'+s.id);
        const r=document.getElementById('runtime-'+s.id);
        if(f)f.textContent=s.frequency;
        if(v)v.textContent=s.voltage;
        if(t)t.textContent=s.temperature;
        if(c)c.textContent=s.current;
        if(p) p.textContent = (typeof s.dcPower !== 'undefined' && s.dcPower !== null) ? (Number(s.dcPower).toFixed(1) + 'kW') : '--';
        if(r)r.textContent=s.runtime;
      }else{
        card.classList.remove('online','fault','running'); card.classList.add('offline');
      }
    });
  });
}

// Initialize
restoreToolbar('tb-serial');
restoreToolbar('tb-pmsm');
initGlobalSerial();

let excludedIds = new Set();

// Toggle exclude state when clicking near the left badge area
document.addEventListener('click', (ev) => {
  const card = ev.target.closest('.slave-card');
  if (!card) return;

  const rect = card.getBoundingClientRect();
  const clickX = ev.clientX - rect.left;

  // Only treat clicks in the left 50px as "badge click"
  if (clickX > 50) return;

  const sid = card.getAttribute('data-slave-id');
  if (!sid) return;

  if (excludedIds.has(sid)) {
    excludedIds.delete(sid);
    card.classList.remove('excluded');
  } else {
    excludedIds.add(sid);
    card.classList.add('excluded');
  }
});

// Add this ONCE in your <script> after slaveGrid is built
document.addEventListener('change', function(e) {
  if (e.target.classList.contains('sheet-exclude')) {
    const card = e.target.closest('.slave-card');
    if (e.target.checked) {
      card.classList.add('excluded');
    } else {
      card.classList.remove('excluded');
    }
    console.log(' Exclude toggled:', e.target.getAttribute('data-id'), e.target.checked);
  }
});


// Used in sendSheetThenStopAll()
function getExcludedIds() {
  return Array.from(excludedIds);
}

setInterval(updateData,1000);
</script>
</body></html>
)rawliteral";
  return html;
}

void handleAssignSerialsBulk() {
  if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
  String body = server.arg("plain");
  StaticJsonDocument<512> doc;
  if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

  String startSerial = doc["startSerial"] | "";
  String policy = doc["policy"] | "online";
  if (startSerial.length() != 12) { server.send(400, "application/json", "{\"success\":false,\"error\":\"serial_too_short\"}"); return; }

  String prefix = startSerial.substring(0, startSerial.length() - 4);
  int base = startSerial.substring(startSerial.length() - 4).toInt();

  DynamicJsonDocument resp(2048);
  JsonObject map = resp.createNestedObject("map");

  int i = 0;
  for (auto &s : slaves) {
    if (policy == "online") {
      bool online = (s.rawJson.length() > 0);
      if (!online) continue;
    }
    char buf[5]; snprintf(buf, sizeof(buf), "%04d", base + i);
    String serial = prefix + String(buf);

    // Update your state
    s.serialNumber = serial;
    s.DriveSerialNumber = serial;

    map[s.id] = serial;
    i++;
  }
  resp["success"] = true;
  String out; serializeJson(resp, out);
  server.send(200, "application/json", out);
}

void handleSendMotorBroadcast() {
  if (server.method() != HTTP_POST) { server.send(405, "application/json", "{\"success\":false,\"error\":\"method_not_allowed\"}"); return; }
  String body = server.arg("plain");
  StaticJsonDocument<512> doc;
  if (deserializeJson(doc, body)) { server.send(400, "application/json", "{\"success\":false,\"error\":\"invalid_json\"}"); return; }

  String motor = doc["motor"] | "";
  String hp    = doc["hp"]    | "";
  String target= doc["target"]| "online";

  DynamicJsonDocument resp(2048);
  JsonArray affected = resp.createNestedArray("affectedIds");

  for (auto &s : slaves) {
    if (target == "online") {
      bool online = (s.rawJson.length() > 0);
      if (!online) continue;
    }
    // Update cached UI state
    s.motorType = motor;
    s.motorHP   = hp;

    // If pushing to slaves over IP/HTTP is required, do it here; otherwise master-only state is enough for UI
    // Example: if each slave has IP stored as s.ip:
    if (s.ip.length()) {
      HTTPClient http;
      String url = String("http://") + s.ip + "/setmotor?motor=" + urlEncode(motor) + "&hp=" + hp;
      http.begin(url);
      http.setTimeout(3000);
      http.GET(); // ignore response; we'll verify by readback
      http.end();
    }
    affected.add(s.id);
  }
  resp["success"] = true;
  String out; serializeJson(resp, out);
  server.send(200, "application/json", out);
}

// Utility for URL encoding (if not already present)
String urlEncode(const String &s) {
  String out;
  char c;
  char code0, code1, code2;
  for (int i = 0; i < (int)s.length(); i++) {
    c = s.charAt(i);
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += c;
    else if (c == ' ') out += '+';
    else {
      code1 = (c & 0xF) + '0';
      if ((c & 0xF) > 9) code1 = (c & 0xF) - 10 + 'A';
      code0 = (c >> 4) + '0';
      if ((c >> 4) > 9) code0 = (c >> 4) - 10 + 'A';
      code2 = '\0';
      out += '%'; out += code0; out += code1;
    }
  }
  return out;
}

void handleStartAllOnline() {
  DynamicJsonDocument resp(1024);
  JsonArray arr = resp.createNestedArray("affectedIds");
  for (auto &s : slaves) {
    bool online = (s.rawJson.length() > 0);
    if (!online) continue;
    // Reuse your existing start path:
    // If slaves accept master’s HTTP command by id:
    // http://<master-ip>/start?id=<id> is local; for direct-to-slave over IP, use s.ip
    if (s.ip.length()) {
      HTTPClient http;
      String url = String("http://") + s.ip + "/start";
      http.begin(url);
      http.setTimeout(1000);
      http.GET();
      http.end();
      arr.add(s.id);
    } else {
      // fallback: call internal command by id to your own route
      // build a synthetic request if you have a helper; otherwise skip
    }
  }
  resp["success"] = true;
  String out; serializeJson(resp, out);
  server.send(200, "application/json", out);
}

void handleStopAllOnline() {
  DynamicJsonDocument resp(1024);
  JsonArray arr = resp.createNestedArray("affectedIds");
  for (auto &s : slaves) {
    bool online = (s.rawJson.length() > 0);
    if (!online) continue;
    if (s.ip.length()) {
      HTTPClient http;
      String url = String("http://") + s.ip + "/stop";
      http.begin(url);
      http.setTimeout(1000);
      http.GET();
      http.end();
      arr.add(s.id);
    }
  }
  resp["success"] = true;
  String out; serializeJson(resp, out);
  server.send(200, "application/json", out);
}
// ========== Build JSON ==========
String buildDataJSON() {
  String json = "[";
  bool first = true;
  
  for (auto &s : slaves) {
    if (!first) json += ",";
    first = false;
    
    StaticJsonDocument<4096> doc;
    DeserializationError err = deserializeJson(doc, s.rawJson);
    bool online = (!err && s.rawJson.length() > 0);
    
    json += "{\"id\":\"" + s.id + "\",\"online\":" + String(online ? "true" : "false");
    
    // ALWAYS include motor config (even if offline)
    json += ",\"motorType\":\"" + getMotorTypeName(s.motorType) + "\"";
    json += ",\"motorHP\":\"" + s.motorHP + "\"";
    json += ",\"DriveSerialNumber\":\"" + s.DriveSerialNumber + "\"";
    json += ",\"freqMax\":\"" + (s.paramsValid ? String(s.freqMax) : "--") + "\"";
    json += ",\"ratedVolt\":\"" + (s.paramsValid ? String(s.ratedVoltage) : "--") + "\"";
    
    if (online) {
      JsonObject d = doc["drive_data"];
      int motorFreq = (int)d["Motor_Run_Freq"];
      bool isRunning = (motorFreq > 0);
      int faultCode = (int)d["fault_state"];
      
      unsigned long currentRunTime = s.totalRunTime;
      if (s.wasRunning && s.runStartTime > 0) {
        currentRunTime += ((millis() / 1000) - s.runStartTime);
      }
      
      json += ",\"frequency\":" + String(motorFreq);
      json += ",\"voltage\":\"" + String((float)d["DC_volts"] / 10.0, 1) + "\"";
      json += ",\"temperature\":\"" + String((float)d["device_temperature"] / 10.0, 1) + "\"";
      json += ",\"current\":\"" + String((float)d["motor_current"] / 100.0, 2) + "\"";
      json += ",\"fault\":" + String(faultCode);
      json += ",\"faultName\":\"" + getFaultName(faultCode) + "\"";
      json += ",\"isRunning\":" + String(isRunning ? "true" : "false");
      json += ",\"runtime\":\"" + formatRunTime(currentRunTime) + "\"";
      json += ",\"actualHead\":\"" + String((float)d["Actual_Head"] / 10.0, 1) + "\"";
      json += ",\"actualFlow\":\"" + String((float)d["Actual_Flow"] / 10.0, 1) + "\"";
      json += ",\"totalRunHours\":" + String((int)d["Total_Run_Hours"]);
      json += ",\"kwh\":\"" + String((float)d["KWH"] / 10.0, 2) + "\"";
      json += ",\"totalFlow\":" + String((int)d["Total_Flow"]);
      json += ",\"pvCurrent\":\"" + String((float)d["PV_Current"] / 100.0, 2) + "\"";
      json += ",\"softwareVersion\":\"" + String((int)d["Software_version"]) + "\"";
      json += ",\"motorRPM\":" + String((int)d["Motor_RPM"]);
      json += ",\"motorVLL\":\"" + String((float)d["motor_vll"] / 10.0, 1) + "\"";
      json += ",\"currentWPhase\":\"" + String((float)d["motor_current_w_ph"] / 100.0, 2) + "\"";
      json += ",\"currentVPhase\":\"" + String((float)d["motor_current_v_ph"] / 100.0, 2) + "\"";
      json += ",\"currentUPhase\":\"" + String((float)d["motor_current_u_ph"] / 100.0, 2) + "\"";
      json += ",\"driveMode\":" + String((int)d["drive_mode"]);
      json += ",\"additionalStatus\":" + String((int)d["Additional_status"]);
      json += ",\"dcPower\":" + String((float)d["DC_power"] / 10.0, 1); // instantaneous DC power (scaled /10)

    }
    
    json += "}";
  }
  
  json += "]";
  return json;
}

void setup() {
  Serial.begin(115200);
  delay(500);

  initializeSlaves();

  // FIXED: AP first with MAX 8 CLIENTS (was default 4)
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAPConfig(IPAddress(192,168,4,1), IPAddress(192,168,4,1), IPAddress(255,255,255,0));
  WiFi.softAP(AP_SSID, AP_PASS, 1, 0, 10);  // ← CHANNEL 1, HIDDEN 0, MAX_CLIENTS 8
  
  Serial.print("AP IP: ");
  // Serial.println(WiFi.softAPIP());

  // STA connection
  WiFi.setHostname("master");
  WiFi.begin(STA_SSID, STA_PASS);
  Serial.print("Connecting");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
    delay(300);
    Serial.print(".");
  }
  if (WiFi.status() == WL_CONNECTED) {
    // Serial.println("\nWiFi OK: " + WiFi.localIP().toString());
    configTime(0, 0, "pool.ntp.org");
  }

  if (MDNS.begin("master")) {
    MDNS.addService("http", "tcp", 80);
    // Serial.println("mDNS: http://master.local");
  } else {
    // Serial.println("mDNS failed to start");
    return;
  }

  // All your existing routes
  server.on("/submit", HTTP_POST, handleSubmit);
  server.on("/", HTTP_GET, []() { server.send(200, "text/html", buildIndexPage()); });
  server.on("/data", HTTP_GET, []() { server.send(200, "application/json", buildDataJSON()); });
  server.on("/settings", HTTP_GET, handleSettings);
  server.on("/sendmotor", HTTP_GET, handleSendMotorConfig);
  server.on("/readparams", HTTP_GET, handleReadMotorParams);
  server.on("/start", HTTP_GET, handleStart);
  server.on("/stop", HTTP_GET, handleStop);
  server.on("/reset", HTTP_GET, handleReset);
  server.on("/saveserial", handleSaveSerial); 
  // server.on("/sendtosheet", handleSendToSheet);
  server.on("/assign-serials-bulk", HTTP_POST, handleAssignSerialsBulk);
  server.on("/sendmotor-broadcast", HTTP_POST, handleSendMotorBroadcast);
  server.on("/start-all-online", HTTP_POST, handleStartAllOnline);
  server.on("/stop-all-online", HTTP_POST, handleStopAllOnline);
  // server.on("/sheet-then-stop-all-online", HTTP_POST, handleSheetThenStopAllOnline);
  
  server.begin();
  // Serial.println("Server started! Max 8 slave connections.");
}

void loop() {
  server.handleClient();
  // debugPrintSlots();
}
