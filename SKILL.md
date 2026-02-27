---
name: m5stack-tab5-app-dev
description: |
  Use when the user asks Codex to create, scaffold, or debug firmware/applications for the M5Stack Tab5 (ESP32‑P4 + ESP32‑C6), especially PlatformIO/Arduino projects using M5Unified/M5GFX for the 1280×720 touch display. Covers UI, touch, Wi‑Fi, RS485, audio, camera, microSD, power/battery basics, and flashing/troubleshooting. Do not use for non‑Tab5 M5Stack devices unless explicitly requested.
---

# M5Stack Tab5 application development (PlatformIO/Arduino-first)

## Default assumptions
- Prefer **PlatformIO + Arduino** for most work.
- Use **M5Unified** (device init + unified APIs) and **M5GFX** (graphics/examples) as the core libraries.
- Target display resolution **1280×720**.
- Assume the device may have the newer **ST7123 integrated display+touch driver**; ensure code compiles with **latest** M5Unified/M5GFX.

## Tab5 quick facts (for design decisions)
- Main SoC: **ESP32‑P4** (RISC‑V dual core) + low-power core.
- Wireless module: **ESP32‑C6‑MINI‑1U** (Wi‑Fi 6 / Thread / Zigbee).
- Memory: **16MB flash**, **32MB PSRAM**.
- Display: **5-inch IPS, 1280×720**, touch; newer units use **ST7123** integrated driver.
- Peripherals you may be asked to use: **SC2356 2MP camera**, **RS485**, **USB-A host + USB-C OTG**, **microSD**, **ES8388 audio**, **dual mics (ES7210 AEC)**, **BMI270 IMU**, **RX8130CE RTC**.

## When to choose a different framework
- If user needs **ESP-IDF** features (custom partitions, low-level drivers, tight RTOS control, camera pipeline), propose ESP-IDF instead of Arduino.
- If user wants “quick demo / no code”, suggest UiFlow2 (out of scope for this skill unless explicitly requested).

## Standard deliverable format (what you MUST output)
When asked to “make an app” for Tab5, output a complete, pasteable project:
1. A **file tree**.
2. Full contents for every file that changed/created.
3. Exact one-liner commands to **build**, **upload**, and **monitor** (PlatformIO).

## Canonical PlatformIO project template (Tab5)
Use this `platformio.ini` unless the user specifies otherwise. Keep values as-is unless debugging upload issues.

- Platform: pioarduino `platform-espressif32` pinned to the Tab5 doc version
- Board: `esp32-p4-evboard`
- Upload speed: `1500000`
- Build flags: PSRAM + USB CDC

See `assets/platformio.ini` for the exact template.

## Flash / upload troubleshooting (Tab5-specific)
If upload fails or device doesn’t appear:
- Put Tab5 into **download mode**: long-press **Reset** ~2s until the **internal green LED rapidly blinks**, then release.
- Re-check port selection and try again.
- If the app runs but screen/touch is broken, suspect **screen driver revision**: recompile with newest M5Unified/M5GFX.

## Screen driver revision guardrail (ST7123 vs older ILI9881C+GT911)
- Starting 2025‑10‑14, Tab5 swapped from ILI9881C+GT911 to **ST7123** integrated display+touch.
- Early firmware may not run on newer hardware; recompiling with latest M5Unified/M5GFX is the recommended fix.
- If needed, ask the user to read the back sticker driver model; otherwise assume **ST7123** and keep libraries current.

## Coding patterns you SHOULD follow
### Structure
Prefer a small set of modules:
- `src/main.cpp` owns boot + task creation
- `src/ui/*` owns rendering + UI state
- `src/drivers/*` wraps peripherals (rs485, sd, audio, rtc)
- `src/net/*` wraps Wi‑Fi / protocols

### Responsiveness
- Avoid long blocking calls in the UI loop.
- Use a fixed UI tick (e.g., 30–60 Hz) and event-driven input.
- Log key milestones to Serial for bring-up.

### Persistence
- Use NVS/Preferences for settings (Wi‑Fi creds, UI options) if the user asks for “remembering”.

## M5Unified/M5GFX usage checklist
- Always call `M5.begin()` once in setup.
- Call `M5.update()` in loop (or in the UI task) to update touch/button state.
- Use `M5.Display` for drawing. Keep redraw regions minimal.
- Use PSRAM-friendly buffers if doing large images; avoid huge stack arrays.

## Minimal “hello UI” starting point
See `assets/src_main.cpp` for a known-good skeleton: init, draw, touch read, frame timing.

## What to ask (only if required)
If the request is ambiguous and you can’t safely assume:
1) Which features: Wi‑Fi / RS485 / camera / audio / SD?
2) UI style: simple immediate-mode drawing vs LVGL-style?
3) Hardware revision (only if display issues arise).

Otherwise proceed with defaults.

## Common user requests and how to respond
- “Make a dashboard UI”: build immediate-mode UI with a simple scene/state model.
- “Talk Modbus/RS485”: implement half-duplex RS485 driver, configurable baud, basic Modbus RTU frame helpers.
- “Show camera feed”: suggest ESP-IDF if sustained streaming is required; otherwise do still captures if supported by Arduino libs.
- “Play audio / use mic”: provide a minimal playback/record pipeline and note RAM usage.

## References included in this skill
- `references/tab5.md`: Tab5 specs, flashing notes, driver revision note, canonical PlatformIO config.
- `references/agent-skills.md`: quick reminder of Codex skills structure and placement.
