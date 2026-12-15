#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_AMG88xx.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// lab gihub version

// ============================================================
// CONFIGURATION
// ============================================================

const char* WIFI_SSID = "RedRover";

// DRV8833 motor driver
#define AIN1 5
#define AIN2 6
#define BIN1 10
#define BIN2 9

#define MOTOR_A_DIR -1
#define MOTOR_B_DIR 1

// ============================================================
// WALKING CONFIGURATION
// ============================================================

const int BASE_SPEED = 160;
const float TURN_STRENGTH = 0.25;
const int STEERING_DEAD_ZONE = 8;

// Startup boost and taper
const int STARTUP_SPEED = 255;
const int STARTUP_DURATION = 200;
const int RAMP_DURATION = 250;

// Total walking duration, including startup and taper
const int WALK_DURATION = 2000;

// ============================================================
// SERVO CONFIGURATION
// ============================================================

const int SERVO_PIN = 11;
const int SERVO_FREQ = 50;
const int PWM_RESOLUTION = 14;

const int PULSE_MIN = 500;
const int PULSE_MAX = 2400;
const int PWM_PERIOD_US = 20000;

const int SERVO_MIN = 0;
const int SERVO_MAX = 120;
const int SERVO_CENTER = 60;

// 0 -> 120 -> 0
const int SWEEP_STEP = 15;
const int SWEEP_DELAY = 100;

const int SCAN_DURATION = 2000;
const int SETTLE_TIME = 300;

// ============================================================
// OLED AND THERMAL CONFIGURATION
// ============================================================

const int SCREEN_WIDTH = 128;
const int SCREEN_HEIGHT = 32;
const int OLED_ADDRESS = 0x3C;

const float TEMP_MIN = 22.0;
const float TEMP_MAX = 32.0;

// Minimum temperature required for walking
const float HEAT_THRESHOLD = TEMP_MIN;

// ============================================================
// WIFI CONFIGURATION
// ============================================================

const unsigned long WIFI_RETRY_INTERVAL = 15000;

unsigned long lastWifiRetry = 0;
bool wifiWasConnected = false;

// ============================================================
// HARDWARE
// ============================================================

Adafruit_AMG88xx sensor;

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

bool oledReady = false;

float pixels[64];

int currentAngle = -1;
int targetAngle = SERVO_CENTER;

int speedA = 0;
int speedB = 0;

int cycle = 0;

bool drivingEnabled = true;
bool targetAvailable = false;
bool walkingActive = false;

struct HeatResult {
  int angle;
  float temperature;
};

// ============================================================
// DC MOTOR CONTROL
// ============================================================

void motor(int pin1, int pin2, int speed) {
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    analogWrite(pin2, 0);
    analogWrite(pin1, speed);
  }
  else if (speed < 0) {
    analogWrite(pin1, 0);
    analogWrite(pin2, -speed);
  }
  else {
    analogWrite(pin1, 0);
    analogWrite(pin2, 0);
  }
}

void drive(int left, int right) {
  speedA = constrain(left, -255, 255);
  speedB = constrain(right, -255, 255);

  motor(AIN1, AIN2, speedA * MOTOR_A_DIR);
  motor(BIN1, BIN2, speedB * MOTOR_B_DIR);
}

void stopMotors() {
  drive(0, 0);
}

// ============================================================
// STEERING
// ============================================================

void driveTowardHeat(int angle, int power) {

  if (!drivingEnabled || !targetAvailable) {
    stopMotors();
    return;
  }

  angle = constrain(angle, SERVO_MIN, SERVO_MAX);
  power = constrain(power, 0, 255);

  int error = angle - SERVO_CENTER;

  float steering = 0.0f;

  if (abs(error) > STEERING_DEAD_ZONE) {

    float magnitude =
      (abs(error) - STEERING_DEAD_ZONE) /
      (float)(SERVO_CENTER - STEERING_DEAD_ZONE);

    magnitude = constrain(magnitude, 0.0f, 1.0f);

    steering = error < 0 ? -magnitude : magnitude;
  }

  int left = power;
  int right = power;

  // 0 degrees = right
  // 60 degrees = forward
  // 120 degrees = left

  if (steering < 0) {

    // Turn right by slowing the right motor
    right = round(
      power * (1.0f + steering * TURN_STRENGTH)
    );

  }
  else if (steering > 0) {

    // Turn left by slowing the left motor
    left = round(
      power * (1.0f - steering * TURN_STRENGTH)
    );
  }

  left = constrain(left, 0, 255);
  right = constrain(right, 0, 255);

  drive(left, right);
}

