#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_PIN 4          // DS18B20 DATA bacagi -> GPIO 4

OneWire oneWire(ONE_WIRE_PIN);
DallasTemperature sensors(&oneWire);

unsigned long sonOkuma = 0;     // son olcumun zamani (ms)

void setup() {
  Serial.begin(115200);
  sensors.begin();

  Serial.println("DS18B20 okuma basladi");
  if (sensors.getDeviceCount() == 0) {
    Serial.println("HATA: Sensor bulunamadi! Kablo ve 4.7k direnci kontrol et.");
  }
}

void loop() {
  unsigned long simdi = millis();

  if (simdi - sonOkuma >= 1000) {
    sonOkuma = simdi;

    sensors.requestTemperatures();
    float sicaklik = sensors.getTempCByIndex(0);

    Serial.print(simdi);
    Serial.print(" ms | ");

    if (sicaklik == DEVICE_DISCONNECTED_C) {
      Serial.println("HATA: Sensor okunamadi!");
    } else {
      Serial.print("Sicaklik: ");
      Serial.print(sicaklik, 2);
      Serial.println(" C");
    }
  }
}
