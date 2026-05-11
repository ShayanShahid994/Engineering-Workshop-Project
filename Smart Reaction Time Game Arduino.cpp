#include <Wire.h>
#include <EEPROM.h>
#define LCD_ADDR 0x27
#define EEPROM_HIGH_SCORE 0

void lcdSend(uint8_t data, uint8_t mode) {
  uint8_t high = (data & 0xF0) | mode | 0x08;
  uint8_t low  = ((data << 4) & 0xF0) | mode | 0x08;
  Wire.beginTransmission(LCD_ADDR);
  Wire.write(high | 0x04); Wire.write(high);
  Wire.write(low  | 0x04); Wire.write(low);
  Wire.endTransmission();
  delayMicroseconds(50);
}

void lcdInit() {
  delay(50);
  lcdSend(0x33, 0); lcdSend(0x32, 0);
  lcdSend(0x28, 0); lcdSend(0x0C, 0);
  lcdSend(0x06, 0); lcdSend(0x01, 0);
  delay(5);
}

void lcdPrint(const char *str) {
  while (*str) lcdSend(*str++, 1);
}

void lcdSetCursor(uint8_t col, uint8_t row) {
  uint8_t offsets[] = {0x00, 0x40};
  lcdSend(0x80 | (col + offsets[row]), 0);
}

void lcdClear() {
  lcdSend(0x01, 0);
  delay(5);
}

int L[] = {2, 3, 4, 5};
int B[] = {6, 7, 8, 9};
int bz = 13;
int r, s = 0, w = 0;
long st, rt, bt = 9999;
int d = 2000;
int minDelay = 2000;
int hitCount = 0;
int combo = 0;
int totalHits = 0;
long totalRT = 0;
int highScore = 0;
bool g = false;
int difficulty = 1;

void correctSound() {
  digitalWrite(bz, HIGH); delay(80);
  digitalWrite(bz, LOW);  delay(80);
  digitalWrite(bz, HIGH); delay(80);
  digitalWrite(bz, LOW);
}

void wrongSound() {
  digitalWrite(bz, HIGH); delay(600);
  digitalWrite(bz, LOW);
}

void endSound() {
  for(int i = 0; i < 5; i++) {
    digitalWrite(bz, HIGH); delay(100);
    digitalWrite(bz, LOW);  delay(100);
  }
}

void startSound() {
  digitalWrite(bz, HIGH); delay(200);
  digitalWrite(bz, LOW);  delay(100);
  digitalWrite(bz, HIGH); delay(200);
  digitalWrite(bz, LOW);
}

void flashAllLEDs() {
  for (int j = 0; j < 4; j++) digitalWrite(L[j], HIGH);
  delay(100);
  for (int j = 0; j < 4; j++) digitalWrite(L[j], LOW);
}

void flashLED(int ledPin) {
  for (int j = 0; j < 3; j++) {
    digitalWrite(ledPin, HIGH); delay(100);
    digitalWrite(ledPin, LOW);  delay(100);
  }
}

void printScore() {
  char buf[8];
  lcdSetCursor(0, 0);
  lcdPrint("S:");
  itoa(s, buf, 10);
  lcdPrint(buf);
  lcdPrint(" W:");
  itoa(w, buf, 10);
  lcdPrint(buf);
  lcdSetCursor(9, 0);
  lcdPrint("C:");
  itoa(combo, buf, 10);
  lcdPrint(buf);
}

void printRT() {
  char buf[8];
  lcdSetCursor(0, 1);
  lcdPrint("RT:");
  long displayRT = (rt > 999) ? 999 : rt;
  itoa(displayRT, buf, 10);
  lcdPrint(buf);
  lcdPrint("ms");
  lcdSetCursor(9, 1);
  lcdPrint("B:");
  itoa(bt, buf, 10);
  lcdPrint(buf);
}

void printAvgRT() {
  char buf[8];
  lcdClear();
  lcdSetCursor(0, 0);
  lcdPrint("Avg RT:");
  long avgRT = (totalHits > 0) ? (totalRT / totalHits) : 0;
  itoa(avgRT, buf, 10);
  lcdPrint(buf);
  lcdPrint("ms");
  lcdSetCursor(0, 1);
  lcdPrint("Total:");
  itoa(totalHits, buf, 10);
  lcdPrint(buf);
  lcdPrint(" hits");
}

