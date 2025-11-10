#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP085.h>
#include <esp_now.h>
#include <WiFi.h>
#include <SPI.h>
#include <DHT.h>

// Konfigurasi untuk DHT11
#define DHTPIN 14      
#define DHTTYPE DHT11  // Ganti ke DHT11

Adafruit_BMP085 bmp;
DHT dht(DHTPIN, DHTTYPE);

// Struktur data untuk dikirim
typedef struct struct_message {
  float temperature;
  float pressure;
  float humidity;
} struct_message;

struct_message sensorData;

// Alamat MAC ESP32 penerima
uint8_t receiverAddress[] = {0x94, 0xB5, 0x55, 0xF4, 0x97, 0xFC}; // Ganti dengan MAC penerima

// Callback ketika pengiriman selesai
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Status pengiriman: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Berhasil" : "Gagal");
}

void setup() {
  Serial.begin(115200);
  
  // Inisialisasi sensor DHT11
  dht.begin();
  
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
  // Baca data dari sensor
  sensorData.pressure = bmp.readPressure();
  sensorData.temperature = dht.readTemperature();
  sensorData.humidity = dht.readHumidity();

  // Periksa apakah data valid
  if (isnan(sensorData.temperature) || isnan(sensorData.humidity)) {
    Serial.println("Gagal membaca data dari DHT11!");
    delay(2000); // Tunggu sebelum mencoba lagi
    return;
  }

  // Kirim data melalui ESP-NOW
  esp_err_t result = esp_now_send(receiverAddress, (uint8_t *)&sensorData, sizeof(sensorData));

  if (result == ESP_OK) {
    //Serial.println("Data berhasil dikirim");
    Serial.print("====================\n");
    Serial.print("Pressure: "); Serial.println(sensorData.pressure);
    Serial.print("Temperature: "); Serial.println(sensorData.temperature);
    Serial.print("Humidity: "); Serial.println(sensorData.humidity);
    Serial.print("====================\n");
    Serial.print("\n");
  } else {
    Serial.println("Gagal mengirim data");
  }

  delay(22500); 
}
