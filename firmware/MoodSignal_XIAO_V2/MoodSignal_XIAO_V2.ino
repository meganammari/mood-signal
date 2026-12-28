
#include <SPI.h>
#include <math.h>
#include <string.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>

// ========================================
// AI MAKERS LAB
// MOOD SIGNAL V2.1 — STUDENT EDITION
// ========================================
// Board: Seeed Studio XIAO ESP32-C3
// Display: Waveshare 1.28" GC9A01
// Resolution: 240 x 240 pixels
// ========================================


// 01 — HARDWARE CONNECTIONS

#define LCD_SCK  D5
#define LCD_MOSI D10
#define LCD_CS   D1
#define LCD_DC   D2
#define LCD_RST  D3

#define BTN_PLUS  D4
#define BTN_MINUS D7

// Fast hardware SPI
Adafruit_GC9A01A display(
  &SPI,
  LCD_DC,
  LCD_CS,
  LCD_RST
);

// LCD VCC and BL connect to 3V3.
// LCD GND connects to GND.
// Each button connects its input pin to GND.


// 02 — DESIGN YOUR EMOTIONS

struct Mood {
  const char* name;
  uint16_t color;
  uint8_t eyes;
  uint8_t mouth;
  uint8_t detail;
};

// Customize the names, colors and expressions!

const Mood moods[] = {
  {"GRIEF",          0xF81F, 13, 5, 2},
  {"FEARFUL",        0xF99F,  3, 6, 5},
  {"GUILTY",         0xD0FF, 13, 4, 0},
  {"JEALOUS",        0xC0FF,  9, 8, 0},
  {"ANGRY",          0xB81F,  5, 4, 4},
  {"DISCOURAGED",    0xA81F, 13, 4, 0},
  {"WORRIED",        0xA39F,  6, 7, 5},
  {"DISAPPOINTED",   0x8BFF, 13, 4, 0},
  {"OVERWHELMED",    0x7DFF, 11, 6, 5},
  {"IRRITATED",      0x5DFF,  9, 3, 4},
  {"FRUSTRATED",     0x3DFF, 12, 4, 0},
  {"BORED",          0x6D7F,  4, 3, 0},
  {"NEUTRAL",        0x07FF,  0, 2, 0},
  {"PLAYFULNESS",    0x57FF,  8, 8, 1},
  {"CONTENTMENT",    0x7FEF,  2, 9, 0},
  {"HOPEFULNESS",    0x87F0,  1, 2, 3},
  {"OPTIMISM",       0x7FE0,  1, 0, 3},
  {"EXPECTATION",    0xAFE0,  7, 9, 3},
  {"EAGERNESS",      0xCFE0,  3, 6, 0},
  {"HAPPINESS",      0xFFE0,  1, 0, 1},
  {"ENTHUSIASM",     0xFD60,  1, 5, 3},
  {"TRANQUILITY",    0xFFAA,  2, 9, 0},
  {"PEACE",          0xFFCC,  2, 2, 0},
  {"JOY",            0xFFE0,  1, 1, 1},
  {"LOVE AND BLISS", 0xFEA0, 10, 0, 6}
};

const int MOOD_COUNT = sizeof(moods) / sizeof(moods[0]);

// Start with the neutral expression.
int currentMood = 12;

int lastPlus = HIGH;
int lastMinus = HIGH;

unsigned long lastPress = 0;
const unsigned long DEBOUNCE_MS = 200;


// 03 — DRAWING TOOLS

// Create a darker version of a color.
uint16_t dimColor(uint16_t c) {
  uint16_t r = ((c >> 11) & 31) / 5;
  uint16_t g = ((c >> 5) & 63) / 5;
  uint16_t b = (c & 31) / 5;

  return (r << 11) | (g << 5) | b;
}

// Draw a thick line.
void stroke(int x1, int y1, int x2, int y2,
            uint16_t color) {

  display.drawLine(x1, y1, x2, y2, color);
  display.drawLine(x1+1, y1, x2+1, y2, color);
  display.drawLine(x1, y1+1, x2, y2+1, color);
}

