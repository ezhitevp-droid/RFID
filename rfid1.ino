
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <time.h>

// ---------------- WIFI ----------------

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ---------------- GOOGLE SHEETS ----------------

// Replace with your deployed Apps Script URL
const char* SCRIPT_URL =
  "https://script.google.com/macros/s/PASTE_YOUR_ID/exec";

const char* API_KEY = "RFID_SECRET_2026";

// ---------------- RFID PINS ----------------

#define SS_PIN 5
#define RST_PIN 22

MFRC522 rfid(SS_PIN, RST_PIN);

// ---------------- TIME SETTINGS ----------------

// Indian Standard Time = UTC + 5:30
const long GMT_OFFSET = 19800;
const int DAYLIGHT_OFFSET = 0;

// ---------------- STUDENT DATABASE ----------------

struct Student {
  String uid;
  String name;
};

Student students[] = {
  {"01020304", "Student 1"},
  {"11223344", "Student 2"},
  {"55667788", "Student 3"},
  {"AABBCCDD", "Student 4"},
  {"C0FFEE99", "Student 5"}
};

const int STUDENT_COUNT =
  sizeof(students) / sizeof(students[0]);

// ---------------- SCAN CONTROL ----------------

String lastUID = "";
unsigned long lastScanTime = 0;

const unsigned long DEBOUNCE_TIME = 5000;

// ---------------- FUNCTION: GET UID ----------------

String getUID() {

  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {
      uid += "0";
    }

    uid += String(rfid.uid.uidByte[i], HEX);
  }

  uid.toUpperCase();

  return uid;
}

// ---------------- FIND STUDENT ----------------

String findStudent(String uid) {

  for (int i = 0; i < STUDENT_COUNT; i++) {

    if (students[i].uid == uid) {
      return students[i].name;
    }
  }

  return "";
}

// ---------------- CONNECT WIFI ----------------

void connectWiFi() {

  Serial.print("Connecting to WiFi");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// ---------------- SYNC TIME ----------------

bool syncTime() {

  configTime(
    GMT_OFFSET,
    DAYLIGHT_OFFSET,
    "pool.ntp.org",
    "time.google.com"
  );

  Serial.println("Synchronizing time...");

  struct tm timeInfo;

  for (int i = 0; i < 20; i++) {

    if (getLocalTime(&timeInfo, 1000)) {

      Serial.println("Time synchronized!");

      Serial.println(&timeInfo, "%d-%m-%Y %H:%M:%S");

      return true;
    }
  }

  Serial.println("Time synchronization failed!");
  return false;
}

// ---------------- UPLOAD TO GOOGLE SHEETS ----------------

bool uploadAttendance(String uid, String studentName) {

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("WiFi disconnected!");
    return false;
  }

  time_t now = time(nullptr);

  if (now < 1700000000) {

    Serial.println("Invalid system time!");
    return false;
  }

  WiFiClientSecure secureClient;

  // For educational Wokwi testing only.
  // Production hardware should validate the server certificate.
  secureClient.setInsecure();

  HTTPClient http;

  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.setRedirectLimit(5);

  if (!http.begin(secureClient, SCRIPT_URL)) {

    Serial.println("HTTPS connection failed!");
    return false;
  }

  http.addHeader("Content-Type", "application/json");

  String payload = "{";

  payload += "\"key\":\"" + String(API_KEY) + "\",";
  payload += "\"uid\":\"" + uid + "\",";
  payload += "\"student\":\"" + studentName + "\",";
  payload += "\"epoch\":" + String((long)now);

  payload += "}";

  Serial.println("Uploading attendance...");

  int httpCode = http.POST(payload);

  if (httpCode > 0) {

    Serial.print("HTTP Status: ");
    Serial.println(httpCode);

    String response = http.getString();

    Serial.println("Server Response:");
    Serial.println(response);

    http.end();

    return (httpCode == 200);
  }

  Serial.print("HTTP Error: ");
  Serial.println(http.errorToString(httpCode));

  http.end();

  return false;
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  SPI.begin(18, 19, 23, SS_PIN);

  rfid.PCD_Init();

  Serial.println("\nRFID ATTENDANCE SYSTEM");

  connectWiFi();

  if (!syncTime()) {
    Serial.println("Restart after checking internet connection.");
  }

  Serial.println("\nSystem Ready!");
  Serial.println("Scan your RFID card...");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("WiFi lost. Reconnecting...");
    connectWiFi();
  }

  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  String uid = getUID();

  Serial.println("\n---------------------------");
  Serial.println("RFID CARD DETECTED");

  Serial.print("Card UID: ");
  Serial.println(uid);

  String studentName = findStudent(uid);

  if (studentName == "") {

    Serial.println("Unknown RFID Card!");
    Serial.println("Attendance not recorded.");

  } else {

    unsigned long currentTime = millis();

    if (uid == lastUID &&
        currentTime - lastScanTime < DEBOUNCE_TIME) {

      Serial.println("Duplicate scan ignored!");

    } else {

      lastUID = uid;
      lastScanTime = currentTime;

      Serial.print("Student: ");
      Serial.println(studentName);

      Serial.println("Attendance: PRESENT");

      bool uploaded = uploadAttendance(
        uid,
        studentName
      );

      if (uploaded) {
        Serial.println("Attendance upload request completed.");
      } else {
        Serial.println("Attendance upload failed!");
      }
    }
  }

  Serial.println("---------------------------");

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(500);
}
