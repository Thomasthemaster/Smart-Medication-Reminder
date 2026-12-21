#include <Wire.h>
#include <RTClib.h>
#include <Adafruit_GFX.h>
#include <DIYables_OLED_SSD1309.h>

// ==========================================
// 1. OLED AND RTC
// ==========================================

#define SCREEN_WIDTH 128
#define SCREEN_LENGTH 64
#define OLED_RESET -1

DIYables_OLED_SSD1309 display(
  SCREEN_WIDTH, SCREEN_LENGTH, &Wire, OLED_RESET
);

RTC_DS1307 rtc;

bool rtcFound = false;
bool oledFound = false;

// ==========================================
// 2. EXPERIMENT SETTINGS
// ==========================================

// 1 = No advance warnings
// 2 = One warning (1 minute)
// 3 = Three warnings (5, 3, 1 minutes)

const int EXPERIMENT_CONDITION = 1; ///////////////////////////////////////////////////////////////////////////////////////
const int REMINDER_MINS_LENGTH = 7;

const unsigned long REMINDER_INTERVAL_MS =
  (unsigned long)REMINDER_MINS_LENGTH * 60UL * 1000UL;

const unsigned long WARNING_5_MIN =
  5UL * 60UL * 1000UL;

const unsigned long WARNING_3_MIN =
  3UL * 60UL * 1000UL;

const unsigned long WARNING_1_MIN =
  1UL * 60UL * 1000UL;

// ==========================================
// 3. PIN ASSIGNMENTS
// ==========================================

const int redLED = 2;
const int greenLED = 3;
const int ackButton = 4;
const int vibMotor = 10;
const int buzzPin = 12;

// ==========================================
// 4. VARIABLES
// ==========================================

bool alertActive = false;

unsigned long nextReminderAt = 0;
unsigned long alertStartedAt = 0;

unsigned long lastBuzzerAt = 0;
unsigned long lastDisplayUpdate = 0;

unsigned long warningDisplayUntil = 0;
unsigned long greenLedUntil = 0;

// Response-time screen
bool responseScreenActive = false;
unsigned long responseDisplayUntil = 0;
unsigned long lastResponseTime = 0;

int reminderCount = 0;
int lastWarningMinutes = 0;

bool warning5Sent = false;
bool warning3Sent = false;
bool warning1Sent = false;

// Button debounce

int lastRawButtonState = HIGH;
int stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
unsigned long buttonPressStartedAt = 0;

const unsigned long DEBOUNCE_MS = 35;

// ==========================================
// 5. TIME COMPARISON
// ==========================================

bool timeReached(unsigned long currentTime,
                 unsigned long targetTime) {
  return (long)(currentTime - targetTime) >= 0;
}

// ==========================================
// 6. ADVANCE WARNINGS
// ==========================================

void triggerAdvanceWarning(int minutes,
                           unsigned long currentTime) {

  lastWarningMinutes = minutes;

  warningDisplayUntil = currentTime + 10000;
  greenLedUntil = currentTime + 300;

  tone(buzzPin, 1500, 150);

  Serial.print(F("ADVANCE WARNING: "));
  Serial.print(minutes);
  Serial.println(F(" minute(s) remaining."));
}

void processAdvanceWarnings(unsigned long currentTime) {

  if (EXPERIMENT_CONDITION == 1) {
    return;
  }

  if (EXPERIMENT_CONDITION == 2) {

    if (!warning1Sent &&
        timeReached(currentTime,
                    nextReminderAt - WARNING_1_MIN)) {

      warning1Sent = true;
      triggerAdvanceWarning(1, currentTime);
    }

    return;
  }

  if (EXPERIMENT_CONDITION == 3) {

    if (!warning5Sent &&
        timeReached(currentTime,
                    nextReminderAt - WARNING_5_MIN)) {

      warning5Sent = true;
      triggerAdvanceWarning(5, currentTime);
    }

    if (!warning3Sent &&
        timeReached(currentTime,
                    nextReminderAt - WARNING_3_MIN)) {

      warning3Sent = true;
      triggerAdvanceWarning(3, currentTime);
    }

    if (!warning1Sent &&
        timeReached(currentTime,
                    nextReminderAt - WARNING_1_MIN)) {

      warning1Sent = true;
      triggerAdvanceWarning(1, currentTime);
    }
  }
}

