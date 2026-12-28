#include <Wire.h> // Includes the Wire library
#include "MAX30100_PulseOximeter.h" // Includes the Max30100_PulseOximeter library
#include "OakOLED.h" // Includes the OakOLED library

#define REPORTING_PERIOD_MS     1000 // Define REPORTING_PERIOD_MS as 1000

// Create an OLED object
OakOLED oled;

// Create a bitmap image of a heart
const unsigned char bitmap[] PROGMEM = 
{
0x00, 0x00, 0x00, 0x00, 0x01, 0x80, 0x18, 0x00, 0x0f, 0xe0, 0x7f, 0x00, 0x3f, 0xf9, 0xff, 0xc0,
0x7f, 0xf9, 0xff, 0xc0, 0x7f, 0xff, 0xff, 0xe0, 0x7f, 0xff, 0xff, 0xe0, 0xff, 0xff, 0xff, 0xf0,
0xff, 0xf7, 0xff, 0xf0, 0xff, 0xe7, 0xff, 0xf0, 0xff, 0xe7, 0xff, 0xf0, 0x7f, 0xdb, 0xff, 0xe0,
0x7f, 0x9b, 0xff, 0xe0, 0x00, 0x3b, 0xc0, 0x00, 0x3f, 0xf9, 0x9f, 0xc0, 0x3f, 0xfd, 0xbf, 0xc0,
0x1f, 0xfd, 0xbf, 0x80, 0x0f, 0xfd, 0x7f, 0x00, 0x07, 0xfe, 0x7e, 0x00, 0x03, 0xfe, 0xfc, 0x00,
0x01, 0xff, 0xf8, 0x00, 0x00, 0xff, 0xf0, 0x00, 0x00, 0x7f, 0xe0, 0x00, 0x00, 0x3f, 0xc0, 0x00,
0x00, 0x0f, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

// Create a PulseOximeter object
PulseOximeter pox;

// Time of the last report
uint32_t tsLastReport = 0;

// Callback routine that runs when a beat is detected
void onBeatDetected() {
  oled.drawBitmap(60, 20, bitmap, 28, 28, 1);
  oled.display();
}

void setup() {
  Serial.begin(9600);

  Serial.println("Starting pulse oximeter...");

  oled.begin();  // Initialise the OLED object
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(1);
  oled.setCursor(0, 0);

  oled.println("Starting pulse oximeter...");
  oled.display();

  // Initialise the sensor
  if (!pox.begin()) {
    Serial.println("FAILED");

    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setTextColor(1);
    oled.setCursor(0, 0);
    oled.println("FAILED");
    oled.display();

    for (;;);
  } else {
    Serial.println("SUCCESS");
    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setTextColor(1);
    oled.setCursor(0, 0);
    oled.println("SUCCESS");
    oled.display();

    // Configure the sensor to use 7.6mA for the LED drive
    pox.setIRLedCurrent(MAX30100_LED_CURR_7_6MA);
    // Register a callback routine
    pox.setOnBeatDetectedCallback(onBeatDetected);
  }
}

void loop() {
  // Read from the sensor
  pox.update();
  // Fetch updated heart rate and SpO2 levels
  if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
    Serial.print(pox.getHeartRate());
    Serial.print(",");
    Serial.print(pox.getSpO2());
    Serial.println("%");

    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setTextColor(1);
    oled.setCursor(0, 0);
    oled.println("Heart rate:");
    oled.setCursor(0, 10);
    oled.print(pox.getHeartRate());
    oled.print(" bpm");
    oled.setCursor(0, 20);
    oled.println("SpO2:");
    oled.setCursor(0, 30);
    oled.print(pox.getSpO2());
    oled.print(" %");
    oled.display();
    tsLastReport = millis();
    }
    }
