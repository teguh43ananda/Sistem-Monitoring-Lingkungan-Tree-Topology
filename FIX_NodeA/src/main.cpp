// #include <Arduino.h>
// #include <esp_now.h>
// #include <WiFi.h>

// // Struktur untuk data gabungan yang dikirim dari Node B
// typedef struct {
//   float temperature;
//   float humidity;
//   int airQuality;
//   int ldrValue;
//   float pressure;
// }ESP5;

// typedef struct {
//   float temperature;
//   float humidity;
//   int airQuality;
//   int ldrValue;
//   float pressure;
// }ESP6;

// // Data yang diterima dari Node B
// ESP5 NodeB;
// ESP6 NodeC;

// // Alamat MAC ESP penerima (Node A)
// const uint8_t macNodeB[] = {0xD0, 0xEF, 0x76, 0x5B, 0xA4, 0x94}; // Ganti dengan MAC Node B
// const uint8_t macNodeC[] = {0x94, 0xB5, 0x55, 0xF4, 0x97, 0xFC}; // Ganti dengan MAC Node C

// // Callback saat data diterima dari Node B
// void OnDataRecv(const uint8_t *macAddr, const uint8_t *incomingData, int len) {
//   char macStr[18];
//   snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X", macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);

//   // Memeriksa apakah data yang diterima berasal dari Node B
//   if (len == sizeof(ESP5) && memcmp(macAddr, macNodeB, 6) == 0) {
//     memcpy(&NodeB, incomingData, sizeof(NodeB));
//     Serial.println("=== Data diterima dari Node B ===");

//     Serial.print("Suhu: ");
//     Serial.print(NodeB.temperature);
//     Serial.println(" °C");

//     Serial.print("Kelembapan: ");
//     Serial.print(NodeB.humidity);
//     Serial.println(" %");

//     Serial.print("Air Quality: ");
//     Serial.println(NodeB.airQuality);

//     Serial.print("Intensitas Cahaya: ");
//     Serial.println(NodeB.ldrValue);

//     Serial.print("Tekanan: ");
//     Serial.print(NodeB.pressure);
//     Serial.println(" hPa");

//     Serial.println("========================\n");

//   } else if(len == sizeof(ESP6) && memcmp(macAddr, macNodeC, 6) == 0){
//     memcpy(&NodeC, incomingData, sizeof(NodeC));
//     Serial.println("=== Data diterima dari Node C ===");
    
//     Serial.print("Suhu: ");
//     Serial.print(NodeC.temperature);
//     Serial.println(" °C");

//     Serial.print("Kelembapan: ");
//     Serial.print(NodeC.humidity);
//     Serial.println(" %");

//     Serial.print("Air Quality: ");
//     Serial.println(NodeC.airQuality);

//     Serial.print("Intensitas Cahaya: ");
//     Serial.println(NodeC.ldrValue);

//     Serial.print("Tekanan: ");
//     Serial.print(NodeC.pressure);
//     Serial.println(" hPa");
//   }else {
//     Serial.println("Data dari pengirim tidak dikenal.");
//   }
// }

// void setup() {
//   Serial.begin(115200);

//   // Mode WiFi Station
//   WiFi.mode(WIFI_STA);

//   // Inisialisasi ESP-NOW
//   if (esp_now_init() != ESP_OK) {
//     Serial.println("Error: Gagal menginisialisasi ESP-NOW");
//     while (true); // Berhenti jika inisialisasi gagal
//   }

//   // Mendaftarkan callback untuk menerima data
//   esp_now_register_recv_cb(OnDataRecv);

//   Serial.println("ESP-NOW Receiver di Node A Siap!");
// }

// void loop() {
//   // Periksa jika data telah diterima dan diproses
//   if (NodeB.temperature != 0 || NodeB.humidity != 0 || NodeB.airQuality != 0 || 
//       NodeB.ldrValue != 0 || NodeB.pressure != 0 && NodeC.temperature != 0 || NodeC.humidity != 0 || NodeC.airQuality != 0 || 
//       NodeC.ldrValue != 0 || NodeC.pressure != 0) {
    