// ==========================================
// 7. START REMINDER
// ==========================================

void startReminder(unsigned long currentTime) {

  alertActive = true;

  alertStartedAt = currentTime;
  lastBuzzerAt = currentTime - 1000;

  reminderCount++;

  nextReminderAt += REMINDER_INTERVAL_MS;

  warning5Sent = false;
  warning3Sent = false;
  warning1Sent = false;

  warningDisplayUntil = 0;

  Serial.println();
  Serial.println(F("=============================="));
  Serial.print(F("REMINDER NUMBER: "));
  Serial.println(reminderCount);

  Serial.print(F("CONDITION: "));
  Serial.println(EXPERIMENT_CONDITION);

  Serial.println(F("ACTUAL REMINDER STARTED"));
  Serial.println(F("=============================="));
}

// ==========================================
// 8. ACKNOWLEDGEMENT
// ==========================================

void acknowledgeReminder(unsigned long pressTime) {

  if (!alertActive) {
    return;
  }

  // Calculate participant response time
  unsigned long responseTime = pressTime - alertStartedAt;

  lastResponseTime = responseTime;

  // Stop the active reminder
  alertActive = false;

  noTone(buzzPin);

  digitalWrite(redLED, LOW);
  digitalWrite(vibMotor, LOW);

  greenLedUntil = millis() + 1500;

  // Keep response-time screen visible for 10 seconds
  responseScreenActive = true;
  responseDisplayUntil = millis() + 10000UL;

  // Serial Monitor output
  Serial.println();
  Serial.println(F("=============================="));
  Serial.println(F("REMINDER ACKNOWLEDGED"));

  Serial.print(F("Participant response time: "));
  Serial.print(responseTime);
  Serial.println(F(" milliseconds"));

  Serial.print(F("Participant response time: "));
  Serial.print(responseTime / 1000.0, 2);
  Serial.println(F(" seconds"));

  Serial.println(F("=============================="));
  Serial.println();
}

// ==========================================
// 9. BUTTON DETECTION
// ==========================================

void checkAcknowledgementButton(unsigned long currentTime) {

  int rawButtonState = digitalRead(ackButton);

  // Detect a change in the physical button
  if (rawButtonState != lastRawButtonState) {

    lastDebounceTime = currentTime;

    if (rawButtonState == LOW) {
      buttonPressStartedAt = currentTime;
    }

    lastRawButtonState = rawButtonState;
  }

  // Wait for the button state to stabilize
  if (currentTime - lastDebounceTime >= DEBOUNCE_MS) {

    if (rawButtonState != stableButtonState) {

      stableButtonState = rawButtonState;

      // Button has been pressed
      if (stableButtonState == LOW && alertActive) {

        acknowledgeReminder(buttonPressStartedAt);

      }
    }
  }
}

// ==========================================
// 10. ALERT OUTPUTS
// ==========================================

void updateAlertOutputs(unsigned long currentTime) {

  if (alertActive) {

    digitalWrite(vibMotor, HIGH);

    if ((currentTime / 500) % 2 == 0) {
      digitalWrite(redLED, HIGH);
    } else {
      digitalWrite(redLED, LOW);
    }

    if (currentTime - lastBuzzerAt >= 1000) {

      tone(buzzPin, 1000, 250);

      lastBuzzerAt = currentTime;
    }

    digitalWrite(greenLED, LOW);
  }

  else {

    digitalWrite(redLED, LOW);
    digitalWrite(vibMotor, LOW);

    if (!timeReached(currentTime, greenLedUntil)) {
      digitalWrite(greenLED, HIGH);
    } else {
      digitalWrite(greenLED, LOW);
    }
  }
}

// ==========================================
// 11. OLED DISPLAY
// ==========================================

