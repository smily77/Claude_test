#pragma once

#define LGFX_USE_V1
#include <LovyanGFX.hpp>

// LovyanGFX setup for CYD 3.5" (ESP32-2432S035 or similar)
// This configuration is for the 3.5" Cheap Yellow Display board

class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_ILI9488 _panel_instance;
  lgfx::Bus_SPI _bus_instance;
  lgfx::Light_PWM _light_instance;
  lgfx::Touch_XPT2046 _touch_instance;

public:
  LGFX(void)
  {
    {
      auto cfg = _bus_instance.config();

      // SPI bus configuration for CYD 3.5"
      cfg.spi_host = VSPI_HOST;  // Use VSPI
      cfg.spi_mode = 0;          // SPI mode 0
      cfg.freq_write = 40000000; // SPI frequency for write (40MHz)
      cfg.freq_read = 16000000;  // SPI frequency for read (16MHz)
      cfg.spi_3wire = false;     // 3-wire SPI disabled
      cfg.use_lock = true;       // Use transaction lock
      cfg.dma_channel = SPI_DMA_CH_AUTO; // DMA channel (1 or 2, AUTO=auto select)

      // Pin configuration for CYD 3.5"
      cfg.pin_sclk = 14; // SPI SCLK
      cfg.pin_mosi = 13; // SPI MOSI
      cfg.pin_miso = 12; // SPI MISO
      cfg.pin_dc = 2;    // Data/Command pin

      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }

    {
      auto cfg = _panel_instance.config();

      cfg.pin_cs = 15;   // Chip select pin
      cfg.pin_rst = -1;  // Reset pin (-1 = not used, shared with EN)
      cfg.pin_busy = -1; // Busy pin (-1 = not used)

      // Panel settings
      cfg.panel_width = 320;     // Actual panel width
      cfg.panel_height = 480;    // Actual panel height
      cfg.offset_x = 0;          // Panel X offset
      cfg.offset_y = 0;          // Panel Y offset
      cfg.offset_rotation = 1;   // Rotation offset 0-7 (4-7 are upside down) - Fixed mirroring issue
      cfg.dummy_read_pixel = 8;  // Dummy read bits before pixel read
      cfg.dummy_read_bits = 1;   // Dummy read bits before non-pixel read
      cfg.readable = true;       // Set to true if data can be read
      cfg.invert = false;        // Set to true if panel light/dark is inverted
      cfg.rgb_order = false;     // Set to true if panel red and blue are swapped
      cfg.dlen_16bit = false;    // Set to true for panels that send data length in 16bit units
      cfg.bus_shared = true;     // Set to true if bus is shared with SD card (drawJpgFile etc.)

      _panel_instance.config(cfg);
    }

    {
      auto cfg = _light_instance.config();

      cfg.pin_bl = 27;      // Backlight pin
      cfg.invert = false;   // Set to true to invert backlight brightness
      cfg.freq = 44100;     // Backlight PWM frequency
      cfg.pwm_channel = 7;  // PWM channel number

      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }

    {
      auto cfg = _touch_instance.config();

      cfg.x_min = 0;        // Minimum X value obtained from touchscreen (raw value)
      cfg.x_max = 4095;     // Maximum X value obtained from touchscreen (raw value)
      cfg.y_min = 0;        // Minimum Y value obtained from touchscreen (raw value)
      cfg.y_max = 4095;     // Maximum Y value obtained from touchscreen (raw value)
      cfg.pin_int = -1;     // Pin number to which INT is connected (-1 = not connected, polling mode to prevent crashes)
      cfg.bus_shared = true; // Set to true if using the same bus as the screen
      cfg.offset_rotation = 0; // Adjustment when display and touch orientation do not match Set with a value from 0-7

      // SPI connection for touch (shares SPI bus with display)
      cfg.spi_host = VSPI_HOST; // SPI host to use (HSPI_HOST or VSPI_HOST)
      cfg.freq = 1000000;       // SPI frequency
      cfg.pin_sclk = 14;        // SCLK pin number (same as display)
      cfg.pin_mosi = 13;        // MOSI pin number (same as display)
      cfg.pin_miso = 12;        // MISO pin number (same as display)
      cfg.pin_cs = 33;          // Chip select pin number for touch controller

      _touch_instance.config(cfg);
      _panel_instance.setTouch(&_touch_instance);
    }

    setPanel(&_panel_instance);
  }
};
