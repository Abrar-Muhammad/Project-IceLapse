#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <FS.h>              // SPIFFS on ESP8266
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include "RTClib.h"

// ==========================================
// NODEMCU V3 (ESP8266) PIN DEFINITIONS
// ==========================================
#define ONE_WIRE_BUS 2     // D4 on NodeMCU (GPIO 2)
#define SDA_PIN 4          // D2 on NodeMCU (GPIO 4)
#define SCL_PIN 5          // D1 on NodeMCU (GPIO 5)

const char* AP_SSID = "IceLapse-Telemetry";
const char* AP_PASS = "12345678";
const char* LOG_FILE = "/temperature_log.csv";
const unsigned long PURGE_DELAY_MS = 600000; // 10 minutes (600,000 ms)

// Hardware Objects
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
RTC_DS3231 rtc;
ESP8266WebServer server(80);

// Global State
unsigned long lastLogTime = 0;
const unsigned long LOG_INTERVAL_MS = 600000; // 10 minutes (600,000 ms)
unsigned long purgeScheduledTime = 0;
bool purgePending = false;

struct SensorNode {
  const char* name;
  const char* depthStr;
  float depthCm;
  DeviceAddress address;
};
//Note: You need to first check the hardware serial numbers for each sensors
SensorNode sensorList[10] = {
  {"Sensor 1",  "+20 cm (Air)",        20.0,  { 0x28, 0x0D, 0x8E, 0x79, 0x00, 0x00, 0x00, 0x06 }},
  {"Sensor 2",  "+10 cm (Air)",        10.0,  { 0x28, 0x85, 0x12, 0xB2, 0x00, 0x00, 0x00, 0x76 }},
  {"Sensor 3",  "0 cm (Interface)",     0.0,  { 0x28, 0x0E, 0xCC, 0xB4, 0x00, 0x00, 0x00, 0x91 }},
  {"Sensor 4",  "-10 cm (Ice)",       -10.0,  { 0x28, 0xCD, 0xAC, 0xB3, 0x00, 0x00, 0x00, 0xC0 }},
  {"Sensor 5",  "-20 cm (Ice)",       -20.0,  { 0x28, 0x40, 0xBC, 0xB3, 0x00, 0x00, 0x00, 0x1C }},
  {"Sensor 6",  "-30 cm (Ice)",       -30.0,  { 0x28, 0x75, 0x53, 0xB9, 0x00, 0x00, 0x00, 0xB4 }},
  {"Sensor 7",  "-40 cm (Ice)",       -40.0,  { 0x28, 0xE0, 0xA7, 0xBA, 0x00, 0x00, 0x00, 0xDF }},
  {"Sensor 8",  "-50 cm (Ice)",       -50.0,  { 0x28, 0x96, 0x13, 0xBA, 0x00, 0x00, 0x00, 0xA5 }},
  {"Sensor 9",  "-60 cm (Ice)",       -60.0,  { 0x28, 0x14, 0x30, 0xB9, 0x00, 0x00, 0x00, 0x1F }},
  {"Sensor 10", "-70 cm (Deep Ice)",  -70.0,  { 0x28, 0x48, 0xC9, 0xB4, 0x00, 0x00, 0x00, 0x84 }}
};

String getTimestamp();
String getDateString();
void appendReadingToSPIFFS();
void purgeOldData();