void saveDifficulty() {
  if (difficulty == 1) {
    minDelay = 2000;
  } else if (difficulty == 2) {
    minDelay = 1200;
  } else {
    minDelay = 400;
  }
  d = minDelay;
}

void difficultyMenu() {
  lcdClear();
  lcdSetCursor(0, 0);
  lcdPrint("Difficulty:");
  lcdSetCursor(0, 1);
  lcdPrint("1=Easy 2=Med 3=Hard");
  
  bool selected = false;
  while (!selected) {
    for (int i = 0; i < 3; i++) {
      if (digitalRead(B[i]) == LOW) {
        difficulty = i + 1;
        saveDifficulty();
        selected = true;
        startSound();
        delay(200);
        break;
      }
    }
  }
}

void waitForInput(const char* line1, const char* line2) {
  lcdClear();
  lcdSetCursor(0, 0); lcdPrint(line1);
  lcdSetCursor(0, 1); lcdPrint(line2);
  
  bool pressed = false;
  while (!pressed) {
    for (int i = 0; i < 4; i++) {
      if (digitalRead(B[i]) == LOW) {
        pressed = true;
        startSound();
        delay(300);
        break;
      }
    }
  }
}

void resetGame() {
  s = 0; w = 0; rt = 0; bt = 9999; d = minDelay;
  hitCount = 0; combo = 0; totalHits = 0; totalRT = 0;
  for (int i = 0; i < 4; i++) digitalWrite(L[i], LOW);
  lcdClear();
  printScore();
  printRT();
  g = true;
}

void gameOverRestart() {
  bool state = false;
  lcdClear();
  lcdSetCursor(0, 0);
  lcdPrint("Press any button");
  lcdSetCursor(3, 1);
  lcdPrint("to restart");
  
  while (true) {
    state = !state;
    for (int i = 0; i < 4; i++) {
      digitalWrite(L[i], state ? HIGH : LOW);
      if (digitalRead(B[i]) == LOW) {
        startSound();
        delay(200);
        difficultyMenu();
        resetGame();
        return;
      }
    }
    delay(300);
  }
}

void setup() {
  Wire.begin();
  delay(1000);
  lcdInit();
  for (int i = 0; i < 4; i++) {
    pinMode(L[i], OUTPUT);
    pinMode(B[i], INPUT_PULLUP);
  }
  pinMode(bz, OUTPUT);
  digitalWrite(bz, LOW);
  randomSeed(analogRead(0));
  
  EEPROM.get(EEPROM_HIGH_SCORE, highScore);
  if (highScore == 65535) highScore = 0;

  waitForInput("Press any button", "    to start");
  difficultyMenu();
  resetGame();
}

void loop() {
  if (!g) return;

  delay(random(500, d));
  r = random(0, 4);
  digitalWrite(L[r], HIGH);
  st = millis();

  bool h = false;
  while (!h) {
    if (millis() - st > 4000) {
      w++;
      combo = 0;
      flashLED(L[r]);
      wrongSound();
      h = true;
    }

    for (int i = 0; i < 4; i++) {
      if (digitalRead(B[i]) == LOW) {
        rt = millis() - st;
        if (i == r) {
          s += 10;
          combo++;
          totalHits++;
          totalRT += rt;
          hitCount++;
          if (hitCount >= 5) {
            if (d > minDelay / 2) d -= 200;
            hitCount = 0;
          }
          if (rt < bt) bt = rt;
          flashAllLEDs();
          correctSound();
        } else {
          s = (s >= 5) ? s - 5 : 0;
          w++;
          combo = 0;
          wrongSound();
        }
        h = true;
        delay(200);
      }
    }
  }

  digitalWrite(L[r], LOW);
  printScore();
  printRT();

  if (w >= 5) {
    g = false;
    lcdClear();
    lcdSetCursor(0, 0);
    lcdPrint("FINAL SCORE:");
    char buf[6];
    itoa(s, buf, 10);
    lcdPrint(buf);
    lcdSetCursor(0, 1);
    lcdPrint("BEST RT:");
    itoa(bt, buf, 10);
    lcdPrint(buf);
    lcdPrint("ms");

    if (s > highScore) {
      highScore = s;
      EEPROM.put(EEPROM_HIGH_SCORE, highScore);
    }

    endSound();
    delay(3000);
    printAvgRT();
    delay(3000);
    gameOverRestart();
  }
}