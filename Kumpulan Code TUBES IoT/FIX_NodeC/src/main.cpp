// #include <Arduino.h>
// #include <esp_now.h>
// #include <WiFi.h>

// // Struktur data yang akan dikirimkan
// typedef struct {
//   float suhu;
//   float kelembapan;
//   int airQuality;
//   int intensitasCahaya;
//   float tekanan;
// } SensorData;

// // Alamat MAC penerima
// uint8_t macAddressReceiver[] = {0x88, 0x13, 0xBF, 0x09, 0xE8, 0x44};

// // Callback untuk status pengiriman
// void OnDataSent(const uint8_t *macAddr, esp_now_send_status_t status) {
//   Serial.print("Status pengiriman ke ");
//   char macStr[18];
//   snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
//            macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);
//   Serial.print(macStr);
//   Serial.println(status == ESP_NOW_SEND_SUCCESS ? " berhasil" : " gagal");
// }

// void setup() {
//   Serial.begin(115200);
//   WiFi.mode(WIFI_STA);  // Mengatur mode WiFi ke Station

//   // Inisialisasi ESP-NOW
//   if (esp_now_init() != ESP_OK) {
//     Serial.println("Error: Gagal menginisialisasi ESP-NOW");
//     while (true);  // Berhenti jika inisialisasi gagal
//   }

//   // Mendaftarkan callback untuk status pengiriman
//   esp_now_register_send_cb(OnDataSent);

//   // Menambahkan penerima
//   esp_now_peer_info_t peerInfo;
//   memcpy(peerInfo.peer_addr, macAddressReceiver, 6);
//   peerInfo.channel = 0;  // Menggunakan saluran default
//   peerInfo.encrypt = false;  // Tidak menggunakan enkripsi
//   peerInfo.ifidx = WIFI_IF_STA;

//   if (esp_now_add_peer(&peerInfo) != ESP_OK) {
//     Serial.println("Error: Gagal menambahkan peer");
//     while (true);
//   }

//   Serial.println("ESP-NOW Pengirim Siap!");
// }

// void loop() {
//   // Data dummy atau tiruan
//   SensorData dataToSend;
//   dataToSend.suhu = 28.60;
//   dataToSend.kelembapan = 75.30;
//   dataToSend.airQuality = 499;
//   dataToSend.intensitasCahaya = 1506;
//   dataToSend.tekanan = 93655.00;

//   // Mengirimkan data ke ESP penerima
//   esp_err_t result = esp_now_send(macAddressReceiver, (uint8_t *)&dataToSend, sizeof(dataToSend));

//   if (result == ESP_OK) {
//     Serial.println("Data berhasil dikirim");
//   } else {
//     Serial.println("Error: Gagal mengirim data");
//   }

  // Menunggu 10 detik sebelum mengirim ulang data
//   delay(10000);
// }

// Ini Yang Real =================================================================================

#include <Arduino.h>
#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

// Struktur untuk data dari ESP pengirim 1 (Node F)
typedef struct {
  float temperature;
  float pressure;
  float humidity;

} SensorDataESP1;

// Struktur untuk data dari ESP pengirim 2 (Node G)
typedef struct {
   int ldrValue;
  int airQuality;
} SensorDataESP2;

// Struktur untuk data yang akan dikirim ke Node A (gabungan dari Node D dan E)
typedef struct {
  float temperature;
  float humidity;
  int airQuality;
  int ldrValue;
  float pressure;
} CombinedData;

// Data yang diterima dari Node D dan Node E
SensorDataESP1 NodeF;
SensorDataESP2 NodeG;
CombinedData dataToSend;

// Alamat MAC ESP pengirim dan penerima
const uint8_t macNodeG[] = {0x48, 0xE7, 0x29, 0x98, 0x58, 0xC4}; // Ganti dengan MAC Node G 48:E7:29:98:58:C4
const uint8_t macNodeF[] = {0xF0, 0x24, 0xF9, 0x59, 0x1C, 0x20}; // Ganti dengan MAC Node F
const uint8_t macNodeA[] = {0x88, 0x13, 0xBF, 0x09, 0xE8, 0x44}; // MAC Node A

// Callback saat data diterima dari Node D atau Node E
void OnDataRecv(const uint8_t *macAddr, const uint8_t *incomingData, int len) {
  char macStr[18];
  snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X", macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);

  // Memeriksa apakah data yang diterima berasal dari Node D
  if (len == sizeof(SensorDataESP1) && memcmp(macAddr, macNodeF, 6) == 0) {
    memcpy(&NodeF, incomingData, sizeof(NodeF));
    Serial.println("=== Data dari Node F ===");
    Serial.print("Suhu: ");
    Serial.print(NodeF.temperature);
    Serial.println(" °C");

    Serial.print("Kelembapan: ");
    Serial.print(NodeF.humidity);
    Serial.println(" %");

    Serial.print("Tekanan: ");
    Serial.println(NodeF.pressure);
    Serial.println("=======================\n");
  } 
  // Memeriksa apakah data yang diterima berasal dari Node E
  else if (len == sizeof(SensorDataESP2) && memcmp(macAddr, macNodeG, 6) == 0) {
    memcpy(&NodeG, incomingData, sizeof(NodeG));
    Serial.println("=== Data dari Node G ===");
    Serial.print("Intensitas Cahaya: ");
    Serial.println(NodeG.ldrValue);

    Serial.print("Air Quality: ");
    Serial.print(NodeG.airQuality);
    Serial.println(" hPa");
    Serial.println("=======================\n");
  } 
  else {
    Serial.println("Data dari pengirim tidak dikenal.");
  }
}

// Callback untuk status pengiriman data
void OnDataSent(const uint8_t *macAddr, esp_now_send_status_t status) {
  Serial.print("Status pengiriman ke Node A: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Terkirim" : "Gagal");
}

void setup() {
  Serial.begin(115200);

  // Mode WiFi Station
  WiFi.mode(WIFI_STA);

  // Inisialisasi ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error: Gagal menginisialisasi ESP-NOW");
    while (true); // Berhenti jika inisialisasi gagal
  }

  // Mendaftarkan callback untuk menerima data
  esp_now_register_recv_cb(OnDataRecv);

  // Menambahkan Node A sebagai peer
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, macNodeA, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Error: Gagal menambahkan peer Node A");
    while (true); // Berhenti jika gagal menambahkan peer
  }

  // Mendaftarkan callback untuk status pengiriman
  esp_now_register_send_cb(OnDataSent);

  Serial.println("ESP-NOW Receiver dan Sender Siap!");
}

void loop() {
  // Jika data dari Node D dan Node E sudah diterima, gabungkan untuk dikirim
  if (NodeF.temperature != 0 || NodeF.humidity != 0 || NodeF.pressure != 0 || 
      NodeG.ldrValue != 0 || NodeG.airQuality != 0) {

    // Menggabungkan data dari Node D dan Node E ke dalam dataToSend
    dataToSend.temperature = NodeF.temperature;
    dataToSend.humidity = NodeF.humidity;
    dataToSend.pressure = NodeF.pressure;
    dataToSend.ldrValue = NodeG.ldrValue;
    dataToSend.airQuality = NodeG.airQuality;

    // Mengirimkan data gabungan ke Node A
    esp_err_t result = esp_now_send(macNodeA, (uint8_t *)&dataToSend, sizeof(dataToSend));
}
delay(15000); 
}