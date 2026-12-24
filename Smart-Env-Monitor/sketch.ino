#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 4       // GPIO 4 for DHT22 data line
#define DHTTYPE DHT22  // Using DHT22 sensor

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2); // I2C address 0x27, 16 cols, 2 rows

// Non-blocking timing variables
unsigned long previousMillis = 0;
const unsigned long interval = 2000; // 2000ms minimum sampling interval

void setup() {
  Serial.begin(115200);
  
  // Initialize I2C on standard ESP32 pins (SDA=21, SCL=22)
  Wire.begin(21, 22);
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Env Monitor Ready");
  
  // Initialize DHT22
  dht.begin();
  
  Serial.println("Smart Environmental Monitor Initialized (Non-Blocking)");
}

void loop() {
  unsigned long currentMillis = millis();

  // Check if 2000ms have elapsed without blocking the CPU
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature(); // Celsius

    // Validate reading
    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("Error: Failed to read from DHT22 sensor!");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Sensor Error!");
      return;
    }

    // Format floats using dtostrf() into character arrays
    char tempStr[8];
    char humStr[8];
    dtostrf(temperature, 4, 1, tempStr); // 1 decimal place
    dtostrf(humidity, 4, 1, humStr);     // 1 decimal place

    // 1. Output to Serial Monitor
    Serial.print("TEMP: ");
    Serial.print(tempStr);
    Serial.print(" C | HUM: ");
    Serial.print(humStr);
    Serial.println(" % | STATUS: OK");

    // 2. Output to I2C LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(tempStr);
    lcd.print(" C");

    lcd.setCursor(0, 1);
    lcd.print("Hum:  ");
    lcd.print(humStr);
    lcd.print(" %");
  }
}