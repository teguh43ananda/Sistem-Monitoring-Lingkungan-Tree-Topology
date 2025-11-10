#include <WiFi.h>
#include <esp_now.h>

#define LDR_PIN 34   
#define MQ135_PIN 33

// Struktur data untuk mengirim informasi
typedef struct struct_message {
    int ldrValue;
    int airQuality;
} struct_message;

struct_message dataToSend;
uint8_t broadcastAddress[] = {0x94, 0xB5, 0x55, 0xF4, 0x97, 0xFC}; // Ganti 94:B5:55:F4:97:FC




// Callback saat pesan berhasil terkirim
void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
    Serial.print("Data send status: ");
    Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("Program dimulai: Membaca data LDR");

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
  // Membaca nilai analog dari LDR
  int ldrValue = analogRead(LDR_PIN);
  
  // Menampilkan nilai LDR ke Serial Monitor
  Serial.print("Nilai LDR: ");
  Serial.println(ldrValue);
  
  // Tunggu 500ms sebelum membaca nilai berikutnya
  delay(500);
   
    // Membaca kualitas udara dari MQ-135
    dataToSend.airQuality = analogRead(MQ135_PIN);
    dataToSend.ldrValue = analogRead(LDR_PIN);
  
        // Kirim data via ESP-NOW
        esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &dataToSend, sizeof(dataToSend));

        if (result == ESP_OK) {
            Serial.println("Sent data successfully");
            Serial.print("====================\n");
            Serial.print("Nilai LDR: "); Serial.println(ldrValue);
            Serial.print("Air Quality: "); Serial.println(dataToSend.airQuality);
            Serial.print("====================\n");
        } 
        else {
            Serial.println("Error sending the data");
        }
  delay(22500);
}