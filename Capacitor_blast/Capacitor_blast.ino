#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_ADDR  0x3C
#define LED_GREEN  32
#define LED_YELLOW 33
#define LED_RED    13
#define BUZZER_PIN 25

Adafruit_SSD1306 display(128, 64, &Wire, -1);
bool oledReady = false;

void setLEDs(bool g, bool y, bool r) {
  digitalWrite(LED_GREEN,  g ? HIGH : LOW);
  digitalWrite(LED_YELLOW, y ? HIGH : LOW);
  digitalWrite(LED_RED,    r ? HIGH : LOW);
}

bool initOLED() {
  delay(300);
  Wire.begin(21, 22);
  Wire.setClock(400000);
  Wire.beginTransmission(OLED_ADDR);
  if (Wire.endTransmission() != 0) return false;
  return display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR, true, false);
}

void centerText(const char* s, int y, int size) {
  int w = strlen(s) * 6 * size;
  display.setTextSize(size);
  display.setCursor((128 - w) / 2, y);
  display.print(s);
}

void startFrame() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

// Stage 1: SYSTEM OK + loading bar (pct 0-100)
void showLoading(int pct) {
  if (!oledReady) return;
  startFrame();
  centerText("SYSTEM OK", 8, 2);
  display.drawRect(14, 40, 100, 10, SSD1306_WHITE);
  display.fillRect(16, 42, map(pct, 0, 100, 0, 96), 6, SSD1306_WHITE);
  display.display();
}

// Stage 2: CHARGING + percentage
void showCharging(int pct) {
  if (!oledReady) return;
  startFrame();
  centerText("CHARGING", 10, 2);
  char buf[8];
  snprintf(buf, sizeof(buf), "%d%%", pct);
  centerText(buf, 38, 3);
  display.display();
}

// Stage 3/4: DANGER
void showDanger() {
  if (!oledReady) return;
  startFrame();
  centerText("DANGER!", 24, 2);
  display.display();
}

// Stage 5: one-time BOOM
void showBoom() {
  if (!oledReady) return;
  startFrame();
  centerText("BOOM?", 20, 3);
  display.display();
}

// Stage 6: greeting
void showGreeting() {
  if (!oledReady) return;
  startFrame();
  display.drawCircle(32, 32, 27, SSD1306_WHITE);
  display.fillCircle(24, 24, 3, SSD1306_WHITE);
  display.fillCircle(40, 24, 3, SSD1306_WHITE);
  display.drawCircleHelper(32, 34, 13, 0x4 | 0x8, SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(68, 14); display.print("No blast");
  display.setCursor(68, 28); display.print("today :)");
  display.setCursor(68, 46); display.print("Welcome!");
  display.display();
}

void run25SecPrank() {
  if (oledReady) {
    display.invertDisplay(false);
    display.clearDisplay();
    display.display();
  }

  // STAGE 1: Calm Start - Green steady (3.5s), loading bar in 7 steps
  setLEDs(true, false, false);
  tone(BUZZER_PIN, 380, 400);
  for (int i = 0; i < 7; i++) {
    unsigned long s = millis();
    showLoading((i + 1) * 100 / 7);
    long wait = 500 - (long)(millis() - s);
    if (wait > 0) delay(wait);
  }

  // STAGE 2: Slow Tension - Yellow slow blink, 10 x 900ms (9.0s)
  setLEDs(false, false, false);
  for (int i = 0; i < 10; i++) {
    setLEDs(false, true, false);
    tone(BUZZER_PIN, 480 + (i * 35), 250);
    unsigned long s = millis();
    showCharging((i + 1) * 10);
    long wait = 450 - (long)(millis() - s);
    if (wait > 0) delay(wait);

    setLEDs(false, false, false);
    noTone(BUZZER_PIN);
    delay(450);
  }

  // STAGE 3: Rising Panic - Red accelerating blink, 25 cycles (~6.5s)
  showDanger();
  int halfPeriod = 180;
  int freq = 850;
  for (int i = 0; i < 25; i++) {
    setLEDs(false, false, true);
    tone(BUZZER_PIN, freq, halfPeriod);
    delay(halfPeriod);

    setLEDs(false, false, false);
    noTone(BUZZER_PIN);
    delay(halfPeriod);

    if (halfPeriod > 80) halfPeriod -= 4;
    freq += 35;
  }

  // STAGE 4: Critical - Red ultra-fast strobe, 22 x 90ms (2.0s)
  for (int i = 0; i < 22; i++) {
    setLEDs(false, false, true);
    tone(BUZZER_PIN, 1850 + (i * 25), 45);
    delay(45);

    setLEDs(false, false, false);
    noTone(BUZZER_PIN);
    delay(45);
  }

  // STAGE 5: Fake-Out Silence (1.5s) - BOOM? shown once, no sound
  noTone(BUZZER_PIN);
  setLEDs(false, false, false);
  showBoom();
  delay(1500);

  // STAGE 6: Happy Greeting - LED wave + melody + OLED (~2.5s)
  showGreeting();

  setLEDs(true, false, false);
  tone(BUZZER_PIN, 1047, 180);
  delay(220);

  setLEDs(false, true, false);
  tone(BUZZER_PIN, 1319, 180);
  delay(220);

  setLEDs(false, false, true);
  tone(BUZZER_PIN, 1568, 180);
  delay(220);

  setLEDs(true, true, true);
  tone(BUZZER_PIN, 2093, 350);
  delay(450);
  noTone(BUZZER_PIN);

  setLEDs(true, false, false);
  delay(1400);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  oledReady = initOLED();
  Serial.println(oledReady ? "OLED OK" : "OLED NOT FOUND");

  run25SecPrank();
}

void loop() {
  // Press EN/RST or type 'go' in Serial Monitor to replay
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.equalsIgnoreCase("go")) run25SecPrank();
  }
}