//     // Anda dapat menambahkan proses lain jika perlu, misalnya mengupdate status atau LED indikator
//     Serial.println("Data terbaru diterima dan diproses.");
//   } else {
//     Serial.println("Menunggu data dari Node B...");
//   }

//   // Menunggu 1 detik sebelum melanjutkan
//   delay(10000);
// }


// ====== YANG UDAH SAMA FIREBSE ====== 

// #include <Arduino.h>
// #include <esp_now.h>
// #include <WiFi.h>
// #include <Firebase_ESP_Client.h>

// // Struktur data yang dikirim dari Node B dan Node C
// typedef struct {
//   float temperature;
//   float humidity;
//   int airQuality;
//   int ldrValue;
//   float pressure;
// } ESPData;

// // Data untuk Node B dan Node C
// ESPData NodeB;
// ESPData NodeC;

// // Alamat MAC ESP pengirim
// const uint8_t macNodeB[] = {0xD0, 0xEF, 0x76, 0x5B, 0xA4, 0x94};
// const uint8_t macNodeC[] = {0x94, 0xB5, 0x55, 0xF4, 0x97, 0xFC};

// // Firebase Configuration
// FirebaseConfig config;
// FirebaseAuth auth;
// FirebaseData fbdo;

// #define FIREBASE_HOST "https://tubesiot-7e54c-default-rtdb.asia-southeast1.firebasedatabase.app/"
// #define FIREBASE_AUTH "AIzaSyCGlgMId73P8gxU1otKm-N2XgN05CSB6Fs"

// const char* ssid = "Guhte";      
// const char* password = "Teguh1404"; 

// // Flags untuk menandai data diterima
// bool dataReceivedFromNodeB = false;
// bool dataReceivedFromNodeC = false;

// // Callback untuk menerima data

//   void OnDataRecv(const uint8_t *macAddr, const uint8_t *incomingData, int len) {
//   char macStr[18];
//   snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
//            macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);

//   Serial.printf("Data diterima dari: %s, panjang data: %d\n", macStr, len);
//   Serial.printf("Panjang data yang diharapkan: %d\n", sizeof(ESPData));

//   // Cek data mentah
//   Serial.print("Data mentah: ");
//   for (int i = 0; i < len; i++) {
//     Serial.printf("%02X ", incomingData[i]);
//   }
//   Serial.println();

//   if (len == sizeof(ESPData)) {
//     if (memcmp(macAddr, macNodeB, 6) == 0) {
//       memcpy(&NodeB, incomingData, sizeof(NodeB));
//       dataReceivedFromNodeB = true;
//       Serial.println("Data dari Node B diterima.");
//     } else if (memcmp(macAddr, macNodeC, 6) == 0) {
//       memcpy(&NodeC, incomingData, sizeof(NodeC));
//       dataReceivedFromNodeC = true;
//       Serial.println("Data dari Node C diterima.");
//     } else {
//       Serial.println("Alamat MAC tidak dikenal.");
//     }
//   } else {
//     Serial.println("Data diterima tetapi panjang tidak sesuai.");
//   }
// }

//   void connectToWiFiOnce() {
//   if (WiFi.status() != WL_CONNECTED) {
//     WiFi.begin(ssid, password);
//     Serial.println("Menghubungkan ke WiFi...");
//     while (WiFi.status() != WL_CONNECTED) {
//       delay(1000);
//       Serial.print(".");
//     }
//     Serial.println("\nWiFi terhubung.");
//   }
// }

// // Fungsi untuk memutuskan koneksi WiFi dengan cara yang lebih aman
// void disconnectWiFi() {
//   if (WiFi.status() == WL_CONNECTED) {
//     WiFi.disconnect(false); // Putuskan WiFi tanpa mematikan modul WiFi
//     Serial.println("WiFi terputus.");
//   } else {
//     Serial.println("WiFi sudah terputus.");
//   }
// }


// // Fungsi untuk mengirim data ke Firebase
// void sendDataToFirebase() {
//   if (dataReceivedFromNodeB) {
//     Serial.println("Mengirim data Node B ke Firebase...");
//     bool successB = true;
//     successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Temperature", NodeB.temperature);
//     successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Humidity", NodeB.humidity);
//     successB &= Firebase.RTDB.setInt(&fbdo, "/NodeB/AirQuality", NodeB.airQuality);
//     successB &= Firebase.RTDB.setInt(&fbdo, "/NodeB/LDR", NodeB.ldrValue);
//     successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Pressure", NodeB.pressure);

