#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// ============================================================
// SMART HOME CONTROLLER
// Arduino UNO + PIR + LDR Module + DHT22 + LCD + LEDs
// ============================================================

// -------------------- PIN DEFINITIONS -----------------------

// DHT22
#define DHT_PIN 2
#define DHT_TYPE DHT22

// PIR Motion Sensor
#define PIR_PIN 3

// Manual control buttons
#define MANUAL_MODE_BUTTON 4
#define MANUAL_LIGHT_BUTTON 5
#define MANUAL_FAN_BUTTON 6
#define SECURITY_BUTTON 7

// Output devices
#define LIGHT_LED 8
#define FAN_LED 9
#define BUZZER 10
#define RED_LED 11
#define GREEN_LED 12

// LDR
#define LDR_PIN A0

// LCD
#define LCD_ADDRESS 0x27
#define LCD_COLUMNS 16
#define LCD_ROWS 2

// -------------------- OBJECTS -------------------------------

DHT dht(DHT_PIN, DHT_TYPE);

LiquidCrystal_I2C lcd(
  LCD_ADDRESS,
  LCD_COLUMNS,
  LCD_ROWS
);

// -------------------- SETTINGS ------------------------------

// LDR values depend on the sensor/module.
// This threshold is used to decide whether the room is dark.
const int DARK_THRESHOLD = 500;

// Fan temperature thresholds.
// Hysteresis prevents rapid ON/OFF switching.
const float FAN_ON_TEMP = 30.0;
const float FAN_OFF_TEMP = 28.0;

// Light remains ON for this many milliseconds
// after motion stops.
const unsigned long LIGHT_TIMEOUT = 10000;

// LCD update interval
const unsigned long DISPLAY_INTERVAL = 1000;

// Serial monitor update interval
const unsigned long SERIAL_INTERVAL = 1000;

// -------------------- VARIABLES -----------------------------

float temperature = 0.0;
float humidity = 0.0;

int lightLevel = 0;

bool motionDetected = false;

bool lightState = false;
bool fanState = false;

bool securityMode = false;
bool alarmActive = false;

bool manualMode = false;
bool manualLightState = false;
bool manualFanState = false;

unsigned long lastMotionTime = 0;

unsigned long lastDisplayUpdate = 0;
unsigned long lastSerialUpdate = 0;

// Button previous states
bool previousManualModeButton = HIGH;
bool previousManualLightButton = HIGH;
bool previousManualFanButton = HIGH;
bool previousSecurityButton = HIGH;

// ============================================================
// SETUP
// ============================================================

