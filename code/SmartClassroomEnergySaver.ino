/*
  SMART CLASSROOM ENERGY SAVER
  Automatic Occupancy Detection and Fan Control System

  Board: Arduino Uno (ATmega328P)
  Inputs: 2 PIR motion sensors (HIGH = motion)
  Output: Relay module, channel 1
  Display: 16x2 LCD (I2C or parallel)

  IMPORTANT:
  - Verify your actual LCD type and I2C address.
  - Verify whether your relay is active LOW or active HIGH.
  - Verify PIR supply voltage and warm-up time from its datasheet.
  - Do not connect mains-powered fan wiring yourself. A qualified
    electrician must handle the fan power circuit.
*/

// ---------------- Hardware configuration ----------------
// 1 = I2C LCD (4 pins); 0 = parallel 16-pin LCD
#define USE_I2C_LCD 1

// 1 = active-LOW relay; 0 = active-HIGH relay
// Verify this setting with a safe low-voltage test load.
#define RELAY_ACTIVE_LOW 1

const uint8_t PIR1_PIN = 2;   // PIR 1 OUT -> Arduino D2
const uint8_t PIR2_PIN = 3;   // PIR 2 OUT -> Arduino D3
const uint8_t RELAY_PIN = 8;  // Relay IN1 -> Arduino D8

const uint8_t LCD_COLUMNS = 16;
const uint8_t LCD_ROWS = 2;

#if USE_I2C_LCD
  #include <Wire.h>
  #include <LiquidCrystal_I2C.h>
  const uint8_t LCD_I2C_ADDRESS = 0x27; // Common alternative: 0x3F
  LiquidCrystal_I2C lcd(LCD_I2C_ADDRESS, LCD_COLUMNS, LCD_ROWS);
#else
  #include <LiquidCrystal.h>
  // RS=D12, E=D11, D4=D10, D5=D9, D6=D6, D7=D5
  LiquidCrystal lcd(12, 11, 10, 9, 6, 5);
#endif

// ---------------- Timing settings ----------------
const unsigned long WARMUP_TIME_MS = 60000UL;
const unsigned long ABSENCE_TIMEOUT_MS = 30000UL; // Demo: 30 seconds
const unsigned long LOOP_DELAY_MS = 50UL;

#if RELAY_ACTIVE_LOW
  const uint8_t RELAY_ON_LEVEL = LOW;
  const uint8_t RELAY_OFF_LEVEL = HIGH;
#else
  const uint8_t RELAY_ON_LEVEL = HIGH;
  const uint8_t RELAY_OFF_LEVEL = LOW;
#endif

enum RoomState { ROOM_EMPTY, ROOM_OCCUPIED };

RoomState roomState = ROOM_EMPTY;
unsigned long lastMotionTime = 0;

void setFan(bool fanOn) {
  digitalWrite(RELAY_PIN, fanOn ? RELAY_ON_LEVEL : RELAY_OFF_LEVEL);
}

void showStatus(RoomState state) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("CLASSROOM");
  lcd.setCursor(0, 1);
  lcd.print(state == ROOM_OCCUPIED ? "OCCUPIED" : "EMPTY");
}

void setup() {
  // Keep relay OFF during startup.
  digitalWrite(RELAY_PIN, RELAY_OFF_LEVEL);
  pinMode(RELAY_PIN, OUTPUT);

  pinMode(PIR1_PIN, INPUT);
  pinMode(PIR2_PIN, INPUT);

  Serial.begin(9600);

#if USE_I2C_LCD
  lcd.init();
  lcd.backlight();
#else
  lcd.begin(LCD_COLUMNS, LCD_ROWS);
#endif

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SENSORS WARMING");
  lcd.setCursor(0, 1);
  lcd.print("PLEASE WAIT...");
  delay(WARMUP_TIME_MS);

  roomState = ROOM_EMPTY;
  lastMotionTime = millis();
  setFan(false);
  showStatus(roomState);
  Serial.println(F("System ready: classroom EMPTY, fan OFF"));
}

void loop() {
  // Motion from either PIR sensor counts as activity.
  bool motionDetected =
      (digitalRead(PIR1_PIN) == HIGH) ||
      (digitalRead(PIR2_PIN) == HIGH);

  unsigned long now = millis();

  if (motionDetected) {
    lastMotionTime = now;

    if (roomState != ROOM_OCCUPIED) {
      roomState = ROOM_OCCUPIED;
      setFan(true);
      showStatus(roomState);
      Serial.println(F("Motion detected: OCCUPIED, fan ON"));
    }
  } else if (roomState == ROOM_OCCUPIED &&
             (now - lastMotionTime) >= ABSENCE_TIMEOUT_MS) {
    roomState = ROOM_EMPTY;
    setFan(false);
    showStatus(roomState);
    Serial.println(F("Timeout reached: EMPTY, fan OFF"));
  }

  delay(LOOP_DELAY_MS);
}
