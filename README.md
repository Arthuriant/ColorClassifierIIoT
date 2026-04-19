# Sistem Pemantauan dan Klasifikasi Box Cerdas Berbasis IIoT
<img width="714" height="540" alt="image" src="https://github.com/user-attachments/assets/bff2ab1b-78bd-42a1-839c-f6b9a4f674ae" />

## 📌 Deskripsi Projek
Projek ini merupakan purwarupa (prototype) sistem *Industrial Internet of Things* (IIoT) berupa konveyor otomatis yang dirancang untuk mendeteksi, menghitung, dan mengklasifikasikan box berdasarkan warna (Hitam dan Putih). Sistem ini terintegrasi secara *real-time* dengan *database cloud* untuk menampilkan data metrik pemantauan produk langsung ke antarmuka pengguna, memfasilitasi visibilitas logistik dan otomasi industri.

## ✨ Fitur Utama
* **Deteksi Otomatis & Klasifikasi:** Menggunakan sensor inframerah untuk mengidentifikasi keberadaan barang di konveyor sekaligus membedakan antara box berwarna hitam dan putih (berdasarkan tingkat refleksi cahaya).
* **Otomasi Konveyor:** Pengendalian laju penggerak konveyor menggunakan motor DC untuk menyalurkan barang ke titik penyortiran.
* **Real-time Database Synchronization:** Metrik jumlah barang (Total Masuk, Hitam, dan Putih) diunggah dan diperbarui secara instan ke *server cloud*.
* **Dashboard Monitoring:** Antarmuka digital (UI) interaktif yang menampilkan laporan akumulasi barang masuk bagi *user*.

## 🛠️ Tech Stack & Komponen
Projek ini dibangun menggunakan integrasi perangkat keras dan perangkat lunak berikut:

**Hardware:**
* NodeMCU V3 (ESP8266) - *Microcontroller & Modul WiFi*
* 3x Sensor Infrared (IR Obstacle) - *Sensor deteksi dan warna*
* 2x Motor DC - *Aktuator penggerak konveyor*
* L298N Motor Driver - *Modul pengontrol arus motor*
* Baterai AA Pack - *Catu daya eksternal untuk motor*

**Software & Cloud:**
* C++ / Arduino IDE - *Firmware ESP8266*
* Firebase Realtime Database - *Backend / Database Server*
* Frontend UI App - *Aplikasi antarmuka pemantauan*

## 🏗️ Arsitektur Sistem
<img width="524" height="525" alt="image" src="https://github.com/user-attachments/assets/d9bd3e50-d9df-497d-a0bf-bcfd9a9ca1b7" />

Sistem ini beroperasi dengan alur kerja (pipeline) sebagai berikut:
1.  **Input Data:** 3 buah sensor inframerah membaca kondisi di atas konveyor. Sensor menangkap pantulan cahaya untuk membedakan box putih (memantulkan cahaya) dan box hitam (menyerap cahaya).
2.  **Pemrosesan Lokal (Edge):** ESP8266 mengolah data dari sensor dan mengeksekusi logika penyortiran dengan mengirimkan sinyal kendali ke modul L298N. L298N kemudian menggerakkan Motor 1 dan Motor 2 untuk proses laju material.
3.  **Transmisi IoT:** ESP8266 terkoneksi ke jaringan WiFi lokal dan melakukan HTTP/Socket request untuk mengirimkan *payload* data (hitungan barang) menuju Firebase Realtime Database.
4.  **Data Visualization:** *User Interface* melakukan *listening/fetching* ke layanan Firebase dan memperbarui tampilan *dashboard* secara dinamis sesuai data terbaru.

## 🔌 Rangkaian Kelistrikan (Wiring)
<img width="788" height="534" alt="image" src="https://github.com/user-attachments/assets/d0cd15be-3b10-4376-9aca-5659f5cd71a7" />

Topologi dasar kelistrikan purwarupa:
* **Motor Driver (L298N):** Pin kendali (IN1, IN2, IN3, IN4) dihubungkan ke pin digital (GPIO) NodeMCU. Output (OUT1-OUT4) terhubung ke masing-masing Motor DC.
* **Sensor Inframerah:** Pin VCC terhubung ke 3V3, GND ke GND, dan pin Data (OUT) terhubung ke pin input digital NodeMCU.
* **Catu Daya:** Modul L298N disuplai tegangannya secara terpisah melalui *battery pack* agar arus untuk motor cukup, sementara pin GND *driver* disatukan (*common ground*) dengan pin GND NodeMCU.

## 🚀 Instalasi & Konfigurasi
1.  **Kloning Repositori Ini**

2.  **Konfigurasi Firebase**
    * Buat projek baru di [Firebase Console](https://console.firebase.google.com/).
    * Buat *Realtime Database* dan atur *Rules* untuk mengizinkan akses baca/tulis (`".read": true, ".write": true`) selama masa *development*.
    * Salin `FIREBASE_HOST` (URL Database) dan `FIREBASE_AUTH` (Database Secret).

3.  **Flash Firmware (ESP8266)**
    * Buka file *ClassifierProgram* pada folder code menggunakan Arduino IDE.
    * Pastikan library `ESP8266WiFi` dan `Firebase_ESP8266` sudah terpasang.
    * Sesuaikan kredensial koneksi:
        ```cpp
        #define FB_HOST "url-firebase-anda.firebaseio.com"
        #define FB_AUTH  "secret-key-firebase-anda"
        #define WIFI_SSID "nama-wifi-anda"
        #define WIFI_PASS "password-wifi-anda"
        ```
    * *Upload* program ke NodeMCU.

4.  **Menjalankan Antarmuka (UI)**
    * Masuk ke direktori Appliaction
    * Unduh Monitoring_Manufacturing.aia
    * Import Monitoring_Manufacturing.aia pada kodular https://creator.kodular.io/
    * Ganti Firebase URL dengan url firebase anda

## 📸 Pratinjau Tampilan Aplikasi
<img width="269" height="542" alt="image" src="https://github.com/user-attachments/assets/b276ca8a-a517-4b3d-9451-fe852b6d4428" />