//     if (successB) {
//       Serial.println("Data Node B berhasil dikirim ke Firebase.");
//       dataReceivedFromNodeB = false;
//       delay(500);
//     } else {
//       Serial.println("Gagal mengirim data Node B ke Firebase.");
//       delay(500);
//     }
//   }

//   if (dataReceivedFromNodeC) {
//     Serial.println("Mengirim data Node C ke Firebase...");
//     bool successC = true;
//     successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Temperature", NodeC.temperature);
//     successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Humidity", NodeC.humidity);
//     successC &= Firebase.RTDB.setInt(&fbdo, "/NodeC/AirQuality", NodeC.airQuality);
//     successC &= Firebase.RTDB.setInt(&fbdo, "/NodeC/LDR", NodeC.ldrValue);
//     successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Pressure", NodeC.pressure);

//     if (successC) {
//       Serial.println("Data Node C berhasil dikirim ke Firebase.");
//       dataReceivedFromNodeC = false;
//       delay(500);
//     } else {
//       Serial.println("Gagal mengirim data Node C ke Firebase.");
//       delay(500);
//     }
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   connectToWiFiOnce();
//   // Mode WiFi Station untuk ESP-NOW
//   WiFi.mode(WIFI_AP_STA);

//   // Inisialisasi ESP-NOW
//   if (esp_now_init() != ESP_OK) {
//     Serial.println("Gagal menginisialisasi ESP-NOW.");
//     while (true);
//   }

//   esp_now_register_recv_cb(OnDataRecv);
//   Serial.println("ESP-NOW siap menerima data.");

//   // Konfigurasi Firebase
//   config.host = FIREBASE_HOST;
//   config.signer.tokens.legacy_token = FIREBASE_AUTH;
//   Firebase.begin(&config, &auth);
//   Serial.println("Konfigurasi Firebase selesai.");
// }

// void loop() {
//   sendDataToFirebase();
//   delay(500); 
// }

//======== DARI WA ==========

// #include <Arduino.h>
// #include <esp_now.h>
// #include <WiFi.h>
// #include <Firebase_ESP_Client.h>

// // Struktur data yang dikirim dari Node B dan Node C
// typedef struct {
//   float temperature;
//   float humidity;
//   int airQuality;
//   int ldrValue;
//   float pressure;
// } ESPData;

// // Data untuk Node B dan Node C
// ESPData NodeB;
// ESPData NodeC;

// // Alamat MAC ESP pengirim
// const uint8_t macNodeB[] = {0xD0, 0xEF, 0x76, 0x5B, 0xA4, 0x94};
// const uint8_t macNodeC[] = {0x94, 0xB5, 0x55, 0xF4, 0x97, 0xFC};

// // Firebase Configuration
// FirebaseConfig config;
// FirebaseAuth auth;
// FirebaseData fbdo;

// #define FIREBASE_HOST "https://monitoringcuaca-bd258-default-rtdb.firebaseio.com/"
// #define FIREBASE_AUTH "AIzaSyAWatQ61KLzxoXa1WQwkh8B2cYlAIGhxvU"

// const char* ssid = "sunniee";      // SSID WiFi
// const char* password = "sankenhua"; // Password WiFi

// // Flags untuk menandai data diterima
// bool dataReceivedFromNodeB = false;
// bool dataReceivedFromNodeC = false;

// // Callback untuk menerima data

//   void OnDataRecv(const uint8_t *macAddr, const uint8_t *incomingData, int len) {
//   char macStr[18];
//   snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
//            macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);

//   Serial.printf("Data diterima dari: %s, panjang data: %d\n", macStr, len);
//   Serial.printf("Panjang data yang diharapkan: %d\n", sizeof(ESPData));

//   // Cek data mentah
//   Serial.print("Data mentah: ");
//   for (int i = 0; i < len; i++) {
//     Serial.printf("%02X ", incomingData[i]);
//   }
//   Serial.println();

