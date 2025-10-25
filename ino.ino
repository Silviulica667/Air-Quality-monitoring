#include <DHT.h>

#define DHTPIN A4       // Pinul digital conectat la DHT
#define DHTTYPE DHT11  // sau DHT11

DHT dht(DHTPIN, DHTTYPE);

#define MQ2_AO   A0
#define MQ6_AO   A1
#define MQ9_AO   A2
#define MQ135_AO A3

void setup() {
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  // Citire senzori gaz
  int mq2_A   = analogRead(MQ2_AO);
  int mq6_A   = analogRead(MQ6_AO);
  int mq9_A   = analogRead(MQ9_AO);
  int mq135_A = analogRead(MQ135_AO);

  // Citire DHT
  float temperature = dht.readTemperature(); // °C
  float humidity    = dht.readHumidity();    // %

  // Verificare citire validă
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Trimitere CSV: MQ2,MQ6,MQ9,MQ135,Temp,Humidity
  Serial.print(mq2_A);   Serial.print(",");
  Serial.print(mq6_A);   Serial.print(",");
  Serial.print(mq9_A);   Serial.print(",");
  Serial.print(mq135_A); Serial.print(",");
  Serial.print(temperature); Serial.print(",");
  Serial.println(humidity);

  delay(500);
}
