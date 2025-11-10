// #include <Arduino.h>
// #include <esp_now.h>
// #include <WiFi.h>

// // Struktur untuk data dari ESP pengirim 1
// typedef struct {
//   float temperature;
//   float humidity;
//   int airQuality;
// } SensorDataESP1;

// // Struktur untuk data dari ESP pengirim 2
// typedef struct {
//   int ldrValue;
//   float pressure;
// } SensorDataESP2;

// // Data yang diterima
// SensorDataESP1 NodeD;
// SensorDataESP2 NodeE;

// // Alamat MAC ESP pengirim
// const uint8_t macESP1[] = {0xE4, 0x65, 0xB8, 0x83, 0xD2, 0x90}; // Ganti dengan MAC ESP1 E4:65:B8:83:D2:90
// const uint8_t macESP5[] = {0xCC, 0xDB, 0xA7, 0x2E, 0x98, 0xA8}; // Ganti dengan MAC ESP2 CC:DB:A7:2E:98:A8 CC:DB:A7:2E:98:A8

// // Callback saat data diterima
// void OnDataRecv(const uint8_t *macAddr, const uint8_t *incomingData, int len) {
//   char macStr[18];
//   snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X", macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);

//   if (len == sizeof(SensorDataESP1) && memcmp(macAddr, macESP1, 6) == 0) {
//   memcpy(&NodeD, incomingData, sizeof(NodeD));
//     Serial.println("=== Data dari Nde D ===");
//     Serial.print("Suhu: ");
//     Serial.print(NodeD.temperature);
//     Serial.println(" °C");

//     Serial.print("Kelembapan: ");
//     Serial.print(NodeD.humidity);
//     Serial.println(" %");

//     Serial.print("Air Quality: ");
//     Serial.println(NodeD.airQuality);
//     Serial.println("=======================\n");

//   } 
//   else if (len == sizeof(SensorDataESP2) && memcmp(macAddr, macESP5, 6) == 0){
//   memcpy(&NodeE, incomingData, sizeof(NodeE));
//     Serial.println("=== Data dari Node E ===\n");
//     Serial.print("Intensitas Cahaya: ");
//     Serial.println(NodeE.ldrValue);
  

//     Serial.print("Tekanan: ");
//     Serial.print(NodeE.pressure);
//     Serial.println(" hPa");
//     Serial.println("=======================\n");
//   } 
//   else {
//     Serial.println("Data dari pengirim tidak dikenal.");
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   WiFi.mode(WIFI_STA);

//   // Inisialisasi ESP-NOW
//   if (esp_now_init() != ESP_OK) {
//     Serial.println("Error: Gagal menginisialisasi ESP-NOW");
//     while (true); // Berhenti jika inisialisasi gagal
//   }

//   // Mendaftarkan callback
//   esp_now_register_recv_cb(OnDataRecv);
//   Serial.println("ESP-NOW Receiver Siap!");
// }

// void loop() {
//   delay(10000);
// }

// #include <Arduino.h>
// #include <esp_now.h>
// #include <WiFi.h>

// // Struktur untuk data dari ESP pengirim 1
// typedef struct {
//   float temperature;
//   float humidity;
//   int airQuality;
// } SensorDataESP1;

// // Struktur untuk data dari ESP pengirim 2
// typedef struct {
//   int ldrValue;
//   float pressure;
// } SensorDataESP2;

// // Data yang diterima
// SensorDataESP1 NodeD;
// SensorDataESP2 NodeE;

// // Alamat MAC ESP pengirim (pastikan benar)
// const uint8_t macESP1[] = {0xE4, 0x65, 0xB8, 0x83, 0xD2, 0x90};  // MAC ESP1
// const uint8_t macESP5[] = {0xCC, 0xDB, 0xA7, 0x2E, 0x98, 0xA8};  // MAC ESP2

// // Callback saat data diterima
// void OnDataRecv(const uint8_t *macAddr, const uint8_t *incomingData, int len) {
//   char macStr[18];
//   snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
//            macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);
//   Serial.print("Data diterima dari: ");
//   Serial.println(macStr);

//   // Menerima data dari Node D (ESP1)
//   if (len == sizeof(SensorDataESP1) && memcmp(macAddr, macESP1, 6) == 0) {
//     memcpy(&NodeD, incomingData, sizeof(NodeD));
//     Serial.println("=== Data dari Node D ===");
//     Serial.print("Suhu: ");
//     Serial.print(NodeD.temperature);
//     Serial.println(" °C");

//     Serial.print("Kelembapan: ");
//     Serial.print(NodeD.humidity);
//     Serial.println(" %");

