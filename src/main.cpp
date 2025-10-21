#include <Arduino.h>
#include "LGFX_CYD_35.hpp"

// Create an instance of LGFX
static LGFX lcd;

// Variables for touch coordinates
int32_t touch_x = 0;
int32_t touch_y = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("CYD 3.5\" with LovyanGFX - Sample Program");

  // Initialize the display
  lcd.init();

  // Set display rotation (0-3 or 4-7 for mirrored)
  // 0 = portrait, 1 = landscape, 2 = portrait inverted, 3 = landscape inverted
  lcd.setRotation(1); // Landscape mode (480x320)

  // Set backlight brightness (0-255)
  lcd.setBrightness(200);

  // Clear screen with black
  lcd.fillScreen(TFT_BLACK);

  // Draw welcome screen
  lcd.setTextSize(2);
  lcd.setTextColor(TFT_WHITE, TFT_BLACK);
  lcd.setCursor(10, 10);
  lcd.println("CYD 3.5\" Display Ready!");

  lcd.setTextSize(1);
  lcd.setCursor(10, 40);
  lcd.printf("Display: %d x %d", lcd.width(), lcd.height());

  lcd.setCursor(10, 60);
  lcd.println("Touch the screen to draw!");

  // Draw some colored rectangles
  lcd.fillRect(10, 100, 100, 60, TFT_RED);
  lcd.fillRect(120, 100, 100, 60, TFT_GREEN);
  lcd.fillRect(230, 100, 100, 60, TFT_BLUE);
  lcd.fillRect(340, 100, 100, 60, TFT_YELLOW);

  // Draw labels
  lcd.setTextColor(TFT_WHITE);
  lcd.setCursor(35, 125);
  lcd.print("RED");
  lcd.setCursor(145, 125);
  lcd.print("GREEN");
  lcd.setCursor(255, 125);
  lcd.print("BLUE");
  lcd.setCursor(360, 125);
  lcd.print("YELLOW");

  // Draw a circle
  lcd.drawCircle(240, 220, 50, TFT_CYAN);
  lcd.drawCircle(240, 220, 40, TFT_MAGENTA);
  lcd.drawCircle(240, 220, 30, TFT_CYAN);

  lcd.setCursor(200, 285);
  lcd.println("Touch to draw circles!");

  Serial.println("Setup complete!");
}

void loop() {
  // Check if screen is touched
  if (lcd.getTouch(&touch_x, &touch_y)) {
    // Draw a small filled circle at touch point
    lcd.fillCircle(touch_x, touch_y, 3, TFT_WHITE);

    // Print touch coordinates to serial
    Serial.printf("Touch: X=%d, Y=%d\n", touch_x, touch_y);

    // Check which colored rectangle was touched
    if (touch_y >= 100 && touch_y <= 160) {
      if (touch_x >= 10 && touch_x < 110) {
        Serial.println("RED area touched!");
        lcd.fillCircle(touch_x, touch_y, 8, TFT_RED);
      } else if (touch_x >= 120 && touch_x < 220) {
        Serial.println("GREEN area touched!");
        lcd.fillCircle(touch_x, touch_y, 8, TFT_GREEN);
      } else if (touch_x >= 230 && touch_x < 330) {
        Serial.println("BLUE area touched!");
        lcd.fillCircle(touch_x, touch_y, 8, TFT_BLUE);
      } else if (touch_x >= 340 && touch_x < 440) {
        Serial.println("YELLOW area touched!");
        lcd.fillCircle(touch_x, touch_y, 8, TFT_YELLOW);
      }
    }
  }

  delay(10); // Small delay to prevent overwhelming the system
}
