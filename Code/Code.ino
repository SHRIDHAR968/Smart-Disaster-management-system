#define BLYNK_TEMPLATE_ID "TMPL3jQI_a69M"
#define BLYNK_TEMPLATE_NAME "Smart disaster management system"
#define BLYNK_AUTH_TOKEN "bFCiHazi9CzfNuBUjjJfPnL4RoE-RrrV"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pins
#define MQ2_PIN       34
#define RAIN_PIN      35
#define WATER_PIN     32
#define PIR_PIN       14
#define BUTTON_PIN    13

#define RELAY_PIN     18
#define BUZZER_PIN    25

#define RED_PIN       26
#define BLUE_PIN      27
#define GREEN_PIN     33

// PWM Channels for RGB LED
const int redChannel = 0;
const int greenChannel = 1;
const int blueChannel = 2;

const int freq = 5000;
const int resolution = 8;

// Notification flags
bool fireSent = false;
bool gasSent = false;
bool floodSent = false;
bool rainSent = false;
bool tempSent = false;
bool motionSent = false;
bool sosSent = false;

void setup() {

  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Connecting...");
  lcd.setCursor(0,1);
  lcd.print("WiFi...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  lcd.clear();
  lcd.print("Connected");
  delay(1000);
  lcd.clear();

  dht.begin();

  pinMode(PIR_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  ledcAttach(RED_PIN, freq, resolution);
  ledcAttach(GREEN_PIN, freq, resolution);
  ledcAttach(BLUE_PIN, freq, resolution);
  ledcAttach(BUZZER_PIN, 2000, 8); // 2 kHz, 8-bit resolution
  digitalWrite(BUZZER_PIN, LOW);

  setColor(0,255,0);

  lcd.setCursor(0,0);
  lcd.print("AI Disaster");
  lcd.setCursor(0,1);
  lcd.print("Management");
  delay(2000);
  lcd.clear();
}

void loop() {
  Blynk.run();

  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  int gas    = analogRead(MQ2_PIN);
  int rain   = analogRead(RAIN_PIN);
  int water  = analogRead(WATER_PIN);

  bool motion = digitalRead(PIR_PIN);
  bool sos = !digitalRead(BUTTON_PIN);
  Serial.print("Motion = ");
Serial.println(motion);

  bool danger = false;

  

  lcd.setCursor(0,0);
  lcd.print("T:");
  lcd.print(temp,1);
  lcd.print(" H:");
  lcd.print(hum,0);

  lcd.setCursor(0,1);

  if(gas > 3200)
{
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Fire Detected");

    lcd.setCursor(0,1);
    lcd.print("Evacuate!");
    Serial.println("FIRE DETECTED");

    setColor(255,0,0);
    danger = true;
    Blynk.virtualWrite(V6, "FIRE ALERT");

    if(!fireSent)
    {
        Blynk.logEvent("disaster_alert","🔥 FIRE ALERT!\nFire detected.");
        fireSent = true;
    }
}

else if(gas > 1800)
{
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Gas Leak");

    lcd.setCursor(0,1);
    lcd.print("Detected");
    Serial.println("GAS LEAK");
    setColor(255,0,0);
    danger = true;
    Blynk.virtualWrite(V6, "GAS LEAK");

    if(!gasSent)
    {
        Blynk.logEvent("disaster_alert","⚠ GAS LEAK!\nGas concentration exceeded safe level.");
        gasSent = true;
        
    }
}

  else if(water > 3000)
  {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Flood Alert");

      lcd.setCursor(0,1);
      lcd.print("Water Rising");
      Serial.println("FLOOD");
      setColor(0,0,255);
      danger=true;
      Blynk.virtualWrite(V6, "FLOOD ALERT");
      if(!floodSent)
      {
        Blynk.logEvent("disaster_alert","🌊 FLOOD ALERT!\nWater level is high.");
        floodSent = true;
      }
  }

  else if(rain > 3000)
  {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Heavy Rain");

      lcd.setCursor(0,1);
      lcd.print("Detected");
      Serial.println("RAIN");
      setColor(0,0,255);
      danger=true;
      Blynk.virtualWrite(V6, "HEAVY RAIN");
      if(!rainSent)
      {
        Blynk.logEvent("disaster_alert","🌧 HEAVY RAIN detected.");
        rainSent = true;
      }
  }

  else if(temp > 45)
  {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("High Temp");

      lcd.setCursor(0,1);
      lcd.print("Warning");
      Serial.println("HIGH TEMPERATURE");
      setColor(255,255,0);
      danger=true;
      Blynk.virtualWrite(V6, "HIGH TEMP");
      if(!tempSent)
      {
        
        Blynk.logEvent("disaster_alert","🌡 HIGH TEMPERATURE detected.");
        tempSent = true;
      }
  }

  else if(motion)
  {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Motion");

      lcd.setCursor(0,1);
      lcd.print("Detected");
      Serial.println("MOTION DETECTED");
      setColor(0,255,255);
      Blynk.virtualWrite(V6, "PERSON FOUND");
      if(!motionSent)
      {
        Blynk.logEvent("disaster_alert","🚶 PERSON DETECTED.");
        motionSent = true;
      }
  }

  else if(sos)
  {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("SOS Button");

      lcd.setCursor(0,1);
      lcd.print("Pressed");
      Serial.println("SOS");
      setColor(255,0,255);
      danger=true;
      Blynk.virtualWrite(V6, "SOS PRESSED");
      if(!sosSent)
      {
        Blynk.logEvent("disaster_alert","🚨 SOS BUTTON PRESSED!");
        sosSent = true;
      }
  }

  else
  {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("System");

      lcd.setCursor(0,1);
      lcd.print("Safe");
      setColor(0,255,0);
      Blynk.virtualWrite(V6, "SYSTEM SAFE");

      fireSent = false;
      gasSent = false;
      floodSent = false;
      rainSent = false;
      tempSent = false;
      motionSent = false;
      sosSent = false;
  }

  if(danger)
  {
      ledcWrite(BUZZER_PIN, 128); // 50% duty cycle = beep
      digitalWrite(RELAY_PIN,HIGH);
  }
  else
  {
      ledcWrite(BUZZER_PIN, 0); // Stop beep
      digitalWrite(RELAY_PIN,LOW);
      
}
  

  Serial.print("Temp=");
  Serial.print(temp);

  Serial.print(" Hum=");
  Serial.print(hum);

  Serial.print(" Gas=");
  Serial.print(gas);

  Serial.print(" Rain=");
  Serial.print(rain);

  Serial.print(" Water=");
  Serial.print(water);

  Serial.print(" Motion=");
  Serial.println(motion);
  

 Blynk.virtualWrite(V0, temp);
 Blynk.virtualWrite(V1, hum);
 Blynk.virtualWrite(V2, gas);
 Blynk.virtualWrite(V3, rain);
 Blynk.virtualWrite(V4, water);
 Blynk.virtualWrite(V5, motion);
 


 
 delay(50);
}

void setColor(int red, int green, int blue)
{
 ledcWrite(RED_PIN, red);
 ledcWrite(GREEN_PIN, green);
 ledcWrite(BLUE_PIN, blue);
}