//     Serial.print("Kualitas Udara: ");
//     Serial.println(NodeD.airQuality);
//     Serial.println("=======================\n");
//   }
//   // Menerima data dari Node E (ESP2)
//   else if (len == sizeof(SensorDataESP2) && memcmp(macAddr, macESP5, 6) == 0) {
//     memcpy(&NodeE, incomingData, sizeof(NodeE));
//     Serial.println("=== Data dari Node E ===");
//     Serial.print("Intensitas Cahaya (LDR): ");
//     Serial.println(NodeE.ldrValue);

//     Serial.print("Tekanan: ");
//     Serial.print(NodeE.pressure);
//     Serial.println(" hPa");
//     Serial.println("=======================\n");
//   } 
//   // Jika data dari pengirim tidak dikenal
//   else {
//     Serial.println("Data dari pengirim tidak dikenal atau format tidak sesuai.");
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   WiFi.mode(WIFI_STA);  // Mengatur mode WiFi ke Station

//   // Inisialisasi ESP-NOW
//   if (esp_now_init() != ESP_OK) {
//     Serial.println("Error: Gagal menginisialisasi ESP-NOW");
//     while (true);  // Berhenti jika inisialisasi gagal
//   }

//   // Mendaftarkan callback untuk menerima data
//   esp_now_register_recv_cb(OnDataRecv);
//   Serial.println("ESP-NOW Receiver Siap!");
// }

// void loop() {
//   delay(10000);  // Delay untuk mengurangi frekuensi loop
// }


#include <Arduino.h>
#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

// Struktur untuk data dari ESP pengirim 1 (Node D)
typedef struct {
  float temperature;
  float humidity;
  int airQuality;
} SensorDataESP1;

// Struktur untuk data dari ESP pengirim 2 (Node E)
typedef struct {
  int ldrValue;
  float pressure;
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
SensorDataESP1 NodeD;
SensorDataESP2 NodeE;
CombinedData dataToSend;

// Alamat MAC ESP pengirim dan penerima
const uint8_t macESP1[] = {0xE4, 0x65, 0xB8, 0x83, 0xD2, 0x90}; // MAC Node D
const uint8_t macESP2[] = {0xCC, 0xDB, 0xA7, 0x2E, 0x98, 0xA8}; // MAC Node E
const uint8_t macNodeA[] = {0x88, 0x13, 0xBF, 0x09, 0xE8, 0x44}; // MAC Node A

// Callback saat data diterima dari Node D atau Node E
void OnDataRecv(const uint8_t *macAddr, const uint8_t *incomingData, int len) {
  char macStr[18];
  snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X", macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);

  // Memeriksa apakah data yang diterima berasal dari Node D
  if (len == sizeof(SensorDataESP1) && memcmp(macAddr, macESP1, 6) == 0) {
    memcpy(&NodeD, incomingData, sizeof(NodeD));
    Serial.println("=== Data dari Node D ===");
    Serial.print("Suhu: ");
    Serial.print(NodeD.temperature);
    Serial.println(" °C");

    Serial.print("Kelembapan: ");
    Serial.print(NodeD.humidity);
    Serial.println(" %");

    Serial.print("Air Quality: ");
    Serial.println(NodeD.airQuality);
    Serial.println("=======================\n");
  } 
  // Memeriksa apakah data yang diterima berasal dari Node E
  else if (len == sizeof(SensorDataESP2) && memcmp(macAddr, macESP2, 6) == 0) {
    memcpy(&NodeE, incomingData, sizeof(NodeE));
    Serial.println("=== Data dari Node E ===");
    Serial.print("Intensitas Cahaya: ");
    Serial.println(NodeE.ldrValue);

    Serial.print("Tekanan: ");
    Serial.print(NodeE.pressure);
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
  if (NodeD.temperature != 0 || NodeD.humidity != 0 || NodeD.airQuality != 0 || 
      NodeE.ldrValue != 0 || NodeE.pressure != 0) {

    // Menggabungkan data dari Node D dan Node E ke dalam dataToSend
    dataToSend.temperature = NodeD.temperature;
    dataToSend.humidity = NodeD.humidity;
    dataToSend.airQuality = NodeD.airQuality;
    dataToSend.ldrValue = NodeE.ldrValue;
    dataToSend.pressure = NodeE.pressure;

    // Mengirimkan data gabungan ke Node A
    esp_err_t result = esp_now_send(macNodeA, (uint8_t *)&dataToSend, sizeof(dataToSend));
}
delay(10000); 
}