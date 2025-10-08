#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define PULSE_INPUT A0
#define BUZZER_PIN 3
#define LED_PIN 4

#define WAVE_HEIGHT 32
#define WAVE_TOP 5
#define WAVE_LEFT 0
#define WAVE_WIDTH 128

int waveBuffer[WAVE_WIDTH];
int waveIndex = 0;

unsigned long startTime = 0;
const unsigned long measureDuration = 30000; // 30s
int beatCount = 0;
bool finalResultShown = false;

int threshold = 550;
bool pulseDetected = false;

void drawHeartIcon(int16_t x, int16_t y) {
  display.fillCircle(x + 3, y + 3, 3, SSD1306_WHITE);
  display.fillCircle(x + 9, y + 3, 3, SSD1306_WHITE);
  display.fillTriangle(x, y + 5, x + 12, y + 5, x + 6, y + 13, SSD1306_WHITE);
}

void showStartup() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor((SCREEN_WIDTH - 72) / 2, (SCREEN_HEIGHT - 8) / 2);
  display.print("shadowspark.cc");
  display.display();
  delay(2000);
  display.clearDisplay();
  display.display();
}

void showFinalResult(int bpm) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor((SCREEN_WIDTH - 84) / 2, 20);
  display.print("YOUR BPM IS");

  display.setTextSize(3);
  int16_t x = (SCREEN_WIDTH - (bpm < 100 ? 36 : 54)) / 2;
  display.setCursor(x, 35);
  display.print(bpm);
  display.display();

  delay(5000); // Show result for 5 seconds
}

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  showStartup();  // <<<--- Added startup screen here

  for (int i = 0; i < WAVE_WIDTH; i++) {
    waveBuffer[i] = WAVE_TOP + WAVE_HEIGHT / 2;
  }

  startTime = millis();
}

void loop() {
  int signal = analogRead(PULSE_INPUT);

  // Beat detection
  static bool prevHigh = false;
  if (signal > threshold && !prevHigh && !finalResultShown) {
    prevHigh = true;
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    delay(20);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    beatCount++;
  }
  if (signal < threshold) prevHigh = false;

  // ECG waveform
  int value = map(signal, 500, 800, WAVE_TOP, WAVE_TOP + WAVE_HEIGHT);
  waveBuffer[waveIndex] = constrain(value, WAVE_TOP, WAVE_TOP + WAVE_HEIGHT);
  waveIndex = (waveIndex + 1) % WAVE_WIDTH;

  // BPM calculation
  static unsigned long lastBpmCalc = 0;
  static int lastBeatCount = 0;
  static int displayBPM = 0;
  if (millis() - lastBpmCalc > 1000) {
    displayBPM = (beatCount - lastBeatCount) * 60;
    lastBeatCount = beatCount;
    lastBpmCalc = millis();
  }

  // Draw everything (same style as your version)
  display.clearDisplay();
  for (int x = 1; x < WAVE_WIDTH; x++) {
    display.drawLine(x - 1, waveBuffer[(waveIndex + x - 1) % WAVE_WIDTH],
                     x, waveBuffer[(waveIndex + x) % WAVE_WIDTH],
                     SSD1306_WHITE);
  }
  display.drawLine(0, WAVE_TOP + WAVE_HEIGHT + 1, WAVE_WIDTH - 1,
                   WAVE_TOP + WAVE_HEIGHT + 1, SSD1306_WHITE);

  drawHeartIcon(8, 45);
  display.setTextSize(2);
  display.setCursor(25, 45);

  if (!finalResultShown) {
    display.print(displayBPM);
  } else {
    int finalBPM = (beatCount * 60) / (measureDuration / 1000);
    display.print(finalBPM);
  }

  display.setTextSize(1);
  display.setCursor(60, 53);
  display.print("BPM");

  unsigned long elapsed = millis() - startTime;
  int barWidth = map(elapsed, 0, measureDuration, 0, SCREEN_WIDTH);
  display.fillRect(0, SCREEN_HEIGHT - 3, barWidth, 3, SSD1306_WHITE);
  display.display();

  // Show result after 30 seconds
  if (!finalResultShown && elapsed >= measureDuration) {
    finalResultShown = true;
    int finalBPM = (beatCount * 60) / (measureDuration / 1000);
    showFinalResult(finalBPM);

    // Reset for new measurement
    beatCount = 0;
    startTime = millis();
    finalResultShown = false;
  }

  delay(20);
}
