#include <WiFi.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include "DHT.h"

#define WLAN_SSID       "Harsh"
#define WLAN_PASS       "Harshu@7040"


#define AIO_SERVER      "io.adafruit.com"
#define AIO_SERVERPORT  1883
#define AIO_USERNAME    "harsh7040"
#define AIO_KEY         "aio_rdWG83VvhpwDMzTXQDhiAFWGIeXZ"


#define DHTPIN 4
#define DHTTYPE DHT11

WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);

Adafruit_MQTT_Publish tempFeed = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/temperature");
Adafruit_MQTT_Publish humFeed  = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/humidity");

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  delay(10);

  Serial.println("Connecting to WiFi...");
  WiFi.begin(WLAN_SSID, WLAN_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  dht.begin();
}

void loop() {

  while (!mqtt.connected()) {
    Serial.println("Connecting to MQTT...");
    
    if (mqtt.connect()) {
      Serial.println("MQTT Connected!");
    } else {
      Serial.print("Failed: ");
      Serial.println(mqtt.connectErrorString(mqtt.connect()));
      delay(2000);
    }
  }

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  Serial.print("Temp: ");
  Serial.println(temp);

  Serial.print("Humidity: ");
  Serial.println(hum);

  if (!isnan(temp) && !isnan(hum)) {
    tempFeed.publish(temp);
    humFeed.publish(hum);
    Serial.println("Data Sent to Adafruit IO!");
  } else {
    Serial.println("Sensor Error!");
  }

  delay(5000);
}
