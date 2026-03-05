#include <DHT.h>
#include <DallasTemperature.h>
#include <OneWire.h>

#define DHTPIN 16
#define DHTTYPE DHT22
#define ONE_WIRE_BUS 4

DHT dht(DHTPIN, DHTTYPE);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

void setup() {
    Serial.begin(115200);
    delay(2000); // let sensors stabilize
    dht.begin();
    sensors.begin();
}

void loop() {
    static unsigned long lastRead = 0;
    const unsigned long interval = 2000; // ms

    if (millis() - lastRead >= interval) {
        lastRead = millis();

        /* ---- DHT22 ---- */
        float humidity = dht.readHumidity();
        float tempDHT = dht.readTemperature(); // Celsius

        if (isnan(humidity) || isnan(tempDHT)) {
            Serial.println("DHT22 read failed");
        } else {
            Serial.printf("DHT22  | T = %.2f C  H = %.2f %%\n", tempDHT, humidity);
            Serial.println();
        }

        /* ---- DS18B20 ---- */
        sensors.requestTemperatures(); // start conversion
        float tempDallas = sensors.getTempCByIndex(0);

        if (tempDallas == DEVICE_DISCONNECTED_C) {
            Serial.println("DS not detected");
        } else {
            Serial.printf("DS | T = %.2f C\n", tempDallas);
            Serial.println();
        }
        Serial.println("---------");
    }
}