#define BUZZER_PIN 32
#define BUTTON_PIN 27

// ===== NOTE FREQUENCY =====
#define C6  1047
#define Cs6 1109
#define D6  1175
#define Eb6 1245
#define E6  1319
#define F6  1397
#define Fs6 1480
#define G6  1568
#define Gs6 1661
#define A6  1760
#define Bb6 1865
#define B6  1976


// ===== Mario Theme (ท่อนต้น) =====
int melody[] = {
  // ---- ท่อนเปิด ----
  E6, E6, 0,  E6,
  0,  C6, E6, 0,
  G6, 0,  0,  0,
  G6, 0,  0,  0,

  // ---- ท่อนต่อ ----
  C6, 0,  0,  G6,
  0,  E6, 0,
  A6, 0,  B6, 0,
  Bb6, A6, 0,

};



int noteDurations[] = {
  // ---- ท่อนเปิด ----
  4,4,4,4,
  4,4,4,4,
  2,4,4,2,
  2,4,4,2,

  // ---- ท่อนต่อ ----
  2,4,4,4,
  4,4,2,
  4,4,4,4,
  4,4,2,

};


int notesCount = sizeof(melody) / sizeof(int);

// ===== SPEED CONTROL =====
// ตัวคูณเวลา (ยิ่งมาก = ช้าลง)
volatile int speedIdx = 2;   // เริ่ม = ปกติ
float speedFactor[5] = { 1.4, 1.0, 0.6, 0.4, 0.2 };

// debounce
volatile unsigned long lastPress = 0;
const unsigned long debounceDelay = 250;

// ===== PLAYER STATE =====
int currentNote = 0;
unsigned long noteStartTime = 0;

// ===== BUTTON ISR =====
void IRAM_ATTR onButton() {
  unsigned long now = millis();
  if (now - lastPress < debounceDelay) return;
  lastPress = now;

  speedIdx++;
  if (speedIdx > 4) speedIdx = 0;
}

// ===== SETUP =====
void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButton, FALLING);

  noteStartTime = millis();
}

// ===== LOOP =====
void loop() {
  unsigned long now = millis();

  int baseDur = 1000 / noteDurations[currentNote];
  int dur = baseDur * speedFactor[speedIdx];

  if (now - noteStartTime >= dur) {
    // เล่นโน้ตถัดไป
    currentNote++;
    if (currentNote >= notesCount) currentNote = 0;

    if (melody[currentNote] > 0) {
      tone(BUZZER_PIN, melody[currentNote], dur);
    } else {
      noTone(BUZZER_PIN);   // rest
    }

    noteStartTime = now;
  }
}
