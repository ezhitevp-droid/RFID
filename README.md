# RFID-Based Smart Attendance Management System

## 📌 Project Overview

The **RFID-Based Smart Attendance Management System** is an IoT-based project that automates student attendance recording using RFID technology and an ESP32 microcontroller.

Students can mark their attendance by scanning their RFID cards. The ESP32 reads the card's unique ID, identifies the registered student, and sends the attendance details to Google Sheets through Wi-Fi.

This system reduces manual attendance work and provides digital attendance records with timestamps.

## 🎯 Objectives

- Automate the student attendance process.
- Identify students using unique RFID card IDs.
- Record attendance with date and time.
- Store attendance data in Google Sheets.
- Prevent duplicate attendance entries on the same day.
- Build a low-cost IoT-based attendance solution.

## 🛠️ Components Required

| Component | Quantity |
|---|---:|
| ESP32 Development Board | 1 |
| MFRC522 RFID Reader | 1 |
| RFID Cards / Tags | 5 |
| Jumper Wires | As required |
| Wi-Fi Connection | 1 |

**Software and Platforms**
- Arduino IDE
- Wokwi Simulator
- Google Sheets
- Google Apps Script
- Arduino libraries: MFRC522, WiFi, HTTPClient

## 🔌 Circuit Connections

### ESP32 to MFRC522 RFID Reader

| MFRC522 Pin | ESP32 Pin |
|---|---|
| SDA / SS | GPIO 5 |
| SCK | GPIO 18 |
| MOSI | GPIO 23 |
| MISO | GPIO 19 |
| RST | GPIO 22 |
| 3.3V | 3.3V |
| GND | GND |
| IRQ | Not Connected |

**Important:** Power the MFRC522 module using 3.3V.

## ⚙️ Working Principle

1. The ESP32 connects to the Wi-Fi network.
2. The RFID reader continuously waits for an RFID card.
3. When a card is scanned, the MFRC522 reads its unique UID.
4. The ESP32 checks whether the UID belongs to a registered student.
5. The student details and timestamp are prepared.
6. The attendance data is transmitted to Google Sheets using an HTTP request.
7. Google Apps Script processes the request and stores the attendance record.
8. Duplicate attendance entries for the same day are rejected.

## ☁️ Google Sheets Integration

The project uses Google Sheets as its cloud-based attendance database.

The sheet contains the following columns:

| Column | Description |
|---|---|
| Timestamp | Complete date and time |
| Student Name | Registered student name |
| RFID UID | Unique card identification number |
| Date | Attendance date |
| Time | Attendance time |

Google Apps Script acts as the communication bridge between the ESP32 and Google Sheets.

## 💻 Software Setup

1. Open the project in Wokwi or Arduino IDE.
2. Add the ESP32 and MFRC522 RFID reader.
3. Connect the components according to the wiring table.
4. Install the MFRC522 library.
5. Configure the Wi-Fi credentials.
6. Create a Google Sheet named **RFID Attendance System**.
7. Add the Google Apps Script to receive attendance data.
8. Deploy the script as a Web App.
9. Copy the Web App URL into the ESP32 program.
10. Register student names and their RFID UIDs in the code.
11. Run the simulation and scan the RFID cards.
12. Verify the attendance records in Google Sheets.

## 📊 Sample Output

| Timestamp | Student Name | RFID UID | Date | Time |
|---|---|---|---|---|
| 2026-12-15 09:15:30 | Student 1 | 01020304 | 2026-12-15 | 09:15:30 |
| 2026-12-15 09:17:12 | Student 2 | 11223344 | 2026-12-15 | 09:17:12 |
| 2026-12-15 09:19:45 | Student 3 | 55667788 | 2026-12-15 | 09:19:45 |

*Sample records are illustrative.*

## 🚀 Applications

- Schools and colleges
- Educational institutions
- Employee attendance systems
- Training centres
- Laboratories and restricted-access areas

## 🔮 Future Improvements

- Web-based attendance dashboard.
- Monthly attendance reports.
- Email or Telegram notifications.
- Biometric authentication integration.
- Student attendance analytics.
- Role-based access for administrators.

## 🔐 Security Note

The prototype uses a basic shared key and HTTPS configuration for educational demonstration. For real-world deployment, implement stronger authentication, certificate validation, access control, and secure storage of student information.

## 👨‍💻 Project Outcome

Successfully developed an IoT-based RFID attendance prototype that identifies registered RFID cards and records attendance details in Google Sheets through an ESP32 Wi-Fi connection.

**Technologies:** ESP32 | RFID | MFRC522 | Embedded C++ | IoT | Google Sheets | Google Apps Script | Wokwi
