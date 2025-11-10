#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>

#define DHTPIN 4      
#define DHTTYPE DHT22     
#define MQ135_PIN 35

// Inisialisasi sensor
DHT dht(DHTPIN, DHTTYPE);

// Struktur data untuk mengirim informasi
typedef struct struct_message {
    float temperature;
    float humidity;
    int airQuality;
} struct_message;

struct_message dataToSend;
uint8_t broadcastAddress[] = {0xD0, 0xEF, 0x76, 0x5B, 0xA4, 0x94}; // Ganti D0:EF:76:5B:A4:94 || 94:B5:55:F4:97:FC




// Callback saat pesan berhasil terkirim
void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
    Serial.print("Data send status: ");
    Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

void setup() {
    Serial.begin(115200);
    dht.begin();
    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK) {
        Serial.println("Error initializing ESP-NOW");
        return;
    }

    esp_now_register_send_cb(onDataSent);

    esp_now_peer_info_t peerInfo;
    memcpy(peerInfo.peer_addr, broadcastAddress, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;
    peerInfo.ifidx = WIFI_IF_STA;  


    // Menambahkan peer
    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
        Serial.println("Failed to add peer");
        return;
    }
}

void loop() {
    // Membaca suhu dan kelembaban dari DHT22
    dataToSend.temperature = dht.readTemperature();
    dataToSend.humidity = dht.readHumidity();
    // Membaca kualitas udara dari MQ-135
    dataToSend.airQuality = analogRead(MQ135_PIN);

     // Cek validitas data DHT22
     if (isnan(dataToSend.temperature) || isnan(dataToSend.humidity)) {
         Serial.println("Failed to read from DHT sensor!");
    } else {
        // Kirim data via ESP-NOW
        esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &dataToSend, sizeof(dataToSend));

        if (result == ESP_OK) {
            Serial.print("====================\n");
            Serial.print("Temperature: "); Serial.println(dataToSend.temperature);
            Serial.print("Humidity: "); Serial.println(dataToSend.humidity);
            Serial.print("Air Quality: "); Serial.println(dataToSend.airQuality);
            Serial.print("====================\n");
            Serial.print("\n");
        } else {
            Serial.println("Error sending the data");
        }
    }

   delay(22500);
}