// ============================================================
// SERIAL CONTROL
// ============================================================

void updateSerial() {

  while (Serial.available()) {

    char c = Serial.read();

    if (c == 's' || c == 'S') {

      drivingEnabled = false;
      walkingActive = false;

      stopMotors();

      Serial.println("DRIVING DISABLED");
    }

    if (c == 'g' || c == 'G') {

      drivingEnabled = true;

      // Wait for a fresh scan before walking again.
      Serial.println("DRIVING ENABLED");
    }
  }
}

// ============================================================
// WIFI
// ============================================================

void initWiFi() {

  Serial.println("Connecting to RedRover...");

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID);

  lastWifiRetry = millis();

  Serial.print("MAC address: ");
  Serial.println(WiFi.macAddress());
}

void updateWiFi() {

  bool connected = WiFi.status() == WL_CONNECTED;

  if (connected && !wifiWasConnected) {

    Serial.println("WiFi connected!");

    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  }

  if (!connected) {

    if (wifiWasConnected) {
      Serial.println("WiFi disconnected.");
    }

    if (millis() - lastWifiRetry >= WIFI_RETRY_INTERVAL) {

      lastWifiRetry = millis();

      Serial.println("Retrying WiFi...");
      WiFi.reconnect();
    }
  }

  wifiWasConnected = connected;
}

// Non-blocking-friendly delay that still checks serial
void waitMs(unsigned long duration) {

  unsigned long start = millis();

  while (millis() - start < duration) {

    updateWiFi();
    updateSerial();

    delay(5);
  }
}

// ============================================================
// DIRECT SERVO CONTROL
// ============================================================

void moveServo(int angle) {

  angle = constrain(angle, SERVO_MIN, SERVO_MAX);

  int pulse = map(
    angle,
    0,
    180,
    PULSE_MIN,
    PULSE_MAX
  );

  uint32_t maxDuty =
    (1UL << PWM_RESOLUTION) - 1;

  uint32_t duty =
    (uint32_t)pulse * maxDuty / PWM_PERIOD_US;

  ledcWrite(SERVO_PIN, duty);

  currentAngle = angle;
}

// ============================================================
// THERMAL CAMERA
// ============================================================

void readThermal() {
  sensor.readPixels(pixels);
}

float centerTemperature() {

  float temp = pixels[27];

  temp = max(temp, pixels[28]);
  temp = max(temp, pixels[35]);
  temp = max(temp, pixels[36]);

  return temp;
}

// ============================================================
// OLED THERMAL PANORAMA
// ============================================================

const uint8_t bayerMatrix[4][4] = {
  { 0,  8,  2, 10},
  {12,  4, 14,  6},
  { 3, 11,  1,  9},
  {15,  7, 13,  5}
};

void clearPanorama() {

  if (!oledReady) return;

  display.clearDisplay();
  display.display();
}

void drawThermalPixel(int x, int y, float temp) {

  float normalized =
    (temp - TEMP_MIN) / (TEMP_MAX - TEMP_MIN);

  normalized = constrain(normalized, 0.0f, 1.0f);

  float brightness = normalized * 16.0f;

  int threshold = bayerMatrix[y % 4][x % 4];

  bool white = brightness > threshold;

  display.drawPixel(
    x,
    y,
    white ? SSD1306_WHITE : SSD1306_BLACK
  );
}

void drawPanoramaSlice(int angle) {

  if (!oledReady) return;

  float halfStep = SWEEP_STEP / 2.0f;

  float leftAngle = max(
    (float)SERVO_MIN,
    angle - halfStep
  );

  float rightAngle = min(
    (float)SERVO_MAX,
    angle + halfStep
  );

  int xStart = round(
    (leftAngle - SERVO_MIN) *
    (SCREEN_WIDTH - 1) /
    (SERVO_MAX - SERVO_MIN)
  );

  int xEnd = round(
    (rightAngle - SERVO_MIN) *
    (SCREEN_WIDTH - 1) /
    (SERVO_MAX - SERVO_MIN)
  );

  xStart = constrain(xStart, 0, SCREEN_WIDTH - 1);
  xEnd = constrain(xEnd, 0, SCREEN_WIDTH - 1);

  float verticalTemps[8];

  for (int row = 0; row < 8; row++) {

    float left = pixels[row * 8 + 3];
    float right = pixels[row * 8 + 4];

    verticalTemps[row] = (left + right) / 2.0f;
  }

  for (int y = 0; y < SCREEN_HEIGHT; y++) {

    float sensorY =
      y * 7.0f / (SCREEN_HEIGHT - 1);

    int row0 = floor(sensorY);
    int row1 = min(row0 + 1, 7);

    float fraction = sensorY - row0;

    float temp =
      verticalTemps[row0] * (1.0f - fraction) +
      verticalTemps[row1] * fraction;

    for (int x = xStart; x <= xEnd; x++) {

      drawThermalPixel(x, y, temp);
    }
  }

  // Transfer the completed panorama separately
  // to avoid slowing down every servo step.
}

