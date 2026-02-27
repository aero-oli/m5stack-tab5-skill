#include <M5Unified.h>

// Simple frame limiter
static uint32_t next_frame_ms = 0;
static constexpr uint32_t FRAME_MS = 33; // ~30 FPS

static void draw_frame(const M5Touch::Detail& touch) {
  // Clear background
  M5.Display.fillScreen(TFT_BLACK);

  // Header
  M5.Display.setTextSize(2);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setCursor(20, 20);
  M5.Display.printf("Tab5: Hello UI");

  // Touch indicator
  M5.Display.setTextSize(1);
  M5.Display.setCursor(20, 70);
  if (touch.isPressed()) {
    M5.Display.printf("Touch: pressed  x=%d y=%d", touch.x, touch.y);
    // Draw a small marker
    M5.Display.fillCircle(touch.x, touch.y, 10, TFT_GREEN);
  } else {
    M5.Display.printf("Touch: not pressed");
  }

  // Footer timing
  M5.Display.setCursor(20, 110);
  M5.Display.printf("millis=%lu", (unsigned long)millis());
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  Serial.begin(115200);
  Serial.println("[Tab5] boot");

  // Optional: set rotation (0..3) if user asks
  // M5.Display.setRotation(1);
}

void loop() {
  M5.update();

  // Frame timing
  const uint32_t now = millis();
  if ((int32_t)(now - next_frame_ms) < 0) {
    delay(1);
    return;
  }
  next_frame_ms = now + FRAME_MS;

  // Read touch (M5Unified provides touch details)
  auto t = M5.Touch.getDetail();
  draw_frame(t);
}
