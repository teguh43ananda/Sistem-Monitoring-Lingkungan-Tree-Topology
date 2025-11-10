// #include <Arduino.h>
// #include <Wire.h>
// #include <Adafruit_Sensor.h>
// #include <Adafruit_BMP085.h>
// #include <esp_now.h>
// #include <WiFi.h>
// #include <SPI.h>


// Adafruit_BMP085 bmp;
// const int ldrPin = 34; // Pin untuk sensor LDR

// // Struktur data untuk dikirim
// typedef struct struct_message {
//   float pressure;
//   int ldrValue;
// } struct_message;

// struct_message sensorData;

// // Alamat MAC ESP32 penerima
// uint8_t receiverAddress[] = {0xD0, 0xEF, 0x76, 0x5B, 0xA4, 0x94}; // Ganti sesuai MC 

// // Callback ketika pengiriman selesai
// void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
//   Serial.print("Status pengiriman: ");
//   Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Berhasil" : "Gagal");
// }

// void setup() {
//   Serial.begin(115200);
  
//   // Inisialisasi sensor BMP180
//   if (!bmp.begin()) {
//     Serial.println("Gagal mendeteksi BMP180!");
//     while (1);
//   }

//   // Inisialisasi ESP-NOW
//   WiFi.mode(WIFI_STA);
//   if (esp_now_init() != ESP_OK) {
//     Serial.println("Gagal menginisialisasi ESP-NOW");
//     return;
//   }

//   // Registrasi callback untuk pengiriman data
//   esp_now_register_send_cb(OnDataSent);

//   // Tambahkan penerima
//   esp_now_peer_info_t peerInfo;
//   memcpy(peerInfo.peer_addr, receiverAddress, 6);
//   peerInfo.channel = 0;  
//   peerInfo.encrypt = false;
//   peerInfo.ifidx = WIFI_IF_STA;

//   if (esp_now_add_peer(&peerInfo) != ESP_OK) {
//     Serial.println("Gagal menambahkan peer");
//     return;
//   }
// }

// void loop() {

//   sensorData.pressure = bmp.readPressure();
//   sensorData.ldrValue = analogRead(ldrPin);

//   // Kirim data melalui ESP-NOW
//   esp_err_t result = esp_now_send(receiverAddress, (uint8_t *)&sensorData, sizeof(sensorData));

//   if (result == ESP_OK) {
//     Serial.println("Data berhasil dikirim");
//             Serial.print("====================\n");
//             Serial.print("Pressure: "); Serial.println( sensorData.pressure );
//             Serial.print("Intensitas Cahaya: "); Serial.println(sensorData.ldrValue);
//             Serial.print("====================\n");
//             Serial.print("\n");
//   } else {
//     Serial.println("Gagal mengirim data");
//   }

//   delay(2000); 
// }

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP085.h>
#include <esp_now.h>
#include <WiFi.h>
#include <SPI.h>

#define SDA_PIN 21  // Pin SDA
#define SCL_PIN 23  // Pin SCL

Adafruit_BMP085 bmp;
const int ldrPin = 34; // Pin untuk sensor LDR

// Struktur data untuk dikirim
typedef struct struct_message {
  int ldrValue;
  float pressure;
} struct_message;

struct_message sensorData;

// Alamat MAC ESP32 penerima
uint8_t receiverAddress[] = {0xD0, 0xEF, 0x76, 0x5B, 0xA4, 0x94}; // Ganti sesuai MAC 94:B5:55:F4:97:FC

// Callback ketika pengiriman selesai
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Status pengiriman: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Berhasil" : "Gagal");
}

void setup() {
  Serial.begin(115200);

  // Inisialisasi I²C dengan pin kustom
  Wire.begin(SDA_PIN, SCL_PIN);

  // Inisialisasi sensor BMP180
  if (!bmp.begin()) {
    Serial.println("Gagal mendeteksi BMP180!");
    while (1);
  }

  // Inisialisasi ESP-NOW
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("Gagal menginisialisasi ESP-NOW");
    return;
  }

  // Registrasi callback untuk pengiriman data
  esp_now_register_send_cb(OnDataSent);

  // Tambahkan penerima
  esp_now_peer_info_t peerInfo;
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  peerInfo.ifidx = WIFI_IF_STA;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Gagal menambahkan peer");
    return;
  }
}

void loop() {
  sensorData.pressure = bmp.readPressure();
  sensorData.ldrValue = analogRead(ldrPin);

  // Kirim data melalui ESP-NOW
  esp_err_t result = esp_now_send(receiverAddress, (uint8_t *)&sensorData, sizeof(sensorData));

  if (result == ESP_OK) {
    Serial.println("Data berhasil dikirim");
    Serial.print("====================\n");
    Serial.print("Pressure: "); Serial.println(sensorData.pressure);
    Serial.print("Intensitas Cahaya: "); Serial.println(sensorData.ldrValue);
    Serial.print("====================\n");
    Serial.print("\n");
  } else {
    Serial.println("Gagal mengirim data");
  }

  delay(22500); 
}