//   if (len == sizeof(ESPData)) {
//     if (memcmp(macAddr, macNodeB, 6) == 0) {
//       memcpy(&NodeB, incomingData, sizeof(NodeB));
//       dataReceivedFromNodeB = true;
//       Serial.println("Data dari Node B diterima.");
//     } else if (memcmp(macAddr, macNodeC, 6) == 0) {
//       memcpy(&NodeC, incomingData, sizeof(NodeC));
//       dataReceivedFromNodeC = true;
//       Serial.println("Data dari Node C diterima.");
//     } else {
//       Serial.println("Alamat MAC tidak dikenal.");
//     }
//   } else {
//     Serial.println("Data diterima tetapi panjang tidak sesuai.");
//   }
// }

// //Fungsi untuk menghubungkan ke WiFi
// void connectToWiFi() {
//   WiFi.begin(ssid, password);
//   Serial.println("Menghubungkan ke WiFi...");
//   while (WiFi.status() != WL_CONNECTED) {
//     delay(1000);
//     Serial.print(".");
//   }
//   Serial.println("\nWiFi terhubung.");
// }
//   // void connectToWiFiOnce() {
//   // if (WiFi.status() != WL_CONNECTED) {
//   //   WiFi.begin(ssid, password);
//   //   Serial.println("Menghubungkan ke WiFi...");
//   //   while (WiFi.status() != WL_CONNECTED) {
//   //     delay(1000);
//   //     Serial.print(".");
//   //   }
//   //   Serial.println("\nWiFi terhubung.");
//   // }
//   // }

// // Fungsi untuk memutuskan koneksi WiFi
// // Fungsi untuk memutuskan koneksi WiFi dengan cara yang lebih aman
// // void disconnectWiFi() {
// //   if (WiFi.status() == WL_CONNECTED) {
// //     WiFi.disconnect(false); // Putuskan WiFi tanpa mematikan modul WiFi
// //     Serial.println("WiFi terputus.");
// //   } else {
// //     Serial.println("WiFi sudah terputus.");
// //   }
// // }


// // Fungsi untuk mengirim data ke Firebase
// void sendDataToFirebase() {
//   if (dataReceivedFromNodeB) {
//     connectToWiFi(); // Koneksi WiFi sebelum mengirim
   
//     Serial.println("Mengirim data Node B ke Firebase...");
//     bool successB = true;
//     successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Temperature", NodeB.temperature);
//     successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Humidity", NodeB.humidity);
//     successB &= Firebase.RTDB.setInt(&fbdo, "/NodeB/AirQuality", NodeB.airQuality);
//     successB &= Firebase.RTDB.setInt(&fbdo, "/NodeB/LDR", NodeB.ldrValue);
//     successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Pressure", NodeB.pressure);

//     if (successB) {
//       Serial.println("Data Node B berhasil dikirim ke Firebase.");
//       dataReceivedFromNodeB = false;
//     } else {
//       Serial.println("Gagal mengirim data Node B ke Firebase.");
//     }

//     //disconnectWiFi(); // Putuskan koneksi WiFi
//     //Serial.println("WiFi sudah diputuskan setelah pengiriman data Node B.");
//   }

//   if (dataReceivedFromNodeC) {
//     //connectToWiFi(); // Koneksi WiFi sebelum mengirim
//     connectToWiFi();
//     Serial.println("Mengirim data Node C ke Firebase...");
//     bool successC = true;
//     successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Temperature", NodeC.temperature);
//     successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Humidity", NodeC.humidity);
//     successC &= Firebase.RTDB.setInt(&fbdo, "/NodeC/AirQuality", NodeC.airQuality);
//     successC &= Firebase.RTDB.setInt(&fbdo, "/NodeC/LDR", NodeC.ldrValue);
//     successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Pressure", NodeC.pressure);

//     if (successC) {
//       Serial.println("Data Node C berhasil dikirim ke Firebase.");
//       dataReceivedFromNodeC = false;
//     } else {
//       Serial.println("Gagal mengirim data Node C ke Firebase.");
//     }

//     //disconnectWiFi(); // Putuskan koneksi WiFi
//     //Serial.println("WiFi sudah diputuskan setelah pengiriman data Node C.");
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   //connectToWiFi(); 
//   //connectToWiFiOnce();
//   // Mode WiFi Station untuk ESP-NOW
//   WiFi.mode(WIFI_AP_STA);