void setup() {

  Serial.begin(9600);

  // Start DHT sensor
  dht.begin();

  // -------------------- INPUTS --------------------

  pinMode(PIR_PIN, INPUT);

  pinMode(MANUAL_MODE_BUTTON, INPUT_PULLUP);
  pinMode(MANUAL_LIGHT_BUTTON, INPUT_PULLUP);
  pinMode(MANUAL_FAN_BUTTON, INPUT_PULLUP);
  pinMode(SECURITY_BUTTON, INPUT_PULLUP);

  // -------------------- OUTPUTS --------------------

  pinMode(LIGHT_LED, OUTPUT);
  pinMode(FAN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  // Start everything OFF
  digitalWrite(LIGHT_LED, LOW);
  digitalWrite(FAN_LED, LOW);
  digitalWrite(BUZZER, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  // -------------------- LCD --------------------

  lcd.init();
  lcd.backlight();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SMART HOME");

  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  delay(2000);

  lcd.clear();

  Serial.println();
  Serial.println("================================");
  Serial.println(" SMART HOME CONTROLLER");
  Serial.println(" System Started");
  Serial.println("================================");
  Serial.println();
}

// ============================================================
// MAIN LOOP
// ============================================================

void loop() {

  // 1. Read sensors
  readSensors();

  // 2. Read buttons
  readButtons();

  // 3. Handle security
  handleSecurity();

  // 4. Handle automatic/manual light
  handleLightControl();

  // 5. Handle automatic/manual fan
  handleFanControl();

  // 6. Update status LED
  updateStatusLED();

  // 7. Update LCD
  updateDisplay();

  // 8. Update Serial Monitor
  updateSerialMonitor();

  delay(100);
}

// ============================================================
// SENSOR READING
// ============================================================

void readSensors() {

  // Read PIR
  motionDetected = digitalRead(PIR_PIN);

  if (motionDetected) {
    lastMotionTime = millis();
  }

  // Read LDR
  lightLevel = analogRead(LDR_PIN);

  // Read DHT22
  float newTemperature = dht.readTemperature();
  float newHumidity = dht.readHumidity();

  // Validate DHT22 readings
  if (!isnan(newTemperature)) {
    temperature = newTemperature;
  }

  if (!isnan(newHumidity)) {
    humidity = newHumidity;
  }
}

// ============================================================
// BUTTON READING
// ============================================================

void readButtons() {

  bool manualModeButton = digitalRead(MANUAL_MODE_BUTTON);
  bool manualLightButton = digitalRead(MANUAL_LIGHT_BUTTON);
  bool manualFanButton = digitalRead(MANUAL_FAN_BUTTON);
  bool securityButton = digitalRead(SECURITY_BUTTON);

  // ----------------------------------------------------------
  // Manual Mode Button
  // ----------------------------------------------------------

  if (
    previousManualModeButton == HIGH &&
    manualModeButton == LOW
  ) {

    manualMode = !manualMode;

    Serial.print("Manual Mode: ");

    if (manualMode) {
      Serial.println("ON");
    } else {
      Serial.println("OFF");
    }

    delay(200);
  }

  // ----------------------------------------------------------
  // Manual Light Button
  // ----------------------------------------------------------

  if (
    previousManualLightButton == HIGH &&
    manualLightButton == LOW
  ) {

    manualLightState = !manualLightState;

    Serial.print("Manual Light: ");

    if (manualLightState) {
      Serial.println("ON");
    } else {
      Serial.println("OFF");
    }

    delay(200);
  }

  // ----------------------------------------------------------
  // Manual Fan Button
  // ----------------------------------------------------------

  if (
    previousManualFanButton == HIGH &&
    manualFanButton == LOW
  ) {

    manualFanState = !manualFanState;

    Serial.print("Manual Fan: ");

    if (manualFanState) {
      Serial.println("ON");
    } else {
      Serial.println("OFF");
    }

    delay(200);
  }

  // ----------------------------------------------------------
  // Security Button
  // ----------------------------------------------------------

  if (
    previousSecurityButton == HIGH &&
    securityButton == LOW
  ) {

    securityMode = !securityMode;

    Serial.print("Security Mode: ");

    if (securityMode) {
      Serial.println("ON");
    } else {
      Serial.println("OFF");
    }

    delay(200);
  }

  previousManualModeButton = manualModeButton;
  previousManualLightButton = manualLightButton;
  previousManualFanButton = manualFanButton;
  previousSecurityButton = securityButton;
}

// ============================================================
// SECURITY SYSTEM
// ============================================================

void handleSecurity() {

  if (securityMode && motionDetected) {

    alarmActive = true;

    digitalWrite(BUZZER, HIGH);
    digitalWrite(RED_LED, HIGH);

  } else {

    alarmActive = false;

    digitalWrite(BUZZER, LOW);
    digitalWrite(RED_LED, LOW);
  }
}

// ============================================================
// LIGHT CONTROL
// ============================================================

void handleLightControl() {

  // ----------------------------------------------------------
  // MANUAL MODE
  // ----------------------------------------------------------

  if (manualMode) {

    lightState = manualLightState;

    digitalWrite(
      LIGHT_LED,
      lightState ? HIGH : LOW
    );

    return;
  }

  // ----------------------------------------------------------
  // AUTOMATIC MODE
  // ----------------------------------------------------------

  bool roomIsDark = lightLevel < DARK_THRESHOLD;

  if (motionDetected && roomIsDark) {

    lightState = true;

  } else {

    // Keep light ON for timeout after motion stops
    if (
      lightState &&
      millis() - lastMotionTime < LIGHT_TIMEOUT
    ) {

      lightState = true;

    } else {

      lightState = false;
    }
  }

  digitalWrite(
    LIGHT_LED,
    lightState ? HIGH : LOW
  );
}

// ============================================================
// FAN CONTROL
// ============================================================

void handleFanControl() {

  // ----------------------------------------------------------
  // MANUAL MODE
  // ----------------------------------------------------------

  if (manualMode) {

    fanState = manualFanState;

    digitalWrite(
      FAN_LED,
      fanState ? HIGH : LOW
    );

    return;
  }

  // ----------------------------------------------------------
  // AUTOMATIC MODE WITH HYSTERESIS
  // ----------------------------------------------------------

  if (temperature >= FAN_ON_TEMP) {

    fanState = true;

  } else if (temperature <= FAN_OFF_TEMP) {

    fanState = false;
  }

  digitalWrite(
    FAN_LED,
    fanState ? HIGH : LOW
  );
}

// ============================================================
// STATUS LED
// ============================================================

void updateStatusLED() {

  // Green LED means system is operating normally.
  // During alarm, red LED takes priority.

  if (!alarmActive) {

    digitalWrite(GREEN_LED, HIGH);

  } else {

    digitalWrite(GREEN_LED, LOW);
  }
}

// ============================================================
// LCD DISPLAY
// ============================================================

void updateDisplay() {

  if (millis() - lastDisplayUpdate < DISPLAY_INTERVAL) {
    return;
  }

  lastDisplayUpdate = millis();

  lcd.clear();

  // Security alarm gets highest display priority
  if (alarmActive) {

    lcd.setCursor(0, 0);
    lcd.print("INTRUDER ALERT!");

    lcd.setCursor(0, 1);
    lcd.print("MOTION DETECTED");

    return;
  }

  // Normal display
  lcd.setCursor(0, 0);

  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.print("C ");

  lcd.print("L:");

  if (lightState) {
    lcd.print("ON");
  } else {
    lcd.print("OFF");
  }

  lcd.setCursor(0, 1);

  lcd.print("F:");

  if (fanState) {
    lcd.print("ON ");
  } else {
    lcd.print("OFF");
  }

  if (securityMode) {
    lcd.print(" SEC");
  } else {
    lcd.print(" SAFE");
  }
}

// ============================================================
// SERIAL MONITOR
// ============================================================

void updateSerialMonitor() {

  if (millis() - lastSerialUpdate < SERIAL_INTERVAL) {
    return;
  }

  lastSerialUpdate = millis();

  Serial.println("--------------------------------");

  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity, 1);
  Serial.println(" %");

  Serial.print("LDR Value: ");
  Serial.println(lightLevel);

  Serial.print("Room: ");

  if (lightLevel < DARK_THRESHOLD) {
    Serial.println("DARK");
  } else {
    Serial.println("BRIGHT");
  }

  Serial.print("Motion: ");

  if (motionDetected) {
    Serial.println("DETECTED");
  } else {
    Serial.println("NONE");
  }

  Serial.print("Light: ");

  if (lightState) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }

  Serial.print("Fan: ");

  if (fanState) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }

  Serial.print("Security: ");

  if (securityMode) {
    Serial.println("ARMED");
  } else {
    Serial.println("SAFE");
  }

  Serial.print("Manual Mode: ");

  if (manualMode) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }

  Serial.print("Alarm: ");

  if (alarmActive) {
    Serial.println("ACTIVE");
  } else {
    Serial.println("OFF");
  }

  Serial.println("--------------------------------");
}