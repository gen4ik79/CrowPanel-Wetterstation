

#ifndef BOARD_H
#define BOARD_H

#include <Arduino.h>
#include <Wire.h>

// #define LGFX_USE_V1
// #include <LovyanGFX.hpp>
// #include <lgfx/v1/platforms/esp32s3/Panel_RGB.hpp>
// #include <lgfx/v1/platforms/esp32s3/Bus_RGB.hpp>
#include <driver/i2c.h>
#include <Wire.h>

//#include "konfig.h"

// --- 2. Touch-Konfiguration (GT911 über I2C) ---
#define TOUCH_SDA  15
#define TOUCH_SCL  16
#define TOUCH_INT  -1
#define TOUCH_RST  -1

#define TOUCH_WIDTH  800
#define TOUCH_HEIGHT 480

#define PIN_SCK   5
#define PIN_MISO  4
#define PIN_MOSI  6
#define PIN_CS    19
#define PIN_GDO0  8

#define SD_MOSI 6
#define SD_MISO 4
#define SD_SCK  5
#define SD_CS   -1

#define LCD_H_RES 800
#define LCD_V_RES 480

bool board_i2cScanForAddress(uint8_t address);
void board_sendI2CCommand(uint8_t command);
void board_set_lcd_brightes(uint8_t bg);
void board_start_hardware(void);



// class LGFX : public lgfx::LGFX_Device {
// public:
//   lgfx::Bus_RGB     _bus_instance;
//   lgfx::Panel_RGB   _panel_instance;
//   lgfx::Touch_GT911 _touch_instance;

//   LGFX(void) {
//     // 1. Panel-Auflösung & PSRAM konfigurieren
//     {
//       auto cfg = _panel_instance.config();
//       cfg.memory_width  = 800;
//       cfg.memory_height = 480;
//       cfg.panel_width   = 800;
//       cfg.panel_height  = 480;
//       cfg.offset_x      = 0;
//       cfg.offset_y      = 0;
      
//       _panel_instance.config(cfg);
//     }
//     {
//       auto cfg = _panel_instance.config_detail();
      
//       cfg.use_psram = 2; // Zwingend für 800x480 Framebuffer
//       _panel_instance.config_detail(cfg);
//     }

//     // 2. 16-Bit RGB-Bus Pins (CrowPanel Advance 7.0" V1.3 - V1.5)
//     {
//       auto cfg = _bus_instance.config();
//       cfg.panel = &_panel_instance;

//       // Blau (B0 - B4)
//       cfg.pin_d0  = GPIO_NUM_21;
//       cfg.pin_d1  = GPIO_NUM_47;
//       cfg.pin_d2  = GPIO_NUM_48;
//       cfg.pin_d3  = GPIO_NUM_45;
//       cfg.pin_d4  = GPIO_NUM_38;

//       // Grün (G0 - G5)
//       cfg.pin_d5  = GPIO_NUM_9;
//       cfg.pin_d6  = GPIO_NUM_10;
//       cfg.pin_d7  = GPIO_NUM_11;
//       cfg.pin_d8  = GPIO_NUM_12;
//       cfg.pin_d9  = GPIO_NUM_13;
//       cfg.pin_d10 = GPIO_NUM_14;

//       // Rot (R0 - R4)
//       cfg.pin_d11 = GPIO_NUM_7;
//       cfg.pin_d12 = GPIO_NUM_17;
//       cfg.pin_d13 = GPIO_NUM_18;
//       cfg.pin_d14 = GPIO_NUM_3;
//       cfg.pin_d15 = GPIO_NUM_46;

//       // Sync & Clock Pins
//       cfg.pin_henable = GPIO_NUM_42;
//       cfg.pin_vsync   = GPIO_NUM_41;
//       cfg.pin_hsync   = GPIO_NUM_40;
//       cfg.pin_pclk    = GPIO_NUM_39;
//       cfg.freq_write  = 16000000; // 16 MHz Pixel-Takt

//       // Timing-Parameter
//       cfg.hsync_polarity    = 0;
//       cfg.hsync_front_porch = 8;
//       cfg.hsync_pulse_width = 4;
//       cfg.hsync_back_porch  = 8;
//       cfg.vsync_polarity    = 0;
//       cfg.vsync_front_porch = 8;
//       cfg.vsync_pulse_width = 4;
//       cfg.vsync_back_porch  = 8;
//       cfg.pclk_idle_high    = 1;

//       _bus_instance.config(cfg);
//     }
//     _panel_instance.setBus(&_bus_instance);

//     // 3. GT911 Kapazitiver Touch-Controller (I2C)
//     {
//       auto cfg = _touch_instance.config();
//       cfg.x_min           = 0;
//       cfg.x_max           = 800;
//       cfg.y_min           = 0;
//       cfg.y_max           = 480;
//       cfg.pin_int         = -1;
//       cfg.bus_shared      = false;
//       cfg.offset_rotation = 0;
//       cfg.i2c_port        = I2C_NUM_0;
//       cfg.pin_sda         = GPIO_NUM_15;
//       cfg.pin_scl         = GPIO_NUM_16;
//       cfg.pin_rst         = -1;
//       cfg.freq            = 400000;
//       cfg.i2c_addr        = 0x5D; // Falls Touch nicht reagiert, 0x14 testen
//       _touch_instance.config(cfg);
//       _panel_instance.setTouch(&_touch_instance);
//     }

//     setPanel(&_panel_instance);
//   }
// };



#endif