#include <M5Unified.h>

namespace {

struct TouchState {
  bool pressed = false;
  int32_t x = -1;
  int32_t y = -1;
};

TouchState last_touch{};
uint32_t last_uptime_sec = UINT32_MAX;

constexpr int kMarkerRadius = 10;
constexpr int kStatusX = 20;
constexpr int kTouchY = 70;
constexpr int kUptimeY = 100;

TouchState to_touch_state(const M5Touch::Detail& detail) {
  TouchState state;
  state.pressed = detail.isPressed();
  state.x = detail.x;
  state.y = detail.y;
  return state;
}

void draw_static_ui() {
  M5.Display.fillScreen(TFT_BLACK);

  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setTextSize(2);
  M5.Display.setCursor(20, 20);
  M5.Display.print("Tab5: Hello UI");

  M5.Display.setTextSize(1);
  M5.Display.setCursor(20, 46);
  M5.Display.print("Minimal redraw starter using M5Unified + M5GFX");
}

void clear_touch_marker(const TouchState& state) {
  if (state.pressed) {
    M5.Display.fillCircle(state.x, state.y, kMarkerRadius + 2, TFT_BLACK);
  }
}

void redraw_status(const TouchState& touch, uint32_t uptime_sec) {
  M5.Display.fillRect(kStatusX, kTouchY, 420, 44, TFT_BLACK);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setCursor(kStatusX, kTouchY);

  if (touch.pressed) {
    M5.Display.printf("Touch: pressed  x=%ld y=%ld", (long)touch.x, (long)touch.y);
    M5.Display.fillCircle(touch.x, touch.y, kMarkerRadius, TFT_GREEN);
  } else {
    M5.Display.print("Touch: not pressed");
  }

  M5.Display.fillRect(kStatusX, kUptimeY, 240, 18, TFT_BLACK);
  M5.Display.setCursor(kStatusX, kUptimeY);
  M5.Display.printf("Uptime: %lus", (unsigned long)uptime_sec);
}

bool state_changed(const TouchState& next_touch, uint32_t uptime_sec) {
  if (next_touch.pressed != last_touch.pressed) {
    return true;
  }

  if (next_touch.pressed && (next_touch.x != last_touch.x || next_touch.y != last_touch.y)) {
    return true;
  }

  return uptime_sec != last_uptime_sec;
}

}  // namespace

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  Serial.begin(115200);
  Serial.println("[Tab5] boot");

  draw_static_ui();
}

void loop() {
  M5.update();

  const TouchState touch = to_touch_state(M5.Touch.getDetail());
  const uint32_t uptime_sec = millis() / 1000;

  if (!state_changed(touch, uptime_sec)) {
    delay(5);
    return;
  }

  clear_touch_marker(last_touch);
  redraw_status(touch, uptime_sec);

  last_touch = touch;
  last_uptime_sec = uptime_sec;
}
