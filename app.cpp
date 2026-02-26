#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// -------- Pins --------
#define ONE_WIRE_BUS 6        // IO0_6 for DS18B20
#define CURRENT_PIN A0        // ACS712 (with divider)
#define RELAY_PIN 7           // IO0_7

// -------- Objects --------
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// -------- Variables --------
float temperatureC = 0;
float current = 0;
float estimatedHeat = 0;
float healthScore = 100;

// -------- Calibration --------
float zeroCurrentADC = 0;     // Will auto-calibrate
float sensitivity = 0.185;    // For 5A ACS712 (adjust if different)
float dividerFactor = 2.0;    // Because we halved voltage using 4.7k+4.7k

void setup() {

  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);   // Relay ON initially

  sensors.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED failed");
    while (1);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.println("BatteryX-Ray Init...");
  display.display();
  delay(2000);

  // Auto calibrate zero current
  long sum = 0;
  for(int i=0; i<100; i++){
    sum += analogRead(CURRENT_PIN);
    delay(5);
  }
  zeroCurrentADC = sum / 100.0;
}

void loop() {

  // -------- Read Temperature --------
  sensors.requestTemperatures();
  temperatureC = sensors.getTempCByIndex(0);

  // -------- Read Current --------
  int adcValue = analogRead(CURRENT_PIN);

  float voltage = (adcValue / 1023.0) * 3.3;   // ADC reference 3.3V
  voltage *= dividerFactor;                    // Correct divider effect

  float currentVoltage = voltage - 2.5;        // Centered at 2.5V
  current = currentVoltage / sensitivity;

  if (current < 0) current = -current;

  // -------- Estimate Heat --------
  float assumedResistance = 0.05;  // 50 milliohm example
  estimatedHeat = current * current * assumedResistance;

  // -------- Health Score --------
  healthScore = 100;

  if (temperatureC > 40) healthScore -= 20;
  if (temperatureC > 50) healthScore -= 30;
  if (estimatedHeat > 5) healthScore -= 20;

  if (healthScore < 0) healthScore = 0;

  // -------- Safety Cutoff --------
  if (temperatureC > 60 || estimatedHeat > 10) {
    digitalWrite(RELAY_PIN, LOW);   // Cut battery
  } else {
    digitalWrite(RELAY_PIN, HIGH);  // Normal
  }

  // -------- OLED Display --------
  display.clearDisplay();

  display.setCursor(0,0);
  display.print("Temp: ");
  display.print(temperatureC);
  display.println(" C");

  display.print("Current: ");
  display.print(current);
  display.println(" A");

  display.print("Heat Est: ");
  display.print(estimatedHeat);
  display.println(" W");

  display.print("Health: ");
  display.print(healthScore);
  display.println(" %");

  if (healthScore < 40) {
    display.println("STATUS: CRITICAL");
  } else if (healthScore < 70) {
    display.println("STATUS: WARNING");
  } else {
    display.println("STATUS: SAFE");
  }

  display.display();

  delay(1000);
}