const char HTML_DASHBOARD[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>IceLapse Gradient Monitor</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { font-family: Arial, sans-serif; background: #0d1b2a; color: #e0e1dd; margin: 0; padding: 20px; text-align: center; }
    h2 { color: #00b4d8; margin-bottom: 5px; }
    p.sub { color: #90e0ef; font-size: 14px; margin-top: 0; }
    .card { background: #1b263b; border-radius: 12px; padding: 15px; max-width: 650px; margin: auto; box-shadow: 0 4px 15px rgba(0,0,0,0.5); }
    table { width: 100%; border-collapse: collapse; margin-top: 15px; }
    th, td { padding: 10px; border-bottom: 1px solid #415a77; text-align: center; }
    th { background: #415a77; color: #ffffff; }
    .btn { display: inline-block; background: #0077b6; color: white; padding: 12px 20px; text-decoration: none; border-radius: 6px; font-weight: bold; margin: 10px 5px; cursor: pointer; border: none; }
    .btn:hover { background: #00b4d8; }
    .btn-sync { background: #2a9d8f; }
    .btn-sync:hover { background: #264653; }
    .btn-danger { background: #e63946; }
    .btn-danger:hover { background: #d62828; }
    .status { font-size: 13px; color: #ffb703; margin-top: 10px; font-weight: bold; }
  </style>
</head>
<body>
  <div class="card">
    <h2>Project IceLapse: Thermal Array</h2>
    <p class="sub">High-Altitude Glacier Micro-Climate Gradient</p>
    <div id="timestamp" style="font-size: 13px; color: #a8dede;">Clock Syncing...</div>
    
    <div style="margin-top: 10px;">
      <button onclick="syncPCTime()" class="btn btn-sync">Sync RTC with PC Time</button>
    </div>

    <table>
      <thead>
        <tr><th>Sensor ID</th><th>Depth / Zone</th><th>Temp (&deg;C)</th></tr>
      </thead>
      <tbody id="gradient-data">
        <tr><td colspan="3">Loading thermal data...</td></tr>
      </tbody>
    </table>
    
    <button onclick="handleDownload()" class="btn">Download Research Data (.CSV)</button>
    <button onclick="confirmImmediatePurge()" class="btn btn-danger">Erase Log Now</button>
    
    <div id="purge-status" class="status">Storage Status: Logging Active</div>
  </div>

  <script>
    function updateGradient() {
      fetch('/api/live').then(res => res.json()).then(data => {
        document.getElementById('timestamp').innerText = 'RTC Time: ' + data.timestamp;
        let rows = '';
        data.nodes.forEach(node => {
          rows += `<tr>
            <td><b>${node.name}</b></td>
            <td>${node.depth}</td>
            <td style="color: ${node.temp < 0 ? '#90e0ef' : '#ffb703'}; font-weight: bold;">${node.temp.toFixed(2)} &deg;C</td>
          </tr>`;
        });
        document.getElementById('gradient-data').innerHTML = rows;
        
        if (data.purgePending) {
          document.getElementById('purge-status').innerText = 'SCHEDULED PURGE: Data wipes in ' + data.remainingSec + ' seconds!';
        } else {
          document.getElementById('purge-status').innerText = 'Storage Status: Logging Active (No purge scheduled)';
        }
      }).catch(err => console.log(err));
    }

    function syncPCTime() {
  let now = new Date();
  // Get local timestamp compensated for timezone offset (in seconds)
  let localEpochSec = Math.floor((now.getTime() - (now.getTimezoneOffset() * 60000)) / 1000);
  
  fetch('/api/set-time?epoch=' + localEpochSec)
    .then(res => res.text())
    .then(msg => {
      alert("RTC successfully updated to local PC time!");
      updateGradient();
    })
    .catch(err => alert("Failed to sync time: " + err));
}
    function handleDownload() {
      window.location.href = '/download';
      setTimeout(() => {
        let eraseConfirm = confirm("Download started!\n\nDo you want to schedule a storage purge? Clicking 'OK' will erase current data in 10 minutes.");
        if (eraseConfirm) {
          fetch('/api/schedule-purge').then(() => {
            alert("Storage purge scheduled! All existing log data will be erased in 10 minutes.");
          });
        }
      }, 1000);
    }

    function confirmImmediatePurge() {
      if (confirm("WARNING: Are you sure you want to PERMANENTLY ERASE all logged research data immediately?")) {
        fetch('/api/purge-now').then(() => {
          alert("Storage purged successfully!");
        });
      }
    }

    setInterval(updateGradient, 3000);
    updateGradient();
  </script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n[SYSTEM] Booting IceLapse NodeMCU Node...");

  Wire.begin(SDA_PIN, SCL_PIN);

  if (rtc.begin()) {
    Serial.println("[SUCCESS] RTC Online");
    
    // Only adjust time on upload if power was lost completely
    if (rtc.lostPower()) {
      Serial.println("[RTC] Power loss detected! Adjusting time to compile timestamp...");
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    } else {
      Serial.println("[RTC] Running on battery backup. Preserving active clock time.");
    }
  } else {
    Serial.println("[WARNING] RTC Not Responding");
  }

  if (SPIFFS.begin()) {
    Serial.println("[SUCCESS] SPIFFS Mounted");
    if (!SPIFFS.exists(LOG_FILE)) {
      File f = SPIFFS.open(LOG_FILE, "w");
      if (f) {
        f.println("Timestamp,Sensor_ID,Depth_Description,Depth_cm,Temperature_C");
        f.close();
      }
    }
  }

  sensors.begin();
  sensors.setWaitForConversion(false);
  for (int i = 0; i < 10; i++) {
    sensors.setResolution(sensorList[i].address, 12);
  }

  WiFi.mode(WIFI_AP);
  if (WiFi.softAP(AP_SSID, AP_PASS)) {
    Serial.print("[SUCCESS] Access Point Active! IP: ");
    Serial.println(WiFi.softAPIP());
  }

  server.on("/", HTTP_GET, []() { server.send(200, "text/html", HTML_DASHBOARD); });

  server.on("/api/live", HTTP_GET, []() {
    sensors.requestTemperatures();
    String json = "{\"timestamp\":\"" + getTimestamp() + "\",";
    json += "\"purgePending\":" + String(purgePending ? "true" : "false") + ",";
    
    long remainingSec = 0;
    if (purgePending) {
      remainingSec = (PURGE_DELAY_MS - (millis() - purgeScheduledTime)) / 1000;
      if (remainingSec < 0) remainingSec = 0;
    }
    json += "\"remainingSec\":" + String(remainingSec) + ",\"nodes\":[";

    for (int i = 0; i < 10; i++) {
      float tempC = sensors.getTempC(sensorList[i].address);
      json += "{\"name\":\"" + String(sensorList[i].name) + "\",";
      json += "\"depth\":\"" + String(sensorList[i].depthStr) + "\",";
      json += "\"temp\":" + String(tempC, 2) + "}";
      if (i < 9) json += ",";
    }
    json += "]}";
    server.send(200, "application/json", json);
  });

  // API endpoint to update RTC time dynamically from browser/PC Unix timestamp
  server.on("/api/set-time", HTTP_GET, []() {
    if (server.hasArg("epoch")) {
      uint32_t epoch = server.arg("epoch").toInt();
      rtc.adjust(DateTime(epoch));
      Serial.printf("[RTC] Clock manually synced to Unix Epoch: %u\n", epoch);
      server.send(200, "text/plain", "Time Synced");
    } else {
      server.send(400, "text/plain", "Missing epoch parameter");
    }
  });

  server.on("/download", HTTP_GET, []() {
    if (SPIFFS.exists(LOG_FILE)) {
      File file = SPIFFS.open(LOG_FILE, "r");
      String filename = "IceLapse_Research_Data_" + getDateString() + ".csv";
      server.sendHeader("Content-Disposition", "attachment; filename=" + filename);
      server.streamFile(file, "text/csv");
      file.close();
    } else {
      server.send(404, "text/plain", "Log Empty");
    }
  });

  server.on("/api/schedule-purge", HTTP_GET, []() {
    purgeScheduledTime = millis();
    purgePending = true;
    Serial.println("[STORAGE] Purge scheduled in 10 minutes by user.");
    server.send(200, "text/plain", "Purge Scheduled");
  });

  server.on("/api/purge-now", HTTP_GET, []() {
    purgeOldData();
    purgePending = false;
    server.send(200, "text/plain", "Purged Immediately");
  });

  server.begin();
  Serial.println("[SYSTEM] NodeMCU Server Operational");

  appendReadingToSPIFFS();
  lastLogTime = millis();
}

void loop() {
  server.handleClient();
  unsigned long currentMillis = millis();

  // Periodic sensor logging every 10 minutes (600,000 ms)
  if (currentMillis - lastLogTime >= LOG_INTERVAL_MS) {
    lastLogTime = currentMillis;
    appendReadingToSPIFFS();
  }

  if (purgePending && (currentMillis - purgeScheduledTime >= PURGE_DELAY_MS)) {
    purgeOldData();
    purgePending = false;
  }
}

String getTimestamp() {
  DateTime now = rtc.now();
  char buf[25];
  snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d",
           now.year(), now.month(), now.day(),
           now.hour(), now.minute(), now.second());
  return String(buf);
}

String getDateString() {
  DateTime now = rtc.now();
  char buf[15];
  snprintf(buf, sizeof(buf), "%04d-%02d-%02d", now.year(), now.month(), now.day());
  return String(buf);
}

void appendReadingToSPIFFS() {
  sensors.requestTemperatures();
  String ts = getTimestamp();
  File f = SPIFFS.open(LOG_FILE, "a");
  if (f) {
    for (int i = 0; i < 10; i++) {
      float tempC = sensors.getTempC(sensorList[i].address);
      f.printf("%s,%s,%s,%.1f,%.2f\n", ts.c_str(), sensorList[i].name, sensorList[i].depthStr, sensorList[i].depthCm, tempC);
    }
    f.close();
    Serial.println("[LOG] Array sample logged.");
  }
}

void purgeOldData() {
  if (SPIFFS.exists(LOG_FILE)) {
    SPIFFS.remove(LOG_FILE);
    File f = SPIFFS.open(LOG_FILE, "w");
    if (f) {
      f.println("Timestamp,Sensor_ID,Depth_Description,Depth_cm,Temperature_C");
      f.close();
    }
    Serial.println("[STORAGE] Log purged successfully.");
  }
}
