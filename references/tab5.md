# M5Stack Tab5 reference

Use this file as the fast path to authoritative docs before writing or debugging Tab5 code.

## Primary docs
- Core page, specs, pin map, and PlatformIO snippet: https://docs.m5stack.com/en/core/Tab5
- Arduino setup and flashing flow: https://docs.m5stack.com/en/arduino/m5tab5/program
- UiFlow2 programming flow: https://docs.m5stack.com/en/uiflow2/Tab5/program
- Restore factory firmware with M5Burner: https://docs.m5stack.com/en/guide/restore_factory/m5tab5
- M5Unified HelloWorld and init patterns: https://docs.m5stack.com/en/arduino/m5unified/helloworld
- M5GFX overview: https://docs.m5stack.com/en/arduino/m5gfx/m5gfx
- ESP-IDF UserDemo entry point: https://docs.m5stack.com/en/esp_idf/m5tab5/userdemo

## Task map: open these before coding from memory
- microSD example: https://docs.m5stack.com/en/arduino/m5tab5/microsd
- Wi-Fi example: https://docs.m5stack.com/en/arduino/m5tab5/wifi
- IMU example: https://docs.m5stack.com/en/arduino/m5tab5/imu
- Microphone example: https://docs.m5stack.com/en/arduino/m5tab5/mic
- Speaker example: https://docs.m5stack.com/en/arduino/m5tab5/speaker
- Touch example: https://docs.m5stack.com/en/arduino/m5tab5/touch
- RTC example: https://docs.m5stack.com/en/arduino/m5tab5/rtc
- Power example: https://docs.m5stack.com/en/arduino/m5tab5/power

## Official repos and deeper implementation references
- M5Unified: https://github.com/m5stack/M5Unified
- M5GFX: https://github.com/m5stack/M5GFX
- Tab5 UserDemo repo: https://github.com/m5stack/M5Tab5-UserDemo
- Espressif component entry for `m5stack_tab5`: https://components.espressif.com/components/espressif/m5stack_tab5/versions/1.0.0/readme
- Home Assistant HMI guide for Tab5: https://docs.m5stack.com/en/home_assistant/core/tab5_home_assistant_hmi

## Verified software-relevant specs
Source: https://docs.m5stack.com/en/core/Tab5
- Main MCU: ESP32-P4NRW32, up to 360 MHz
- Wireless coprocessor: ESP32-C6-MINI-1U
- Memory: 16 MB flash, 32 MB PSRAM
- Display: 5-inch IPS TFT, 1280x720, MIPI-DSI touch
- Camera: SC2356 2 MP, MIPI-CSI
- Audio: ES8388 codec, ES7210 AEC front-end, dual mics, speaker, 3.5 mm jack
- Sensors and power ICs: BMI270, RX8130CE, INA226
- Expansion and IO: RS485, USB-A host, USB-C OTG, microSD, M5-Bus

## PlatformIO baseline
Source: https://docs.m5stack.com/en/core/Tab5
- Board: `esp32-p4-evboard`
- Platform pin: `https://github.com/pioarduino/platform-espressif32.git#54.03.21`
- Upload speed: `1500000`
- Core libs: `M5Unified`, `M5GFX`

The canonical local copies are:
- `assets/platformio.ini`
- `assets/src_main.cpp`

## Flashing and bring-up
Sources:
- https://docs.m5stack.com/en/core/Tab5
- https://docs.m5stack.com/en/arduino/m5tab5/program

Download mode summary:
- Power the device from USB or battery.
- Hold Reset for about 2 seconds.
- Release when the internal green LED starts blinking rapidly.
- Then retry upload on the correct serial port.

## Board revision and display or touch mismatches
Sources:
- https://docs.m5stack.com/en/core/Tab5
- https://esphome.io/components/display/mipi_dsi/

Interpretation:
- Current M5Stack product docs describe the modern ST7123-based display stack.
- ESPHome explicitly distinguishes older `M5STACK-TAB5` units from `M5STACK-TAB5-V2` units introduced on 2025-10-14.
- If firmware runs but the display or touch path is wrong, first update to the latest M5Unified and M5GFX, then confirm the board revision if the problem persists.

## Pin map and addresses worth checking
Source: https://docs.m5stack.com/en/core/Tab5
- I2C: SCL=`G32`, SDA=`G31`
- microSD SPI: MISO=`G39`, CS=`G40`, SCK=`G41`, MOSI=`G44`
- RS485: RX=`G21`, TX=`G20`, DIR=`G34`
- Touch interrupt: `G23`
- Backlight: `G22`
- Example I2C addresses: ES8388 `0x10`, ES7210 `0x40`, BMI270 `0x68`, RX8130CE `0x32`, INA226 `0x41`

## Power-management quirk
Source: https://docs.m5stack.com/en/core/Tab5
- The official docs note that after the battery is fully discharged, the device must be powered on and initialized before normal charging behavior resumes.
- When debugging battery or charging reports, do not assume the issue is only hardware until the power-init path is verified.
