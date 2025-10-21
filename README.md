# CYD 3.5" Display with LovyanGFX

Sample program for the **3.5" Cheap Yellow Display (CYD)** board using the **LovyanGFX** graphics library.

## Hardware

- **Board**: ESP32-2432S035 or similar CYD 3.5" variant
- **Display**: 3.5" ILI9488 LCD (480x320 pixels)
- **Touch Controller**: XPT2046
- **ESP32**: Dual-core processor with WiFi/Bluetooth

## Pin Configuration

The following pin configuration is used for the CYD 3.5" board:

### Display (SPI)
- **MOSI**: GPIO 13
- **MISO**: GPIO 12
- **SCLK**: GPIO 14
- **CS**: GPIO 15
- **DC**: GPIO 2
- **RST**: Not used (shared with EN)
- **Backlight**: GPIO 27

### Touch Controller (XPT2046)
- **CS**: GPIO 33
- **IRQ**: GPIO 36
- Shares SPI bus with display (MOSI, MISO, SCLK)

## Setup Instructions

### 1. Install PlatformIO

If you haven't already, install PlatformIO:
- **VS Code**: Install the PlatformIO IDE extension
- **Command line**: `pip install platformio`

### 2. Build and Upload

```bash
# Build the project
pio run

# Upload to your board
pio run --target upload

# Monitor serial output
pio device monitor
```

Or use the PlatformIO buttons in VS Code.

### 3. Expected Behavior

When the program runs, you should see:
1. Welcome message on the display
2. Four colored rectangles (Red, Green, Blue, Yellow)
3. Circular pattern in the center
4. Touch the screen to draw white circles
5. Touch colored areas to draw colored circles
6. Serial output showing touch coordinates

## Files Overview

### `src/LGFX_CYD_35.hpp`

This is the **LovyanGFX configuration file** for the CYD 3.5" board. It contains:

- **Panel setup** (ILI9488 configuration)
- **Bus configuration** (SPI settings)
- **Backlight control** (PWM settings)
- **Touch controller** (XPT2046 configuration)

**Important settings in this file:**

```cpp
// Display pins
cfg.pin_sclk = 14;
cfg.pin_mosi = 13;
cfg.pin_miso = 12;
cfg.pin_dc = 2;
cfg.pin_cs = 15;
cfg.pin_bl = 27;

// Touch pins
cfg.pin_cs = 33;    // Touch CS
cfg.pin_int = 36;   // Touch interrupt
```

### `src/main.cpp`

The main program demonstrating:
- Display initialization
- Drawing shapes and text
- Touch input handling
- Color manipulation

### `platformio.ini`

PlatformIO configuration with:
- ESP32 platform
- LovyanGFX library dependency
- Build flags and settings

## Customization

### Change Display Rotation

In `main.cpp`, modify the rotation value:

```cpp
lcd.setRotation(1); // 0=portrait, 1=landscape, 2=inverted portrait, 3=inverted landscape
```

### Adjust Backlight Brightness

```cpp
lcd.setBrightness(200); // 0-255, where 255 is brightest
```

### Touch Calibration

If touch points are not accurate, adjust the calibration values in `LGFX_CYD_35.hpp`:

```cpp
cfg.x_min = 0;
cfg.x_max = 4095;
cfg.y_min = 0;
cfg.y_max = 4095;
cfg.offset_rotation = 0; // Try values 0-7 if touch orientation is wrong
```

## Troubleshooting

### Display shows nothing

1. Check USB cable and power supply
2. Verify the board is a CYD 3.5" variant
3. Try adjusting `cfg.invert = true;` in the panel config
4. Check backlight is on (should see backlight glow even without image)

### Display colors are wrong

Set `cfg.rgb_order = true;` in the panel configuration (line 53 of `LGFX_CYD_35.hpp`)

### Touch not working

1. Verify touch pins (CS=33, INT=36)
2. Check that `bus_shared = true` is set for touch
3. Try different `offset_rotation` values (0-7)

### Touch coordinates are inverted or rotated

Adjust `cfg.offset_rotation` in the touch configuration:
- Values 0-7 represent different orientations
- Start with 0 and increment if needed

## LovyanGFX Documentation

For more advanced features, see the [LovyanGFX documentation](https://github.com/lovyan03/LovyanGFX):

- Drawing functions (lines, rectangles, circles, etc.)
- Image loading (BMP, JPG, PNG)
- Fonts and text rendering
- Sprites and animation
- Advanced color manipulation

## Common LovyanGFX Functions

```cpp
// Drawing
lcd.fillScreen(color);
lcd.drawPixel(x, y, color);
lcd.drawLine(x0, y0, x1, y1, color);
lcd.drawRect(x, y, w, h, color);
lcd.fillRect(x, y, w, h, color);
lcd.drawCircle(x, y, r, color);
lcd.fillCircle(x, y, r, color);

// Text
lcd.setTextColor(color);
lcd.setTextSize(size);
lcd.setCursor(x, y);
lcd.print("text");
lcd.printf("Value: %d", value);

// Touch
bool touched = lcd.getTouch(&x, &y);

// Display control
lcd.setBrightness(brightness); // 0-255
lcd.sleep();
lcd.wakeup();
```

## Board Variants

This configuration is tested for the CYD 3.5" board. If you have a different variant:

### CYD 2.8" (ESP32-2432S028)
- Usually has ILI9341 display (320x240)
- Different pin configuration
- Requires different setup

### Other sizes
Check the pin labels on your board or the seller's documentation to verify the correct pins.

## License

This is a sample/educational project. Feel free to use and modify as needed.

## Credits

- **LovyanGFX**: [lovyan03](https://github.com/lovyan03/LovyanGFX)
- **CYD Board**: Popular development board from various manufacturers