//   // Inisialisasi ESP-NOW
//   if (esp_now_init() != ESP_OK) {
//     Serial.println("Gagal menginisialisasi ESP-NOW.");
//     while (true);
//   }

//   esp_now_register_recv_cb(OnDataRecv);
//   Serial.println("ESP-NOW siap menerima data.");

//   // Konfigurasi Firebase
//   config.host = FIREBASE_HOST;
//   config.signer.tokens.legacy_token = FIREBASE_AUTH;
//   Firebase.begin(&config, &auth);
//   Serial.println("Konfigurasi Firebase selesai.");
// }

// void loop() {
//   sendDataToFirebase();
//   delay(500); // Tunggu sebentar sebelum iterasi berikutnya
// }

// =================================================================================================================================
// #include <Arduino.h>
// #include <esp_now.h>
// #include <WiFi.h>
// #include <Firebase_ESP_Client.h>

// // Struktur data yang dikirim dari Node B dan Node C
// typedef struct {
//   float temperature;
//   float humidity;
//   int airQuality;
//   int ldrValue;
//   float pressure;
// } ESPData;

// // Data untuk Node B dan Node C
// ESPData NodeB;
// ESPData NodeC;

// // Alamat MAC ESP pengirim
// const uint8_t macNodeB[] = {0xD0, 0xEF, 0x76, 0x5B, 0xA4, 0x94};
// const uint8_t macNodeC[] = {0x94, 0xB5, 0x55, 0xF4, 0x97, 0xFC};

// // Firebase Configuration
// FirebaseConfig config;
// FirebaseAuth auth;
// FirebaseData fbdo;

// #define FIREBASE_HOST "https://monitoringcuaca-bd258-default-rtdb.firebaseio.com/"
// #define FIREBASE_AUTH "AIzaSyAWatQ61KLzxoXa1WQwkh8B2cYlAIGhxvU"

// const char* ssid = "sunniee";      // SSID WiFi
// const char* password = "sankenhua"; // Password WiFi

// // Flags untuk menandai data diterima
// bool dataReceivedFromNodeB = false;
// bool dataReceivedFromNodeC = false;

// // Callback untuk menerima data

//   void OnDataRecv(const uint8_t *macAddr, const uint8_t *incomingData, int len) {
//   char macStr[18];
//   snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
//            macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);

//   Serial.printf("Data diterima dari: %s, panjang data: %d\n", macStr, len);
//   Serial.printf("Panjang data yang diharapkan: %d\n", sizeof(ESPData));

//   // Cek data mentah
//   Serial.print("Data mentah: ");
//   for (int i = 0; i < len; i++) {
//     Serial.printf("%02X ", incomingData[i]);
//   }
//   Serial.println();

//   if (len == sizeof(ESPData)) {
//     if (memcmp(macAddr, macNodeB, 6) == 0) {
//       memcpy(&NodeB, incomingData, sizeof(NodeB));
//       dataReceivedFromNodeB = true;
//       Serial.println("Data dari Node B diterima.");
//     } else if (memcmp(macAddr, macNodeC, 6) == 0) {
//       memcpy(&NodeC, incomingData, sizeof(NodeC));
//       dataReceivedFromNodeC = true;
//       Serial.println("Data dari Node C diterima.");
//     } else {
//       Serial.println("Alamat MAC tidak dikenal.");
//     }
//   } else {
//     Serial.println("Data diterima tetapi panjang tidak sesuai.");
//   }
// }

// // Fungsi untuk menghubungkan ke WiFi
// // void connectToWiFi() {
// //   WiFi.begin(ssid, password);
// //   Serial.println("Menghubungkan ke WiFi...");
// //   while (WiFi.status() != WL_CONNECTED) {
// //     delay(1000);
// //     Serial.print(".");
// //   }
// //   Serial.println("\nWiFi terhubung.");

//   void connectToWiFiOnce() {
//   if (WiFi.status() != WL_CONNECTED) {
//     WiFi.begin(ssid, password);
//     Serial.println("Menghubungkan ke WiFi...");
//     while (WiFi.status() != WL_CONNECTED) {
//       delay(1000);
//       Serial.print(".");
//     }
//     Serial.println("\nWiFi terhubung.");
//   }
// }

