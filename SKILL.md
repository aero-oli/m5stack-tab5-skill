---
name: m5stack-tab5-app-dev
description: |
  Use when the user asks Codex to create, scaffold, port, or debug firmware/apps for the M5Stack Tab5, especially PlatformIO or Arduino projects built with M5Unified and M5GFX for the 1280x720 touch display. Covers touch UI, Wi-Fi, RS485, audio, IMU, RTC, power/battery checks, microSD, flashing, and board-revision troubleshooting. Prefer a different skill or workflow only when the request is primarily for another M5Stack device, UiFlow-only work, ESPHome YAML, or Home Assistant dashboard configuration.
---

# M5Stack Tab5 application development

## Start here
- Open `references/tab5.md` before coding when you need verified specs, pin mappings, PlatformIO defaults, revision notes, or direct links to official per-feature examples.
- For a new PlatformIO + Arduino project, run `python3 scripts/scaffold_platformio_tab5.py <project_dir>`. It copies the canonical `assets/platformio.ini` and an optimized `assets/src_main.cpp` starter.
- Treat the official docs and M5Stack repos as the source of truth. If a claim in memory conflicts with the docs, follow the docs and update the skill output accordingly.

## Default approach
- Prefer PlatformIO + Arduino for most Tab5 app work.
- Use M5Unified for device init and unified peripherals, and M5GFX for graphics work.
- Assume a 1280x720 landscape touch UI unless the user specifies a different orientation.
- Keep M5Unified and M5GFX current when debugging screen or touch issues on recently shipped hardware.

## Software-relevant hardware facts
- Main MCU: ESP32-P4NRW32, up to 360 MHz, with an ESP32-C6-MINI-1U wireless coprocessor.
- Memory: 16 MB flash and 32 MB PSRAM.
- Display: 5-inch 1280x720 MIPI-DSI touch panel.
- Common peripherals: SC2356 camera, RS485, USB-A host, USB-C OTG, microSD, ES8388 audio codec, ES7210 mic front-end, BMI270 IMU, RX8130CE RTC, INA226 power monitor.

## Pick the right stack
- Stay with Arduino when the task is a dashboard UI, touch interaction, Wi-Fi bring-up, sensors, RTC, SD access, basic speaker or mic usage, or straightforward RS485/Modbus work.
- Propose ESP-IDF when the task needs the official UserDemo architecture, camera streaming, lower-level MIPI or USB work, heavy LVGL-style UI work, custom partitions, or deep RTOS and driver control.
- Treat UiFlow2 and M5Burner flows as out of scope unless the user explicitly asks for no-code or factory-firmware restore help.

## Delivery expectations
- If you can edit the workspace, create or update the files directly instead of dumping giant pasted files into chat.
- If the user asks for a pasteable project or the environment is read-only, provide a file tree plus complete file contents.
- Always include exact build, upload, and serial-monitor commands when creating or changing a Tab5 firmware project.

## Tab5-specific guardrails
- Use the PlatformIO baseline from `assets/platformio.ini` unless the user has a strong reason to change it.
- If flashing fails, guide the user into download mode: hold Reset for about 2 seconds until the internal green LED blinks rapidly, then release.
- If firmware boots but display or touch is wrong, suspect a board-revision mismatch before rewriting application logic.
- Treat post-2025 hardware carefully: official sources distinguish older Tab5 units from newer Tab5-V2/ST7123-based units, while current product pages may describe only the latest configuration. Prefer current M5Unified and M5GFX, and ask the user to confirm the device revision only when the issue is screen or touch related.
- Remember the Tab5 power-management quirk from the official docs: charging behavior depends on the device being powered on and initialized, so power bugs may not be purely hardware faults.

## Coding patterns to prefer
- Keep `src/main.cpp` focused on boot, task setup, and the main event loop.
- Split UI, drivers, and networking into separate modules once a sketch stops being trivial.
- Avoid blocking work in the UI loop; use state machines, polling intervals, or tasks.
- Minimize redraw regions instead of clearing the full panel every frame.
- Call `M5.begin()` once and `M5.update()` regularly.
- Use `M5.Display` for drawing, `Preferences` or NVS for persisted settings, and Serial logging for bring-up milestones.
- Favor PSRAM-backed buffers or heap allocations for large images and audio buffers; avoid large stack allocations.

## Common task routing
- For touch UI or dashboard work, start from `assets/src_main.cpp` and extend it with scene/state-based rendering.
- For Wi-Fi, IMU, mic, speaker, touch, RTC, power, and microSD work, open the matching official example links in `references/tab5.md` before inventing APIs from memory.
- For RS485 or Modbus work, verify pin assignments in `references/tab5.md` before writing the driver wrapper.
- For requests that aim to replicate the factory launcher or Home Assistant HMI experience, inspect the official UserDemo and related repositories listed in `references/tab5.md` before choosing Arduino or ESP-IDF.

## Ask only when necessary
- Ask about required peripherals only if the request is ambiguous enough that you might choose the wrong stack or architecture.
- Ask about board revision only when display or touch behavior suggests a hardware-generation mismatch.
- Otherwise proceed with the default PlatformIO + Arduino path and make reasonable assumptions.

## Included resources
- `references/tab5.md`: verified docs, per-feature examples, pins, power notes, revision guidance, and official repos.
- `references/links.md`: short quick-paste link list.
- `assets/platformio.ini`: canonical PlatformIO baseline copied by the scaffold script.
- `assets/src_main.cpp`: known-good UI starter that demonstrates minimal redraws and touch handling.
- `scripts/scaffold_platformio_tab5.py`: safe project scaffold helper.
