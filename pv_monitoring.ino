#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"
#include "DHT.h"

// === WiFi ===
#define WIFI_SSID "Manpartajich"
#define WIFI_PASSWORD "kh200316"

// === DHT ===
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// === Firebase ===
#define API_KEY "AIzaSyANp0qAAotnP9v0-21y8RfN9uI29aYWUyQ"
#define DATABASE_URL "https://photo-e98d3-default-rtdb.europe-west1.firebasedatabase.app/"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// === Capteurs ===
const int ldrPin = 35;
const int currentPin = 34;
const int voltagePin = 32;

// === Calibration ACS712 ===
float ACS712_offset = 1.65;              // sera calibré automatiquement
const float ACS712_sensitivity = 0.185;  // V/A pour ACS712-5A

// === Pont diviseur de tension ===
const float voltageDividerRatio = 11.0;  // à ajuster selon ton montage

unsigned long sendDataPrevMillis = 0;

// === Calibration Offset du capteur de courant ===
float calibrateACSOffset(int pin) {
  long sum = 0;
  const int samples = 500;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(pin);
    delay(1);
  }
  float avg = sum / (float)samples;
  float voltage = avg * (3.3 / 4095.0);
  return voltage;
}

float readCurrent() {
  const int samples = 100;
  float sumVoltage = 0;
  for (int i = 0; i < samples; i++) {
    int raw = analogRead(currentPin);
    float voltage = raw * (3.3 / 4095.0);
    sumVoltage += voltage;
    delay(1);
  }
  float avgVoltage = sumVoltage / samples;
  float current = (avgVoltage - ACS712_offset) / ACS712_sensitivity;
  if (abs(current) < 0.05) current = 0; // filtre bruit
  return current;
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  // Connexion WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("🔌 Connexion WiFi en cours");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\n✅ Connecté au WiFi : " + WiFi.localIP().toString());

  // Calibration offset ACS712
  Serial.println("⚙ Calibration du capteur de courant...");
  ACS712_offset = calibrateACSOffset(currentPin);
  Serial.print("🔧 Offset ACS712 = "); Serial.println(ACS712_offset, 3);

  // Configuration Firebase
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  config.token_status_callback = tokenStatusCallback;

  // Authentification anonyme
  if (Firebase.signUp(&config, &auth, "", "")) {
    Serial.println("✅ Authentification Firebase réussie");
  } else {
    Serial.printf("❌ Erreur Firebase : %s\n", config.signer.signupError.message.c_str());
  }

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {
  if (Firebase.ready() && (millis() - sendDataPrevMillis >= 5000 || sendDataPrevMillis == 0)) {
    sendDataPrevMillis = millis();

    // Lecture capteurs
    int ldrValue = analogRead(ldrPin);
    float current = readCurrent();

    int voltageRaw = analogRead(voltagePin);
    float voltageMeasured = voltageRaw * (3.3 / 4095.0) * voltageDividerRatio;

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    // Affichage série
    Serial.println("📊 === Données ===");
    Serial.print("☀ Irradiation (ldr): "); Serial.println(ldrValue);
    Serial.print("⚡ Courant (A): "); Serial.println(current, 3);
    Serial.print("🔋 Tension (V): "); Serial.println(voltageMeasured, 2);
    Serial.print("🌡 Température (°C): "); Serial.println(temperature, 1);
    Serial.print("💧 Humidité (%): "); Serial.println(humidity, 1);
    Serial.println("=====================");

    // Envoi Firebase
    String timestamp = String(millis());
    String basePath = "data/" + timestamp + "/";

    Firebase.RTDB.setInt(&fbdo, basePath + "irradiation", ldrValue);
    Firebase.RTDB.setFloat(&fbdo, basePath + "courant", current);
    Firebase.RTDB.setFloat(&fbdo, basePath + "tension", voltageMeasured);
    Firebase.RTDB.setFloat(&fbdo, basePath + "temperature", temperature);
    Firebase.RTDB.setFloat(&fbdo, basePath + "humidite", humidity);
  }
}