// // Fungsi untuk memutuskan koneksi WiFi
// // Fungsi untuk memutuskan koneksi WiFi dengan cara yang lebih aman
// void disconnectWiFi() {
//   if (WiFi.status() == WL_CONNECTED) {
//     WiFi.disconnect(false); // Putuskan WiFi tanpa mematikan modul WiFi
//     Serial.println("WiFi terputus.");
//   } else {
//     Serial.println("WiFi sudah terputus.");
//   }
// }


// // Fungsi untuk mengirim data ke Firebase
// void sendDataToFirebase() {
//   if (dataReceivedFromNodeB) {
//     //connectToWiFi(); // Koneksi WiFi sebelum mengirim
//     Serial.println("Mengirim data Node B ke Firebase...");
//     bool successB = true;
//     successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Temperature", NodeB.temperature);
//     successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Humidity", NodeB.humidity);
//     successB &= Firebase.RTDB.setInt(&fbdo, "/NodeB/AirQuality", NodeB.airQuality);
//     successB &= Firebase.RTDB.setInt(&fbdo, "/NodeB/LDR", NodeB.ldrValue);
//     successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Pressure", NodeB.pressure);

//     if (successB) {
//       Serial.println("Data Node B berhasil dikirim ke Firebase.");
//       dataReceivedFromNodeB = false;
//     } else {
//       Serial.println("Gagal mengirim data Node B ke Firebase.");
//     }

//     //disconnectWiFi(); // Putuskan koneksi WiFi
//     //Serial.println("WiFi sudah diputuskan setelah pengiriman data Node B.");
//   }

//   if (dataReceivedFromNodeC) {
//     //connectToWiFi(); // Koneksi WiFi sebelum mengirim
//     Serial.println("Mengirim data Node C ke Firebase...");
//     bool successC = true;
//     successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Temperature", NodeC.temperature);
//     successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Humidity", NodeC.humidity);
//     successC &= Firebase.RTDB.setInt(&fbdo, "/NodeC/AirQuality", NodeC.airQuality);
//     successC &= Firebase.RTDB.setInt(&fbdo, "/NodeC/LDR", NodeC.ldrValue);
//     successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Pressure", NodeC.pressure);

//     if (successC) {
//       Serial.println("Data Node C berhasil dikirim ke Firebase.");
//       dataReceivedFromNodeC = false;
//     } else {
//       Serial.println("Gagal mengirim data Node C ke Firebase.");
//     }

//    // disconnectWiFi(); // Putuskan koneksi WiFi
//     //Serial.println("WiFi sudah diputuskan setelah pengiriman data Node C.");
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   connectToWiFiOnce();
//   // Mode WiFi Station untuk ESP-NOW
//   WiFi.mode(WIFI_AP_STA);

//   // Inisialisasi ESP-NOW
//   if (esp_now_init() != ESP_OK) {
//     Serial.println("Gagal menginisialisasi ESP-NOW.");
//     while (true);
//   }

//   esp_now_register_recv_cb(OnDataRecv);
//   Serial.println("ESP-NOW siap menerima data.");

//   // Konfigurasi Firebase
//   config.host = FIREBASE_HOST;
//   config.signer.tokens.legacy_token = FIREBASE_AUTH;
//   Firebase.begin(&config, &auth);
//   Serial.println("Konfigurasi Firebase selesai.");
// }

// void loop() {
//   sendDataToFirebase();
//   delay(500); // Tunggu sebentar sebelum iterasi berikutnya
// }

//===========================================================================================

#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <Firebase_ESP_Client.h>

// Struktur data yang dikirim dari Node B dan Node C
typedef struct {
  float temperature;
  float humidity;
  int airQuality;
  int ldrValue;
  float pressure;
} ESPData;

// Data untuk Node B dan Node C
ESPData NodeB;
ESPData NodeC;

// Alamat MAC ESP pengirim
const uint8_t macNodeB[] = {0xD0, 0xEF, 0x76, 0x5B, 0xA4, 0x94};
const uint8_t macNodeC[] = {0x94, 0xB5, 0x55, 0xF4, 0x97, 0xFC};