void markTarget(int angle) {

  if (!oledReady) return;

  int x = map(
    angle,
    SERVO_MIN,
    SERVO_MAX,
    0,
    SCREEN_WIDTH - 1
  );

  for (int y = 0; y < 5; y++) {

    int halfWidth = 4 - y;

    for (int dx = -halfWidth; dx <= halfWidth; dx++) {

      int px = x + dx;

      if (px >= 0 && px < SCREEN_WIDTH) {

        display.drawPixel(px, y, SSD1306_INVERSE);
      }
    }
  }

  display.display();
}

// ============================================================
// HEAT SCANNING
// ============================================================

void scanAngle(int angle, HeatResult &best) {

  moveServo(angle);

  waitMs(SWEEP_DELAY);

  readThermal();

  float temp = centerTemperature();

  if (temp > best.temperature) {

    best.temperature = temp;
    best.angle = angle;
  }

  drawPanoramaSlice(angle);

  Serial.printf(
    "Angle: %3d | Temp: %.2f C | Best: %.2f C at %d\n",
    angle,
    temp,
    best.temperature,
    best.angle
  );
}

// ============================================================
// COMPLETE BIDIRECTIONAL SCAN
// ============================================================

HeatResult scanForHeat() {

  unsigned long scanStart = millis();

  // Absolutely no walking during scanning
  stopMotors();

  walkingActive = false;
  targetAvailable = false;

  HeatResult best;

  best.angle = SERVO_CENTER;
  best.temperature = -1000.0;

  Serial.println("\n==============================");
  Serial.println("SCANNING - MOTORS STOPPED");
  Serial.println("==============================");

  clearPanorama();

  // Start at left endpoint
  moveServo(SERVO_MAX);

  // LEFT -> RIGHT
  for (
    int angle = SERVO_MAX;
    angle >= SERVO_MIN;
    angle -= SWEEP_STEP
  ) {

    scanAngle(angle, best);
  }

  // RIGHT -> LEFT
  // Skip duplicate endpoint reading
  for (
    int angle = SERVO_MIN + SWEEP_STEP;
    angle <= SERVO_MAX;
    angle += SWEEP_STEP
  ) {

    scanAngle(angle, best);
  }

  // Check whether a valid heat source exists
  targetAvailable = best.temperature > HEAT_THRESHOLD;

  if (targetAvailable) {

    targetAngle = best.angle;

    // Immediately command the camera to face the heat
    moveServo(targetAngle);

    markTarget(targetAngle);

    Serial.printf(
      "HEAT FOUND: %.2f C at %d degrees\n",
      best.temperature,
      best.angle
    );

  } else {

    // No heat: keep motors stopped
    stopMotors();

    // Return camera to center
    moveServo(SERVO_CENTER);

    if (oledReady) {
      display.display();
    }

    Serial.printf(
      "NO HEAT: %.2f C below threshold %.2f C\n",
      best.temperature,
      HEAT_THRESHOLD
    );
  }

  // Allow any remaining time for servo repositioning.
  // The complete scan is targeted at 2 seconds.
  unsigned long elapsed = millis() - scanStart;

  if (elapsed < SCAN_DURATION) {

    waitMs(SCAN_DURATION - elapsed);
  }

  Serial.printf(
    "SCAN COMPLETE | Duration: %lu ms\n",
    millis() - scanStart
  );

  return best;
}

// ============================================================
// WALKING WITH STARTUP BOOST AND TAPER
// ============================================================