void updateDisplay(unsigned long currentTime) {

  if (!oledFound) {
    return;
  }

  if (currentTime - lastDisplayUpdate < 250) {
    return;
  }

  lastDisplayUpdate = currentTime;

  display.clearDisplay();

  display.setTextColor(SSD1309_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);

  // PARTICIPANT RESPONSE TIME

  if (responseScreenActive) {

    if (timeReached(currentTime, responseDisplayUntil)) {

      responseScreenActive = false;

    } else {

      display.setTextSize(2);
      display.println(F("ACKNOWLEDGED"));

      display.setTextSize(1);
      display.println();
      display.println(F("Response time:"));

      display.setTextSize(2);
      display.print(lastResponseTime / 1000.0, 2);
      display.println(F(" sec"));

      display.setTextSize(1);
      display.println();
      display.println(F("Recorded successfully"));

      display.display();
      return;
    }
  }

  // ACTUAL REMINDER

  if (alertActive) {

    display.setTextSize(2);
    display.println(F("REMINDER!"));

    display.setTextSize(1);
    display.println();

    display.println(F("Time to take your"));
    display.println(F("simulated medication."));
    display.println();

    display.println(F("Press button to"));
    display.println(F("acknowledge."));

    display.display();
    return;
  }

  // ADVANCE WARNING

  if (!timeReached(currentTime, warningDisplayUntil)) {

    display.setTextSize(2);
    display.println(F("WARNING"));

    display.setTextSize(1);
    display.println();

    display.print(F("Reminder in "));
    display.print(lastWarningMinutes);
    display.println(F(" minute(s)"));

    display.println();
    display.println(F("Get ready!"));

    display.display();
    return;
  }

  // NORMAL CLOCK

  display.println(F("Medication Reminder"));
  display.println();

  if (rtcFound) {

    DateTime now = rtc.now();

    display.setTextSize(2);

    if (now.hour() < 10) display.print(F("0"));
    display.print(now.hour());
    display.print(F(":"));

    if (now.minute() < 10) display.print(F("0"));
    display.print(now.minute());
    display.print(F(":"));

    if (now.second() < 10) display.print(F("0"));
    display.println(now.second());

    display.setTextSize(1);
    display.println();

    display.print(now.month());
    display.print(F("/"));
    display.print(now.day());
    display.print(F("/"));
    display.println(now.year());
  }

  else {
    display.println(F("RTC not detected"));
  }

  unsigned long remaining =
    nextReminderAt - currentTime;

  unsigned long remainingMinutes =
    (remaining + 59999UL) / 60000UL;

  display.setCursor(0, 54);

  display.print(F("Mode "));
  display.print(EXPERIMENT_CONDITION);
  display.print(F(" | Next "));
  display.print(remainingMinutes);
  display.print(F("m"));

  display.display();
}

// ==========================================
// 12. SETUP
// ==========================================

void setup() {

  Serial.begin(9600);
  Wire.begin();

  // Initialize OLED using the proven test method.

  oledFound = display.begin(
    SSD1309_SWITCHCAPVCC, 0x3C
  );

  if (oledFound) {

    Serial.println(F("OLED connected!"));

    display.clearDisplay();
    display.setTextColor(SSD1309_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);

    display.println(F("Medication Reminder"));
    display.println(F("Clock starting..."));

    display.display();
  }

  else {
    Serial.println(F("OLED initialization failed!"));
  }

  // Initialize RTC.

  if (rtc.begin()) {

    Serial.println(F("RTC connected!"));
    rtcFound = true;
  }

  else {

    Serial.println(F("RTC not found!"));
    rtcFound = false;
  }

  delay(2000);

  // Configure pins.

  pinMode(buzzPin, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(vibMotor, OUTPUT);

  pinMode(ackButton, INPUT_PULLUP);

  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, LOW);
  digitalWrite(vibMotor, LOW);

  lastRawButtonState = digitalRead(ackButton);
  stableButtonState = lastRawButtonState;

  nextReminderAt = millis() + REMINDER_INTERVAL_MS;

  Serial.println();
  Serial.println(F("MEDICATION REMINDER SYSTEM READY"));

  Serial.print(F("Experimental condition: "));
  Serial.println(EXPERIMENT_CONDITION);

  Serial.println(F("Reminder interval: 7 minutes"));
  Serial.println(F("Waiting for first reminder..."));
  Serial.println();

  // To set RTC time, uncomment, upload once,
  // then comment out and upload again.
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

// ==========================================
// 13. MAIN LOOP
// ==========================================

void loop() {

  unsigned long currentTime = millis();

  checkAcknowledgementButton(currentTime);

  if (!alertActive &&
      timeReached(currentTime, nextReminderAt)) {

    startReminder(currentTime);
  }

  else if (!alertActive) {

    processAdvanceWarnings(currentTime);
  }

  updateAlertOutputs(currentTime);

  updateDisplay(currentTime);
}
