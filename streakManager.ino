#include <EEPROM.h>

// ===================== 7-SEGMENT DISPLAY =====================
int latch = 9;
int clock = 10;
int data  = 8;

int digitPins[4] = {2, 3, 4, 5};

unsigned char table[] = {
  0x3f,0x06,0x5b,0x4f,0x66,
  0x6d,0x7d,0x07,0x7f,0x6f
};

int digits[4];

// ===================== SENSOR + BUZZER =====================
const int SENSOR_PIN = A0;
const int BUZZER_PIN = 11;

const int BUZZ_ADD_TONE = 523;
const int BUZZ_SUB_TONE = 392;
const int BUZZ_RESET_TONE = 262;
const int BUZZ_ERROR_TONE = 132;

// ===================== COUNTER =====================
int counterValue = 0;

// ===================== DEBOUNCE (NON-BLOCKING) =====================
int lastRawSensor = -1;
int lastStableSensor = -1;
unsigned long lastChangeTime = 0;
const int debounceMs = 30;

// ===================== SEQUENCE (non-blocking) =====================
bool seqActive = false;
int seqIndex = 0;
unsigned long seqTimer = 0;
int lastSequenceTrigger = -1;

// ===================== DISPLAY =====================
void sendToShiftRegister(int num) {
  digitalWrite(latch, LOW);
  shiftOut(data, clock, MSBFIRST, table[num]);
  digitalWrite(latch, HIGH);
}

void showDigit(int pos, int num) {
  for (int i = 0; i < 4; i++) {
    digitalWrite(digitPins[i], HIGH);
  }

  sendToShiftRegister(num);
  digitalWrite(digitPins[pos], LOW);

  delayMicroseconds(2000); // safe refresh timing
}

void splitNumber(int n) {
  digits[0] = (n / 1000) % 10;
  digits[1] = (n / 100) % 10;
  digits[2] = (n / 10) % 10;
  digits[3] = n % 10;
}

// ===================== ACTIONS =====================
void addOne() {
  counterValue++;
  tone(BUZZER_PIN, BUZZ_ADD_TONE, 120);
}

void subtractOne() {
  if (counterValue > 0) {
    counterValue--;
    tone(BUZZER_PIN, BUZZ_SUB_TONE, 120);
  } else {
    tone(BUZZER_PIN, BUZZ_ERROR_TONE, 150);
  }
}

void resetCounter() {
  counterValue = 0;
  lastSequenceTrigger = -1;
  tone(BUZZER_PIN, BUZZ_RESET_TONE, 150);
}

// ===================== SEQUENCE =====================
void startSequence(int level) {
  if (level > 0 && level % 10 == 0) {

    // only trigger once per exact value
    if (level == lastSequenceTrigger) return;

    lastSequenceTrigger = level;

    seqActive = true;
    seqIndex = 0;
    seqTimer = millis();
  }
}

void updateSequence() {
  if (!seqActive) return;

  if (millis() - seqTimer >= 150) {
    int freq = 200 + (seqIndex * 200);
    tone(BUZZER_PIN, freq, 100);

    seqIndex++;
    seqTimer = millis();

    if (seqIndex >= 5) {
      seqActive = false;
    }
  }
}

// ===================== INPUT (STABLE DEBOUNCE) =====================
void handleInput(int raw) {

  unsigned long now = millis();

  if (raw != lastRawSensor) {
    lastRawSensor = raw;
    lastChangeTime = now;
  }

  if (now - lastChangeTime < debounceMs) return;

  if (raw == lastStableSensor) return;

  lastStableSensor = raw;

  switch (raw) {
    case 119:
      addOne();
      break;

    case 32:
      subtractOne();
      break;

    case 0:
      resetCounter();
      break;
  }

  startSequence(counterValue);
}

// ===================== SETUP =====================
void setup() {
  Serial.begin(9600);

  EEPROM.get(0, counterValue);
  EEPROM.get(sizeof(int), lastSequenceTrigger);

  pinMode(latch, OUTPUT);
  pinMode(clock, OUTPUT);
  pinMode(data, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(digitPins[i], OUTPUT);
    digitalWrite(digitPins[i], HIGH);
  }
}

// ===================== LOOP =====================
void loop() {

  // 1. read sensor
  int sensor = analogRead(SENSOR_PIN);

    // >>> ADD THIS LINE <<<
  Serial.println(sensor);

  // 2. debounce + input handling
  handleInput(sensor);

  // 3. update buzzer sequence
  updateSequence();

  // 4. update display value
  splitNumber(counterValue);
  // 5. Save to EEPROM
  EEPROM.put(0, counterValue);
  EEPROM.put(sizeof(int), lastSequenceTrigger);

  // 5. ALWAYS refresh display
  for (int i = 0; i < 4; i++) {
    showDigit(i, digits[i]);
  }
}