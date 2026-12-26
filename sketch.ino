#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int LDR_PIN = A0;
const int LED_PIN = 13;

const float ON_BELOW_LUX = 100;
const float OFF_ABOVE_LUX = 120;

const float GAMMA = 0.7;
const float RL10 = 50;

LiquidCrystal_I2C lcd(0x27, 16, 2);

bool lightOn = false;

float readLux() {
  int raw = analogRead(LDR_PIN);
  float voltage = raw / 1024.0 * 5.0;
  float resistance = 2000 * voltage / (1 - voltage / 5);
  return pow(RL10 * 1e3 * pow(10, GAMMA) / resistance, 1 / GAMMA);
}

void controlLight(float lux) {
  if (lux < ON_BELOW_LUX) {
    lightOn = true;
  } else if (lux > OFF_ABOVE_LUX) {
    lightOn = false;
  }
  digitalWrite(LED_PIN, lightOn ? HIGH : LOW);
}

void showOnLcd(float lux) {
  lcd.setCursor(0, 0);
  lcd.print("Light: ");
  lcd.print(lux, 0);
  lcd.print(" lux    ");
  lcd.setCursor(0, 1);
  lcd.print(lightOn ? "Dark  -> LED ON " : "Bright-> LED OFF");
}

void logToSerial(float lux) {
  Serial.print("Time: ");
  Serial.print(millis() / 1000);
  Serial.print(" s | Light: ");
  Serial.print(lux);
  Serial.print(" lux | LED: ");
  Serial.println(lightOn ? "ON" : "OFF");
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  Serial.println("Smart Lighting System Started");
}

void loop() {
  float lux = readLux();
  controlLight(lux);
  showOnLcd(lux);
  logToSerial(lux);
  delay(1000);
}
