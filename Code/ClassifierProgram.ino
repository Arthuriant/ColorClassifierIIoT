#include <FB_Const.h>
#include <FB_Error.h>
#include <FB_Network.h>
#include <FB_Utils.h>
#include <Firebase.h>
#include <FirebaseFS.h>
#include <Firebase_ESP_Client.h>
#include <DHT.h>                // Library for DHT11
#include <ESP8266WiFi.h>        // Library for ESP8266WiFI

// DHT11 Config
#define DHTPIN D4              // NodeMCU Pin used for DHT11 Data
#define DHTTYPE DHT11           // DHT11 Sensor Type
DHT dht(DHTPIN, DHTTYPE);

// Firebase & WiFi Config
#define FB_HOST "https://streamdht11-default-rtdb.firebaseio.com/"
#define FB_AUTH "R38cAwVS5qkSWA8UTmyruzH5lFu9sMUWhGj5A3Z7"
#define WIFI_SSID "flous"
#define WIFI_PASS "miftah102030"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  Serial.begin(115200);          // Start and configure Serial Communication (via COM port)
  
  WiFi.begin(WIFI_SSID, WIFI_PASS);  // Start communication with Access Point
  Serial.print("Connecting to ");
  Serial.print(WIFI_SSID);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();
  Serial.print("Connected to ");
  Serial.println(WIFI_SSID);
  Serial.print("IP Address is: ");
  Serial.println(WiFi.localIP());  // Display local IP address

  // Assign Firebase credentials and configuration
  config.host = FB_HOST;
  config.signer.tokens.legacy_token = FB_AUTH;
  Firebase.begin(&config, &auth);

  dht.begin();                     // Initialize DHT11 sensor
}

void loop() {
  float h = dht.readHumidity();    // Reading humidity
  float t = dht.readTemperature(); // Reading temperature as Celsius
  
  if (isnan(h) || isnan(t)) {      // Check for read errors
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  Serial.print("Humidity: ");
  Serial.print(h);
  Serial.print("% Temperature: ");
  Serial.print(t);
  Serial.println("°C");

  String fireH = String(h) + "%";  // Convert float humidity to string
  String fireT = String(t) + "°C"; // Convert float temperature to string

  if (Firebase.ready()) {
    if (Firebase.RTDB.setString(&fbdo, "/Humidity", fireH)) {
      Serial.println("Humidity updated successfully.");
    } else {
      Serial.println("Failed to update Humidity: " + fbdo.errorReason());
    }

    if (Firebase.RTDB.setString(&fbdo, "/Temperature", fireT)) {
      Serial.println("Temperature updated successfully.");
    } else {
      Serial.println("Failed to update Temperature: " + fbdo.errorReason());
    }
  }
  delay(2000);
}