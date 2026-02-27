# M5Stack Tab5 reference

This file is intentionally link-heavy so Codex can jump directly to authoritative docs.

## Primary documentation (open these first)
- Tab5 core page (specs, pin map, PlatformIO snippet): https://docs.m5stack.com/en/core/Tab5
- Arduino compilation & upload (download mode, port selection): https://docs.m5stack.com/en/arduino/m5tab5/program
- UiFlow2 programming / M5Burner flow: https://docs.m5stack.com/en/uiflow2/Tab5/program
- Restore factory firmware (M5Burner): https://docs.m5stack.com/en/guide/restore_factory/m5tab5
- M5Unified “HelloWorld” (API + init patterns): https://docs.m5stack.com/en/arduino/m5unified/helloworld
- M5GFX overview: https://docs.m5stack.com/en/arduino/m5gfx/m5gfx
- ESP-IDF Tab5 UserDemo (baseline for ESP-IDF builds): https://docs.m5stack.com/en/esp_idf/m5tab5/userdemo

## Hardware revision / display driver (critical for screen + touch)
- ESPHome MIPI-DSI display docs (explicit Tab5 vs Tab5-V2 revision split): https://esphome.io/components/display/mipi_dsi/
  - Before **2025-10-14**: ILI9881C display + GT911 touch (`M5STACK-TAB5`)
  - On/after **2025-10-14**: integrated ST7123 display+touch (`M5STACK-TAB5-V2`)

Practical implication:
- If firmware runs but screen/touch is broken, treat it as a revision mismatch and rebuild with the latest M5Unified/M5GFX (or select the correct model where applicable).

## Key specs (software-relevant)
From the Tab5 core page: https://docs.m5stack.com/en/core/Tab5
- Display: 5" IPS TFT, 1280×720 (MIPI-DSI), touch
- Main SoC: ESP32-P4NRW32 (RISC-V)
- Wireless: ESP32-C6-MINI-1U
- Memory: 16MB flash, 32MB PSRAM
- Camera: SC2356 (2MP, MIPI-CSI)
- Audio: ES8388 codec + ES7210 (AEC), dual mics, speaker + 3.5mm jack
- Sensors/ICs: BMI270 IMU, RX8130CE RTC, INA226 power monitor
- IO: RS485, USB-A Host, USB-C OTG, microSD, M5-Bus / expansion

## Flashing / download mode (Tab5)
Authoritative instructions:
- Core page “Download Mode”: https://docs.m5stack.com/en/core/Tab5
- Arduino upload page: https://docs.m5stack.com/en/arduino/m5tab5/program

Summary:
- With USB connected or battery power on, **hold Reset ~2 seconds** until internal green LED **rapidly blinks**, then release.
- Device enters download mode and waits for flashing.

## PlatformIO baseline (recommended default)
Tab5 PlatformIO snippet is shown on the core page: https://docs.m5stack.com/en/core/Tab5

This skill’s canonical template is in:
- assets/platformio.ini

Notes:
- Uses pioarduino platform-espressif32 pin from the Tab5 docs
- Libs: M5Unified + M5GFX
- PSRAM + USB CDC flags enabled

## Pin map + I²C devices (high value for firmware)
Pin map and addresses are listed on the Tab5 core page:
- https://docs.m5stack.com/en/core/Tab5

Highlights (verify in the table if you’re wiring anything):
- I²C bus: SCL=G32, SDA=G31
- microSD SPI: G39(MISO), G40(CS), G41(SCK), G44(MOSI)
- RS485: RX=G21, TX=G20, DIR=G34
- Touch INT: G23
- Backlight: G22
- I²C addresses (examples): ES8388 0x10, ES7210 0x40, BMI270 0x68, RX8130CE 0x32, INA226 0x41
- Touch controller address depends on revision (GT911 0x14 vs ST7123 0x55)
