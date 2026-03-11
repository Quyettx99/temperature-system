#define BLYNK_TEMPLATE_ID "YourTemplateID"
#define BLYNK_TEMPLATE_NAME "Temperature Monitor"
#define BLYNK_AUTH_TOKEN "YourAuthToken"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// WiFi
char ssid[] = "Q";
char pass[] = "12345678";

// DHT22
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// LCD I2C
LiquidCrystal_I2C lcd(0x3F,16,2);

// Buzzer 
#define BUZZER 26


float tempLimit = 35.0;

unsigned long lastRead = 0;

void setup()
{
  Serial.begin(115200);

  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Temp Monitor");

  dht.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{
  Blynk.run();

  if(millis() - lastRead > 2000)
  {
    lastRead = millis();

    float temp = dht.readTemperature();
    float hum  = dht.readHumidity();

    if(isnan(temp) || isnan(hum))
    {
      Serial.println("DHT Error");
      return;
    }

    // Serial debug
    Serial.print("Temp: ");
    Serial.print(temp);
    Serial.print("  Hum: ");
    Serial.println(hum);

    // Hiển thị LCD
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("T:");
    lcd.print(temp);
    lcd.print("C");

    lcd.setCursor(0,1);
    lcd.print("H:");
    lcd.print(hum);
    lcd.print("%");

    // Gửi dữ liệu lên Blynk
    Blynk.virtualWrite(V0, temp);
    Blynk.virtualWrite(V1, hum);

    // Cảnh báo nhiệt độ cao
    if(temp > tempLimit)
    {
      digitalWrite(BUZZER, HIGH);
      Blynk.logEvent("high_temperature","Temperature is too high!");
    }
    else
    {
      digitalWrite(BUZZER, LOW);
    }
  }
}