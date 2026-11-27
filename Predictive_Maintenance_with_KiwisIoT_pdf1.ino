
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>
#include <DHT.h>

// WiFi Details
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// Your Kiwi IoT Dashboard ID
const char* topic = "dash_1795674891703";

// DHT11 Sensor
#define DHTPIN D3
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Vibration Sensor
#define VIBRATION_PIN D5

// Kiwi IoT
KiwisIoT kiwisiot(ssid, pass, topic);

unsigned long previousMillis = 0;

void setup() {

  Serial.begin(115200);

  dht.begin();

  pinMode(VIBRATION_PIN, INPUT);

  Serial.println();
  Serial.println("PREDICTIVE MAINTENANCE SYSTEM");

  Serial.println("Connecting to Kiwi IoT...");

  kiwisiot.begin();

  Serial.println("System Started!");
}

void loop() {

  kiwisiot.run();

  if (millis() - previousMillis >= 3000) {

    previousMillis = millis();

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    int vibration = digitalRead(VIBRATION_PIN);

    Serial.println("-------------------------");

    if (!isnan(temperature) && !isnan(humidity)) {

      Serial.print("Temperature: ");
      Serial.println(temperature);

      Serial.print("Humidity: ");
      Serial.println(humidity);

      // Channel 0 - Temperature
      kiwisiot.send("0", String(temperature));

      // Channel 1 - Humidity
      kiwisiot.send("1", String(humidity));
    }
    else {
      Serial.println("DHT11 Sensor Error!");
    }

    // Channel 2 - Vibration
    int vibrationStatus = (vibration == LOW) ? 1 : 0;

    kiwisiot.send("2", String(vibrationStatus));

    if (vibrationStatus == 1 ||
        (!isnan(temperature) && temperature > 40)) {

      Serial.println("Machine: WARNING");

      // Channel 3 - Machine Alert
      kiwisiot.send("3", "1");
    }
    else if (!isnan(temperature)) {

      Serial.println("Machine: HEALTHY");

      kiwisiot.send("3", "0");
    }

    Serial.println("Data sent to Kiwi IoT!");
    Serial.println("-------------------------");
  }
}