// Draw a smooth quadratic curve.
void curve(int x1, int y1, int cx, int cy,
           int x2, int y2, uint16_t color) {

  float px = x1;
  float py = y1;

  for (int i = 1; i <= 24; i++) {

    float t = i / 24.0f;
    float u = 1.0f - t;

    float x = u*u*x1 + 2*u*t*cx + t*t*x2;
    float y = u*u*y1 + 2*u*t*cy + t*t*y2;

    stroke(roundf(px), roundf(py),
           roundf(x), roundf(y), color);

    px = x;
    py = y;
  }
}

// Draw a star.
void star(int x, int y, uint16_t color) {

  stroke(x, y-9, x, y+9, color);
  stroke(x-8, y, x+8, y, color);
}

// Draw a heart.
void heart(int x, int y, uint16_t color) {

  display.fillCircle(x-5, y-4, 6, color);
  display.fillCircle(x+5, y-4, 6, color);

  display.fillTriangle(
    x-11, y-2,
    x+11, y-2,
    x, y+12,
    color
  );
}


// 04 — DESIGN THE EYES

void drawEyes(uint8_t style, uint16_t c) {

  switch (style) {

    case 0: // Normal
      display.fillCircle(92,120,7,c);
      display.fillCircle(148,120,7,c);
      break;

    case 1: // Happy closed eyes
      curve(79,124,92,102,105,124,c);
      curve(135,124,148,102,161,124,c);
      break;

    case 2: // Peaceful
      curve(79,116,92,130,105,116,c);
      curve(135,116,148,130,161,116,c);
      break;

    case 3: // Wide eyes
      display.fillCircle(92,120,11,c);
      display.fillCircle(148,120,11,c);
      break;

    case 4: // Bored
      stroke(81,120,103,120,c);
      stroke(137,120,159,120,c);
      break;

    case 5: // Angry
      stroke(78,105,104,117,c);
      stroke(162,105,136,117,c);
      display.fillCircle(92,126,6,c);
      display.fillCircle(148,126,6,c);
      break;

    case 6: // Worried
      curve(79,112,89,98,103,110,c);
      curve(137,110,151,98,161,112,c);
      display.fillCircle(92,125,5,c);
      display.fillCircle(148,125,5,c);
      break;

    case 7: // Sparkling
      star(92,120,c);
      star(148,120,c);
      break;

    case 8: // Winking
      curve(79,124,92,107,105,124,c);
      display.fillCircle(148,120,7,c);
      break;

    case 9: // Unimpressed
      display.fillCircle(92,123,6,c);
      display.fillCircle(148,123,6,c);
      stroke(80,114,104,114,c);
      stroke(136,114,160,114,c);
      break;

    case 10: // Heart eyes
      heart(92,120,c);
      heart(148,120,c);
      break;

    case 11: // Overwhelmed
      display.drawCircle(92,120,12,c);
      display.drawCircle(148,120,12,c);
      display.fillCircle(92,120,4,c);
      display.fillCircle(148,120,4,c);
      break;

    case 12: // Squeezed eyes
      stroke(81,111,102,129,c);
      stroke(102,111,81,129,c);
      stroke(138,111,159,129,c);
      stroke(159,111,138,129,c);
      break;

    case 13: // Sad
      curve(79,119,92,133,105,119,c);
      curve(135,119,148,133,161,119,c);
      break;
  }
}


// 05 — DESIGN THE MOUTH

void drawMouth(uint8_t style, uint16_t c) {

  switch (style) {

    case 0: // Smile
      curve(96,158,120,187,144,158,c);
      break;

    case 1: // Joyful grin
      curve(91,153,120,197,149,153,c);
      stroke(95,155,145,155,c);
      break;

    case 2: // Gentle smile
      curve(104,162,120,174,136,162,c);
      break;

    case 3: // Flat
      stroke(105,166,135,166,c);
      break;

    case 4: // Frown
      curve(96,178,120,148,144,178,c);
      break;

    case 5: // Open mouth
      display.drawRoundRect(107,155,26,25,12,c);
      display.drawRoundRect(108,156,24,23,11,c);
      break;

    case 6: // Surprised
      display.fillCircle(120,167,13,c);
      display.fillCircle(120,167,7,0x0000);
      break;

    case 7: // Anxious
      curve(98,169,108,157,120,169,c);
      curve(120,169,132,181,142,169,c);
      break;

    case 8: // Smirk
      curve(101,168,127,175,143,155,c);
      break;

    case 9: // Content smile
      curve(109,162,120,172,131,162,c);
      break;
  }
}


// 06 — ADD EXPRESSIVE DETAILS