void walkTowardHeat(int angle) {

  if (!drivingEnabled || !targetAvailable) {

    stopMotors();
    return;
  }

  walkingActive = true;

  unsigned long walkStart = millis();

  Serial.println("\n==============================");
  Serial.println("WALKING TOWARD HEAT");
  Serial.println("==============================");

  Serial.printf("Target angle: %d\n", angle);

  int previousPower = -1;

  while (
    walkingActive &&
    drivingEnabled &&
    targetAvailable &&
    millis() - walkStart < WALK_DURATION
  ) {

    updateWiFi();
    updateSerial();

    if (!walkingActive || !drivingEnabled) {
      break;
    }

    unsigned long elapsed = millis() - walkStart;

    int power;

    // PHASE 1:
    // Full startup boost
    if (elapsed < STARTUP_DURATION) {

      power = STARTUP_SPEED;

    }

    // PHASE 2:
    // Gradually taper to normal walking speed
    else if (
      elapsed < STARTUP_DURATION + RAMP_DURATION
    ) {

      float progress =
        (elapsed - STARTUP_DURATION) /
        (float)RAMP_DURATION;

      progress = constrain(progress, 0.0f, 1.0f);

      power = round(
        STARTUP_SPEED +
        (BASE_SPEED - STARTUP_SPEED) * progress
      );

    }

    // PHASE 3:
    // Maintain normal walking speed
    else {

      power = BASE_SPEED;
    }

    // Update motor output only when power changes
    if (power != previousPower) {

      driveTowardHeat(angle, power);

      previousPower = power;

      Serial.printf(
        "Power: %d | Left: %d | Right: %d\n",
        power,
        speedA,
        speedB
      );
    }

    // Servo remains at the target angle
    // throughout the walking phase.

    delay(10);
  }

  // End of walking phase
  stopMotors();

  walkingActive = false;

  Serial.println("WALK COMPLETE - MOTORS STOPPED");
}

// ============================================================
// SETUP
// ============================================================

void setup() {

  Serial.begin(115200);

  // Initialize motors
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  stopMotors();

  delay(2000);

  Serial.println("\nStarting heat-seeking robot...");

  initWiFi();

  // Initialize I2C
  Serial.println("Initializing I2C...");

  Wire.begin();
  Wire.setClock(100000);

  Serial.printf("SDA pin: %d\n", SDA);
  Serial.printf("SCL pin: %d\n", SCL);

  // Initialize OLED
  Serial.println("Initializing OLED...");

  Wire.beginTransmission(OLED_ADDRESS);

  if (
    Wire.endTransmission() == 0 &&
    display.begin(
      SSD1306_SWITCHCAPVCC,
      OLED_ADDRESS,
      false,
      false
    )
  ) {

    oledReady = true;

    // Correct for upside-down physical mounting
    display.setRotation(2);

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);

    display.println("HEAT SEEKER");
    display.println("Initializing...");

    display.display();

    Serial.println("OLED initialized.");

  } else {

    Serial.println("WARNING: OLED not found.");
    Serial.println("Continuing without display.");
  }

  // Initialize AMG8833
  Serial.println("Initializing AMG8833...");

  if (!sensor.begin(0x69, &Wire)) {

    if (!sensor.begin(0x68, &Wire)) {

      Serial.println("ERROR: AMG8833 not found!");

      stopMotors();

      while (true) {
        waitMs(1000);
      }
    }
  }

  delay(500);

  Serial.println("AMG8833 initialized.");

  // Initialize servo PWM
  Serial.println("Initializing servo PWM...");

  if (!ledcAttach(
        SERVO_PIN,
        SERVO_FREQ,
        PWM_RESOLUTION
      )) {

    Serial.println("ERROR: PWM initialization failed!");

    stopMotors();

    while (true) {
      waitMs(1000);
    }
  }

  Serial.printf(
    "Servo initialized on GPIO %d\n",
    SERVO_PIN
  );

  moveServo(SERVO_MAX);

  waitMs(SETTLE_TIME);

  clearPanorama();

  Serial.println("System ready.");
  Serial.println("s = Stop driving");
  Serial.println("g = Resume driving");
}

// ============================================================
// MAIN LOOP
// ============================================================

void loop() {

  updateWiFi();
  updateSerial();

  cycle++;

  Serial.printf(
    "\n========== CYCLE %d ==========\n",
    cycle
  );

  // PHASE 1:
  // Stop walking, sweep left to right and back,
  // identify hottest direction, and orient camera.
  HeatResult best = scanForHeat();

  // PHASE 2:
  // Walk for 2 seconds with startup boost and taper.
  if (targetAvailable && drivingEnabled) {

    walkTowardHeat(best.angle);

  } else {

    stopMotors();

    Serial.println("Skipping walking phase.");
  }

  // Immediately repeat the scan.
}