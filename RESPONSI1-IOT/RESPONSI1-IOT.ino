#include <DHT.h>
#include <ESP8266WiFi.h>

/**************************************************
   Program Sensor LDR + DHT22 + WiFi ESP8266
   WiFi : GEDUNG B - WPA
   Password : 123123123
**************************************************/

// ====== PIN SENSOR ======
#define DHTPIN 12         // GPIO12 = D6 (Wemos D1 Mini)
#define DHTTYPE DHT22
#define LDR_PIN A0        // LDR harus di pin A0 (ADC)

// ====== WIFI ======
const char* ssid = "GEDUNG B - WPA";
const char* password = "123123123";

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();

  Serial.println("\n🌟 Sistem Sensor ESP8266 Siap Digunakan!");

  // ====== KONEKSI WIFI ======
  Serial.println("📡 Menghubungkan ke WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n✅ WiFi Terhubung!");
  Serial.print("📌 IP Address: ");
  Serial.println(WiFi.localIP());

  Serial.print("🔖 MAC Address: ");
  Serial.println(WiFi.macAddress());

  delay(1500);
}

void loop() {

  // ====== Baca DHT ======
  float suhu = dht.readTemperature();
  float kelembapan = dht.readHumidity();

  if (isnan(suhu) || isnan(kelembapan)) {
    Serial.println("⚠ Gagal membaca data dari sensor DHT22!");
    delay(2000);
    return;
  }

  // ====== Baca LDR ======
  int ldrValue = analogRead(LDR_PIN); // 0-1023

  Serial.println("============================");
  Serial.println("📊 DATA SENSOR ESP8266:");

  Serial.print("🌡 Suhu: ");
  Serial.print(suhu);
  Serial.println(" °C");

  Serial.print("💧 Kelembapan: ");
  Serial.print(kelembapan);
  Serial.println(" %");

  Serial.print("💡 Cahaya (0–1023): ");
  Serial.println(ldrValue);

  // ====== LOGIKA TERANG / GELAP ======
  if (ldrValue < 600) {     // ambang batas cahaya
    Serial.println("🌞 Kondisi: TERANG");
  } else {
    Serial.println("🌙 Kondisi: GELAP");
  }

  Serial.println("============================\n");
  delay(2000);
}