void drawDetail(uint8_t detail, uint16_t c) {

  switch (detail) {

    case 0: // No extra detail
      break;

    case 1: // Cheeks
      display.fillCircle(70,153,4,dimColor(c));
      display.fillCircle(170,153,4,dimColor(c));
      break;

    case 2: // Tears
      display.fillCircle(75,150,4,c);
      stroke(75,150,75,163,c);
      break;

    case 3: // Sparkle
      star(173,88,c);
      break;

    case 4: // Frustration mark
      stroke(171,89,183,96,c);
      stroke(183,96,173,107,c);
      break;

    case 5: // Sweat drop
      display.fillCircle(172,141,5,c);
      stroke(172,132,172,141,c);
      break;

    case 6: // Little heart
      heart(120,78,c);
      break;
  }
}


// 07 — DRAW THE CURVED LABEL

void drawCurvedLabel(const char* text, uint16_t color) {

  int count = strlen(text);

  const float radius = 102.0f;
  const float spacing = 0.120f;

  GFXcanvas1 letter(6,8);

  letter.setTextSize(1);
  letter.setTextWrap(false);
  letter.setTextColor(1);

  for (int i = 0; i < count; i++) {

    letter.fillScreen(0);
    letter.setCursor(0,0);
    letter.print(text[i]);

    float angle =
      (i - (count - 1) / 2.0f) * spacing;

    float cs = cosf(angle);
    float sn = sinf(angle);

    float centerX = 120 + radius * sn;
    float centerY = 120 - radius * cs;

    for (int py = 0; py < 8; py++) {
      for (int px = 0; px < 6; px++) {

        if (!letter.getPixel(px,py)) continue;

        float dx = (px - 2.5f) * 1.6f;
        float dy = (py - 3.5f) * 1.6f;

        int x = roundf(
          centerX + dx * cs - dy * sn
        );

        int y = roundf(
          centerY + dx * sn + dy * cs
        );

        display.fillRect(x,y,2,2,color);
      }
    }
  }
}


// 08 — COMBINE EVERYTHING

void drawMood() {

  Mood m = moods[currentMood];

  // Clear the screen.
  display.fillScreen(0x0000);

  // Draw the face outline.
  uint16_t dark = dimColor(m.color);

  display.drawCircle(120,133,84,dark);
  display.drawCircle(120,133,83,dark);

  // Draw the individual expression.
  drawCurvedLabel(m.name,m.color);
  drawEyes(m.eyes,m.color);
  drawMouth(m.mouth,m.color);
  drawDetail(m.detail,m.color);

  // Send information to the Serial Monitor.
  Serial.print("Mood ");
  Serial.print(currentMood + 1);
  Serial.print("/");
  Serial.print(MOOD_COUNT);
  Serial.print(": ");
  Serial.println(m.name);
}


// 09 — START THE DEVICE

void setup() {

  Serial.begin(115200);

  pinMode(BTN_PLUS, INPUT_PULLUP);
  pinMode(BTN_MINUS, INPUT_PULLUP);

  // Initialize hardware SPI using our existing wiring.
  SPI.begin(LCD_SCK, -1, LCD_MOSI, LCD_CS);

  // Run the display at 20 MHz.
  display.begin(20000000);

  drawMood();
}


// 10 — MAKE IT INTERACTIVE

void loop() {

  int plusState = digitalRead(BTN_PLUS);
  int minusState = digitalRead(BTN_MINUS);

  // Debounce: avoid accidental repeated presses.
  if (millis() - lastPress > DEBOUNCE_MS) {

    // PLUS: next expression.
    if (plusState == LOW && lastPlus == HIGH) {

      currentMood++;

      if (currentMood >= MOOD_COUNT) {
        currentMood = MOOD_COUNT - 1;
      }

      drawMood();
      lastPress = millis();
    }

    // MINUS: previous expression.
    if (minusState == LOW && lastMinus == HIGH) {

      currentMood--;

      if (currentMood < 0) {
        currentMood = 0;
      }

      drawMood();
      lastPress = millis();
    }
  }

  lastPlus = plusState;
  lastMinus = minusState;
}

// ========================================
// YOUR CHALLENGE
//
// Create your own character.
// Change its expressions and colors.
// Invent a new way to interact with it.
//
// INPUT → CODE → OUTPUT
// ========================================
