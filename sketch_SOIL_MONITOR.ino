
#include <DHT.h>

// Sensor Pins
#define SOIL_PIN A0
#define LDR_PIN 2
#define DHT_PIN 3
#define DHT_TYPE DHT11

// Output Pins
#define LED_PIN 8
#define BUZZER_PIN 9

// Soil Moisture Threshold
#define SOIL_DRY_VALUE 600

// DHT11 Object
DHT dht(DHT_PIN, DHT_TYPE);

void setup() {

  pinMode(LDR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);

  dht.begin();
}

void loop() {

  // Read Soil Moisture Sensor
  int soilValue = analogRead(SOIL_PIN);

  // Read LDR Module
  int ldrValue = digitalRead(LDR_PIN);

  // Read DHT11 Sensor
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  Serial.print("Soil Moisture: ");
  Serial.println(soilValue);

  // Soil Monitoring
  if (soilValue > SOIL_DRY_VALUE) {

    Serial.println("Soil is Dry - Water Required");

    digitalWrite(BUZZER_PIN, HIGH);
  }
  else {

    Serial.println("Soil is Moist - Plant is Healthy");

    digitalWrite(BUZZER_PIN, LOW);
  }

  // Automatic Light Control
  if (ldrValue == LOW) {

    digitalWrite(LED_PIN, HIGH);

    Serial.println("Darkness Detected - LED ON");
  }
  else {

    digitalWrite(LED_PIN, LOW);

    Serial.println("Light Detected - LED OFF");
  }

  // Temperature and Humidity Monitoring
  if (isnan(temperature) || isnan(humidity)) {

    Serial.println("DHT11 Sensor Error");
  }
  else {

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  }

  Serial.println("----------------------");

  delay(2000);
}