// Firebase Configuration
FirebaseConfig config;
FirebaseAuth auth;
FirebaseData fbdo;

#define FIREBASE_HOST "https://monitoringcuaca-bd258-default-rtdb.firebaseio.com/"
#define FIREBASE_AUTH "AIzaSyAWatQ61KLzxoXa1WQwkh8B2cYlAIGhxvU"

const char* ssid = "sunniee";      // SSID WiFi
const char* password = "sankenhua"; // Password WiFi

// Flags untuk menandai data diterima
bool dataReceivedFromNodeB = false;
bool dataReceivedFromNodeC = false;

// Waktu untuk pengiriman berikutnya
unsigned long previousMillis = 0;
const long interval = 5000; // Interval pengiriman data (ms)

// Callback untuk menerima data
void OnDataRecv(const uint8_t *macAddr, const uint8_t *incomingData, int len) {
  char macStr[18];
  snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
           macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);

  Serial.printf("Data diterima dari: %s, panjang data: %d\n", macStr, len);

  if (len == sizeof(ESPData)) {
    if (memcmp(macAddr, macNodeB, 6) == 0) {
      memcpy(&NodeB, incomingData, sizeof(NodeB));
      dataReceivedFromNodeB = true;
      Serial.println("Data dari Node B diterima.");
    } else if (memcmp(macAddr, macNodeC, 6) == 0) {
      memcpy(&NodeC, incomingData, sizeof(NodeC));
      dataReceivedFromNodeC = true;
      Serial.println("Data dari Node C diterima.");
    } else {
      Serial.println("Alamat MAC tidak dikenal.");
    }
  } else {
    Serial.println("Data diterima tetapi panjang tidak sesuai.");
  }
}

// Fungsi untuk menghubungkan ke WiFi
void connectToWiFi() {
  WiFi.begin(ssid, password);
  Serial.println("Menghubungkan ke WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nWiFi terhubung.");
}

// Fungsi untuk mengirim data ke Firebase
void sendDataToFirebase() {
  if (dataReceivedFromNodeB) {
    Serial.println("Mengirim data Node B ke Firebase...");
    bool successB = true;
    successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Temperature", NodeB.temperature);
    successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Humidity", NodeB.humidity);
    successB &= Firebase.RTDB.setInt(&fbdo, "/NodeB/AirQuality", NodeB.airQuality);
    successB &= Firebase.RTDB.setInt(&fbdo, "/NodeB/LDR", NodeB.ldrValue);
    successB &= Firebase.RTDB.setFloat(&fbdo, "/NodeB/Pressure", NodeB.pressure);

    if (successB) {
      Serial.println("Data Node B berhasil dikirim ke Firebase.");
      dataReceivedFromNodeB = false;
    } else {
      Serial.println("Gagal mengirim data Node B ke Firebase.");
    }
  }

  if (dataReceivedFromNodeC) {
    Serial.println("Mengirim data Node C ke Firebase...");
    bool successC = true;
    successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Temperature", NodeC.temperature);
    successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Humidity", NodeC.humidity);
    successC &= Firebase.RTDB.setInt(&fbdo, "/NodeC/AirQuality", NodeC.airQuality);
    successC &= Firebase.RTDB.setInt(&fbdo, "/NodeC/LDR", NodeC.ldrValue);
    successC &= Firebase.RTDB.setFloat(&fbdo, "/NodeC/Pressure", NodeC.pressure);

    if (successC) {
      Serial.println("Data Node C berhasil dikirim ke Firebase.");
      dataReceivedFromNodeC = false;
    } else {
      Serial.println("Gagal mengirim data Node C ke Firebase.");
    }
  }
}

void setup() {
  Serial.begin(115200);
  connectToWiFi();

  // Mode WiFi Station untuk ESP-NOW
  WiFi.mode(WIFI_AP_STA);

  // Inisialisasi ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Gagal menginisialisasi ESP-NOW.");
    while (true);
  }

  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("ESP-NOW siap menerima data.");

  // Konfigurasi Firebase
  config.host = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;
  Firebase.begin(&config, &auth);
  Serial.println("Konfigurasi Firebase selesai.");
}

void loop() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    sendDataToFirebase();
  }
}
