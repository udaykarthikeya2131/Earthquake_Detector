#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

#define ADXL345_ADDRESS (0x53) // ADXL345 I2C address
#define SCREEN_WIDTH 16
#define SCREEN_HEIGHT 2

LiquidCrystal_I2C lcd(0x27, SCREEN_WIDTH, SCREEN_HEIGHT);
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

const float threshold = 0.48; // Threshold value
const int buzzerPin = 9;

// LED pins
const int ledPins[] = {2, 3, 4, 5, 6};
const int blinkDelay = 100;

float a, b, c;

void setup() {
  Serial.begin(9600);

  // Initialize LCD
  lcd.begin(SCREEN_WIDTH, SCREEN_HEIGHT);
  lcd.clear();

  // LED pins as output
  for (int i = 0; i < 5; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  // Initialize ADXL345
  if (!accel.begin(ADXL345_ADDRESS)) {
    Serial.println("Could not find ADXL345 sensor!");
    while (1);
  }

  accel.setRange(ADXL345_RANGE_2_G);
  pinMode(buzzerPin, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print(" CALIBERATING ");

  // Calibration
  sensors_event_t event;
  float sum_x = 0, sum_y = 0, sum_z = 0;
  int num_samples = 0;
  unsigned long start_time = millis();

  while (millis() - start_time < 30000) {
    accel.getEvent(&event);
    sum_x += event.acceleration.x;
    sum_y += event.acceleration.y;
    sum_z += event.acceleration.z;
    num_samples++;
    delay(10);
  }

  // Average offsets
  a = sum_x / num_samples;
  b = sum_y / num_samples;
  c = sum_z / num_samples;

  Serial.print("Average X: "); Serial.println(a);
  Serial.print("Average Y: "); Serial.println(b);
  Serial.print("Average Z: "); Serial.println(c);
}

void loop() {
  sensors_event_t event;
  accel.getEvent(&event);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("X:"); lcd.print(event.acceleration.x - a);

  lcd.setCursor(0, 1);
  lcd.print("Y:"); lcd.print(event.acceleration.y - b);

  lcd.setCursor(8, 1);
  lcd.print("Z:"); lcd.print(event.acceleration.z - c);

  delay(100);

  bool alert =
    abs(event.acceleration.x - a) > threshold ||
    abs(event.acceleration.y - b) > threshold ||
    abs(event.acceleration.z - c) > threshold;

  if (alert) {
    tone(buzzerPin, 1000, 500);

    // Turn ON LEDs
    for (int i = 0; i < 5; i++) {
      digitalWrite(ledPins[i], HIGH);
      delay(blinkDelay);
    }

    // Turn OFF LEDs
    for (int i = 0; i < 5; i++) {
      digitalWrite(ledPins[i], LOW);
      delay(blinkDelay);
    }
  }

  delay(100);
}
