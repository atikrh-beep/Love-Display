#include <U8g2lib.h>
#include <Wire.h>
#include <avr/pgmspace.h>
#include <string.h>

U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// LYRICS
const char lyrics[][40] PROGMEM = {
  "Secrets I have held in my heart",
  "Are harder to hide than I thought",
  "Maybe I just wanna be yours",
  "I wanna be yours",
  "I wanna be yours",
  "Wanna be yours",
  "Wanna be yours",
  "Wanna be yours",
  "Wanna be yours",
  "Wanna be yours",
  "Wanna be yours",
  "Wanna be yours",
  "Wanna be yours"
};

const int TOTAL_LINES = sizeof(lyrics) / sizeof(lyrics[0]);

// ORIGINAL TIMING - UNCHANGED
const unsigned int lineTime[] PROGMEM = {
  3550, 3550, 3550,
  1780, 1780,
  1780, 1780, 1780, 1780, 1780, 1780, 1780, 1780
};

const unsigned long START_DELAY = 6500;
const unsigned long TYPE_TIME = 750;


// BASIC HEART
void heart(int x, int y, int r) {
  if (r < 1) return;

  u8g2.drawDisc(x - r, y, r);
  u8g2.drawDisc(x + r, y, r);

  u8g2.drawTriangle(
    x - 2 * r, y + 1,
    x + 2 * r + 1, y + 1,
    x, y + 2 * r + 1
  );
}


// SMALL OUTLINE-STYLE SPARKLE
void sparkle(int x, int y, int size) {
  u8g2.drawVLine(x, y - size, size * 2 + 1);
  u8g2.drawHLine(x - size, y, size * 2 + 1);
}


// ANIMATED BACKGROUND PARTICLES
void particles(unsigned long t) {
  const int px[] = {8, 27, 48, 79, 101, 120, 15, 112};
  const int py[] = {17, 49, 10, 54, 19, 45, 34, 32};

  for (int i = 0; i < 8; i++) {
    int x = (px[i] + (t / 120 + i * 3) % 9) % 128;
    int y = (py[i] + (t / 180 + i * 2) % 7) % 64;

    if ((t / 130 + i) % 3 == 0) {
      sparkle(x, y, 2);
    } else {
      u8g2.drawPixel(x, y);
    }
  }
}


// OPENING ANIMATION
void openingFrame(unsigned long t) {
  int beat = 9 + ((t / 300) % 2) * 3;
  int phase = (t / 180) % 8;

  u8g2.firstPage();

  do {
    particles(t);

    // CENTRAL HEART
    heart(64, 27, beat);

    // ORBITING MINI HEARTS
    int hx[] = {64, 91, 105, 91, 64, 37, 23, 37};
    int hy[] = {7, 14, 27, 43, 51, 43, 27, 14};

    heart(hx[phase], hy[phase], 2);
    heart(hx[(phase + 4) % 8], hy[(phase + 4) % 8], 2);

    sparkle(64, 5, 2);
    sparkle(12, 12, 2);
    sparkle(116, 12, 2);

  } while (u8g2.nextPage());
}


// TYPEWRITER EFFECT
void typed(const char *s, int n, int y) {
  int len = strlen(s);
  int x = (128 - len * 7) / 2;

  for (int k = 0; k < len && k < n; k++) {
    u8g2.drawGlyph(x + k * 7, y, s[k]);
  }
}


// START SCREEN
void bigHeart(int r, bool prompt) {
  u8g2.firstPage();

  do {
    heart(64, 22, r);

    if (prompt) {
      u8g2.drawStr(29, 60, "Press S");
    }

  } while (u8g2.nextPage());
}


// LYRIC TRANSITION ANIMATION
void transitionFrame(unsigned long t, unsigned long length) {
  int r = (t + 300 - length) / 25;

  if (r < 1) r = 1;
  if (r > 13) r = 13;

  u8g2.firstPage();

  do {
    // EXPANDING CENTRAL HEART
    heart(64, 25, r);

    // SURROUNDING PARTICLES
    for (int i = 0; i < 8; i++) {
      int x = 64 + ((i % 4) - 2) * (r + 5);
      int y = 25 + ((i / 4) ? 1 : -1) * (r + 5);

      if (x >= 2 && x < 126 && y >= 2 && y < 62) {
        u8g2.drawPixel(x, y);
      }
    }

    sparkle(64, 5, 2);

  } while (u8g2.nextPage());
}


// DISPLAY EACH LYRIC
void playLine(int i, unsigned long start, unsigned long length) {
  char a[40];

  strcpy_P(a, lyrics[i]);

  char *b = a + strlen(a);

  // SPLIT LONG LYRICS INTO TWO ROWS
  if (strlen(a) > 18) {
    int c = 18;

    while (c > 0 && a[c] != ' ') {
      c--;
    }

    a[c] = '\0';
    b = a + c + 1;
  }

  int total = strlen(a) + strlen(b);

  while (millis() - start < length) {
    unsigned long t = millis() - start;

    int n = min(
      (unsigned long)total,
      t * total / TYPE_TIME
    );

    int beat = 2 + (t / 445) % 2;

    u8g2.firstPage();

    do {
      // EXISTING 300 MS TRANSITION WINDOW
      if (t + 300 > length) {
        transitionFrame(t, length);
      }

      else {
        // ANIMATED BACKGROUND
        particles(t);

        // BEATING SIDE HEARTS
        heart(20, 7, beat);
        heart(108, 7, beat);

        // LYRICS
        typed(a, n, *b ? 34 : 42);
        typed(b, n - strlen(a), 50);

        // SMALL DECORATIVE SPARKLES
        if ((t / 250) % 2 == 0) {
          sparkle(8, 30, 2);
          sparkle(120, 30, 2);
        }
      }

    } while (u8g2.nextPage());
  }
}


// CLOSING ANIMATION
void closingFrame(int r, unsigned long t) {
  u8g2.firstPage();

  do {
    // EXPANDING CENTRAL HEART
    heart(64, 25, r);

    // SURROUNDING HEARTS
    heart(64 - r - 8, 25, 2);
    heart(64 + r + 8, 25, 2);

    // SPARKLE BURST
    sparkle(64 - r - 5, 25 - r, 2);
    sparkle(64 + r + 5, 25 - r, 2);
    sparkle(64, 25 + r + 8, 2);

    particles(t);

  } while (u8g2.nextPage());
}


// INITIALIZATION
void setup() {
  Serial.begin(9600);

  u8g2.setBusClock(400000);
  u8g2.begin();

  // UPDATED FONT
  u8g2.setFont(u8g2_font_7x13_tf);

  bigHeart(10, true);
}


// MAIN PROGRAM
void loop() {
  int c = Serial.read();

  // WAIT FOR S OR s
  if (c != 's' && c != 'S') {
    return;
  }

  unsigned long next = millis();

  // OPENING ANIMATION
  unsigned long begin = next;
  next += START_DELAY;

  while (millis() - begin < START_DELAY) {
    openingFrame(millis() - begin);
  }

  // PLAY ALL LYRICS
  for (int i = 0; i < TOTAL_LINES; i++) {
    unsigned long len = pgm_read_word(&lineTime[i]);

    playLine(i, next, len);

    next += len;
  }

  // CLOSING ANIMATION
  unsigned long closeStart = millis();

  for (int r = 2; r <= 14; r++) {
    closingFrame(r, millis() - closeStart);
    delay(150);
  }

  delay(2000);

  // RETURN TO START SCREEN
  bigHeart(10, true);

  // CLEAR SERIAL INPUT
  while (Serial.available()) {
    Serial.read();
  }
}
