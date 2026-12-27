#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
const char* AP_SSID = "YOUR_ROBOT_WIFI";
const char* AP_PASSWORD = "YOUR_PASSWORD";
WebServer server(80);
Preferences settings;
bool settingsReady = false;
bool webBalanceStartRequest = false;
Adafruit_MPU6050 mpu;
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET   -1
#define OLED_ADDRESS 0x3C
Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);
bool oledOK = false;
const uint8_t THUMBS_UP_BITMAP[288] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xE0, 0x00, 0x00, 0x00,
  0x00, 0x1F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF8, 0x00,
  0x00, 0x00, 0x00, 0x1F, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xF8, 0x00, 0x00, 0x00,
  0x00, 0x7F, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xF8, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0xFF,
  0xF0, 0x00, 0x00, 0x00, 0x01, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x03, 0xFF, 0xE0, 0x00, 0x00, 0x00,
  0x03, 0xFF, 0xFF, 0xE0, 0x00, 0x00, 0x07, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x0F, 0xFF, 0xFF, 0xFC,
  0x00, 0x00, 0x1F, 0xFF, 0xFF, 0xFE, 0x00, 0x00, 0x7F, 0xFF, 0xFF, 0xFE, 0x00, 0x1F, 0xFF, 0xFF,
  0xFF, 0xFE, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0x7F, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE,
  0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFE, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE,
  0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFC, 0x00, 0xFF, 0xFF, 0xFF,
  0xFF, 0xF8, 0x00, 0x7F, 0xFF, 0xFF, 0xFF, 0xF8, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xF0, 0x00, 0x1F,
  0xFF, 0xFF, 0xFF, 0x80, 0x00, 0x00, 0x00, 0xFF, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
const uint8_t ROBOT_SPLASH_BITMAP[1024] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xEF, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0xFF, 0xFF, 0xFF, 0xC8, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0xFF, 0xFF, 0xFF, 0xDC, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x03, 0xFF, 0xDF, 0xFF, 0xFF, 0xFF, 0xFF, 0xC3, 0x80, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x0F, 0xFF, 0xF4, 0x00, 0x00, 0x00, 0xFF, 0xBF, 0xEC, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1F, 0xC7, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFE, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3F, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFE, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0x3E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xFF, 0x7F, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xA0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xD6, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0xE8, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xFE, 0xCF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFE, 0xF0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x03, 0x80, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x3D, 0xFF, 0x40, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x03, 0x86, 0x00, 0x08, 0x00, 0x00, 0x11, 0xF3, 0xD9, 0xFE, 0xFE, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFE, 0x7F, 0xFF, 0xEF, 0xF3, 0xA1, 0x7E, 0x7F, 0xC0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0xFF, 0xFF, 0xFC, 0x7F, 0xFF, 0x1F, 0xF0, 0x3D, 0xFF, 0xFF, 0xF0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0xFF, 0xFF, 0xFC, 0x7D, 0xFF, 0x9E, 0xF8, 0xBF, 0xFF, 0xFF, 0xC0, 0x00, 0x00,
  0x00, 0x00, 0x7F, 0xFF, 0xFF, 0xFC, 0xFD, 0xFF, 0xDE, 0xF8, 0xEF, 0xFF, 0xFF, 0xC0, 0x00, 0x00,
  0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xF8, 0xFD, 0xD7, 0xFE, 0xF0, 0x4F, 0xFF, 0xFF, 0xC0, 0x00, 0x00,
  0x00, 0x07, 0xFF, 0xFF, 0xFE, 0x01, 0xFF, 0xD2, 0x7F, 0xF0, 0x00, 0xFF, 0xC0, 0x00, 0x00, 0x00,
  0x00, 0x07, 0xFC, 0x01, 0xF0, 0x00, 0x7F, 0xFF, 0xFF, 0xF0, 0x00, 0x3E, 0x3F, 0xF1, 0x80, 0x00,
  0x00, 0x0F, 0xC3, 0xFE, 0x01, 0x3E, 0x1F, 0xFF, 0xFF, 0xE0, 0x00, 0x19, 0xFF, 0xFE, 0x00, 0x00,
  0x00, 0x0F, 0x1F, 0xFF, 0xC0, 0xA1, 0x8F, 0xFF, 0xFF, 0xC0, 0x04, 0x07, 0xC0, 0x0F, 0x80, 0x00,
  0x00, 0x1E, 0xFC, 0x01, 0xF8, 0x10, 0x4F, 0xC0, 0x1F, 0xC0, 0x08, 0x1E, 0x00, 0x01, 0xE0, 0x00,
  0x00, 0x19, 0xE0, 0x00, 0x3C, 0x0C, 0x43, 0x00, 0x03, 0x0C, 0x00, 0x38, 0x1F, 0xE0, 0x70, 0x00,
  0x00, 0x33, 0x81, 0xFC, 0x0E, 0x07, 0x40, 0x10, 0x00, 0x0E, 0x00, 0x70, 0xE0, 0x1C, 0x38, 0x00,
  0x00, 0x26, 0x0E, 0x03, 0x83, 0x01, 0x04, 0x07, 0xA0, 0x80, 0x00, 0xCD, 0x00, 0x02, 0x6C, 0x00,
  0x00, 0x0D, 0xB0, 0x00, 0x6D, 0x80, 0x4C, 0x4D, 0x80, 0xC0, 0x05, 0x86, 0x00, 0x01, 0x86, 0x00,
  0x00, 0x18, 0x40, 0x00, 0x10, 0xC0, 0x08, 0x0F, 0xE0, 0x40, 0x09, 0x89, 0x80, 0x03, 0x46, 0x00,
  0x00, 0x30, 0xB0, 0x00, 0x68, 0x60, 0x00, 0x03, 0xC0, 0x00, 0x03, 0x08, 0x40, 0x04, 0x43, 0x00,
  0x00, 0x31, 0x08, 0x00, 0x84, 0x60, 0xF8, 0x01, 0xC0, 0x7C, 0x03, 0x10, 0x30, 0x18, 0x23, 0x00,
  0x00, 0x71, 0x06, 0x03, 0x04, 0x77, 0xFE, 0x00, 0x38, 0xFF, 0xF6, 0x20, 0x0B, 0xA0, 0x11, 0x80,
  0x00, 0x62, 0x01, 0x74, 0x02, 0x37, 0xFF, 0x0C, 0x21, 0xFF, 0xF6, 0x20, 0x07, 0xC0, 0x11, 0x80,
  0x00, 0x62, 0x00, 0xF8, 0x02, 0x37, 0xFF, 0x80, 0x07, 0xFF, 0xF6, 0x7F, 0xFF, 0xFF, 0xFD, 0x80,
  0x00, 0x6F, 0xFF, 0xFF, 0xFF, 0xB7, 0xFF, 0xF0, 0x1F, 0xFF, 0xF6, 0x20, 0x07, 0xC0, 0x11, 0x80,
  0x00, 0x62, 0x00, 0xF8, 0x02, 0x37, 0xFF, 0xC7, 0xE3, 0xFF, 0xF6, 0x20, 0x0F, 0xE0, 0x11, 0x80,
  0x00, 0x62, 0x01, 0xFC, 0x02, 0x37, 0xFF, 0x9F, 0xF9, 0xFF, 0xF6, 0x20, 0x10, 0x10, 0x11, 0x80,
  0x00, 0x71, 0x02, 0x02, 0x04, 0x77, 0xFF, 0x38, 0x1C, 0xFF, 0xFB, 0x10, 0x20, 0x08, 0x23, 0x00,
  0x00, 0x31, 0x04, 0x01, 0x04, 0x61, 0xFE, 0x60, 0x06, 0x7F, 0x8B, 0x08, 0x40, 0x04, 0x43, 0x00,
  0x00, 0x30, 0x88, 0x00, 0x88, 0x60, 0x7C, 0xC0, 0x03, 0x3E, 0x09, 0x89, 0x80, 0x03, 0x46, 0x00,
  0x00, 0x18, 0x70, 0x00, 0x70, 0xD8, 0x1C, 0xC0, 0x03, 0x38, 0x1D, 0x86, 0x00, 0x01, 0x86, 0x00,
  0x00, 0x0C, 0x70, 0x00, 0x71, 0x90, 0x01, 0x80, 0x01, 0x80, 0xBC, 0xC5, 0x00, 0x02, 0x4C, 0x00,
  0x00, 0x06, 0x8E, 0x03, 0x8B, 0x25, 0x01, 0x80, 0x01, 0x80, 0x87, 0x70, 0xE0, 0x1C, 0x38, 0x00,
  0x00, 0x03, 0x81, 0xFC, 0x0E, 0x18, 0x01, 0x80, 0x01, 0x80, 0xC7, 0x38, 0x1F, 0xE0, 0x70, 0x00,
  0x00, 0x01, 0xE0, 0x00, 0x3C, 0x00, 0x09, 0x80, 0x01, 0x80, 0x83, 0xDE, 0x00, 0x01, 0xE0, 0x00,
  0x00, 0x00, 0xFC, 0x01, 0xF8, 0x00, 0x09, 0x80, 0x01, 0x80, 0x00, 0x27, 0xC0, 0x0F, 0x80, 0x00,
  0x00, 0x00, 0x1F, 0xFF, 0xC0, 0x00, 0x04, 0xE0, 0x07, 0x20, 0x00, 0x01, 0xFF, 0xFE, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xFE, 0x00, 0x00, 0x04, 0xE0, 0x07, 0x00, 0x00, 0x00, 0x3F, 0xF0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x70, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x3C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
#define SDA_PIN 21
#define SCL_PIN 22
#define M1_STEP 13
#define M1_DIR  14
#define M1_EN   27
#define M2_STEP 33
#define M2_DIR  18
#define M2_EN   19
#define ESTOP_PIN 23
#define NIDEC_YELLOW 32
#define NIDEC_GREEN  25
#define NIDEC_BLUE   26
uint8_t BUZZER_PIN = 4;
#define BAT_ADC_PIN 34
const uint32_t CONTROL_PERIOD_US = 4000;
const float CONTROL_DT = 0.004f;
uint32_t nextControlTime = 0;
uint32_t controlOverruns = 0;
const float ALPHA = 0.98f;
float gyroOffsetY = 0.0f;
float gyroY = 0.0f;
float accelY = 0.0f;
float filteredY = 0.0f;
float uprightY = 0.0f;
float balanceY = 0.0f;
float Kp = 1400.0f;
float Kd = 55.0f;
float K3 = 0.15f;
float BASE_FREQ = 1500.0f;
const float BASE_FREQ_MIN = 1500.0f;
const float BASE_FREQ_MAX = 12000.0f;
float MAX_FREQ = 12000.0f;
const float MAX_FREQ_MIN = 12000.0f;
const float MAX_FREQ_MAX = 18000.0f;
float NORMAL_RAMP = 180000.0f;
const float REACTION_SPINUP_RAMP = 8000.0f;
float REVERSAL_RAMP = 500000.0f;
float HOLD_ANGLE = 0.60f;
float REACTION_BIAS_PERCENT = 0.0f;
float FALL_ANGLE = 20.0f;
float NIDEC_PID_KP = 65.0f;
float NIDEC_PID_KI = 12.0f;
float NIDEC_PID_KD = 2.5f;
float NIDEC_PID_INTEGRAL_LIMIT = 25.0f;
float NIDEC_PID_MIN_FREQ = 500.0f;
float NIDEC_PID_ENGAGE_DEG = 0.8f;
const float NIDEC_PID_HYSTERESIS_DEG = 0.2f;
float NIDEC_PID_MAX_FREQ = 1000.0f;
float NIDEC_PID_RAMP = 1200.0f;
int NIDEC_PID_DIR_SIGN = -1;
const float REACTION_RECOVERY_START_ANGLE = 15.0f;
const float REACTION_RECOVERY_FREQ = 4000.0f;
const float REACTION_RECOVERY_RAMP = 30000.0f;
int BALANCE_SIGN = -1;
float reactionTargetFrequency = 0.0f;
float reactionCurrentFrequency = 0.0f;
float controllerDemand = 0.0f;
int requestedReactionDirection = +1;
int activeReactionDirection = 0;
bool reactionDriversEnabled = false;
bool balanceActive = false;
bool safetyTrip = false;
bool reactionReversalActive = false;
bool reactionRecoveryTransitionActive = false;
bool reactionSpinUpActive = false;
const float STEPS_PER_REV = 1600.0f;
const uint8_t REACTION_LEDC_RESOLUTION = 8;
const uint32_t REACTION_STEP_DUTY = 128;
const int NIDEC_MIN_FREQ = 100;
const int NIDEC_MANUAL_MAX_FREQ = 1000;
int nidecFrequency = 1000;
bool nidecRunning = false;
bool nidecManualRequested = false;
bool nidecForward = true;
enum NidecState
{
  NIDEC_IDLE,
  NIDEC_WAIT_DIRECTION,
  NIDEC_WAIT_ENABLE
};
NidecState nidecState = NIDEC_IDLE;
bool nidecPendingForward = true;
uint32_t nidecStateTimer = 0;
bool nidecRecoveryActive = false;
bool nidecPidEngaged = false;
bool reactionRecoveryAssistActive = false;
bool nidecRecoveryForward = true;
float nidecRecoveryIntegral = 0.0f;
float nidecRecoveryFrequency = 0.0f;
const uint32_t SERIAL_PERIOD_MS = 500;
uint32_t lastSerialTime = 0;
bool balanceEngageToast = false;
bool oledBalancingShown = false;
bool oledStartupPending = false;
uint32_t balanceEngageToastAt = 0;
const uint32_t OLED_LIVE_PERIOD_MS = 200;
uint32_t lastOledLiveTime = 0;
bool oledTxActive = false;
uint16_t oledTxIndex = 0;
const uint8_t OLED_TX_CHUNK = 32;
float BAT_ADC_CORRECTION = 1.161f;
float BAT_LOW_VOLTS = 7.7f;
const uint32_t BAT_READ_PERIOD_MS = 250;
float batteryVolts = 0.0f;
bool batterySeenHealthy = false;
uint32_t lastBatReadTime = 0;
enum BuzzerPattern
{
  BUZZER_IDLE,
  BUZZER_SINGLE,
  BUZZER_STARTUP_DOUBLE,
  BUZZER_FAST_REPEAT,
  BUZZER_SLOW_REPEAT
};
BuzzerPattern buzzerPattern = BUZZER_IDLE;
uint32_t buzzerNextStepTime = 0;
uint8_t buzzerStep = 0;
const char MAIN_PAGE[] PROGMEM = R"rawliteral(

<!DOCTYPE html>

<html>

<head>

<meta charset="UTF-8">

<meta
name="viewport"
content="width=device-width, initial-scale=1">

<meta
http-equiv="Cache-Control"
content="no-cache, no-store, must-revalidate">

<meta
http-equiv="Pragma"
content="no-cache">

<meta
http-equiv="Expires"
content="0">

<title>
Unicycle Robot
</title>

<style>

body
{
  background:#101418;
  color:white;
  font-family:Arial;
  text-align:center;
  margin:0;
  padding:15px;
}

.card
{
  max-width:650px;
  margin:auto;
  background:#1c232b;
  padding:18px;
  border-radius:16px;
}

.section
{
  background:#151b21;
  margin-top:15px;
  padding:15px;
  border-radius:12px;
}

.grid
{
  display:grid;
  grid-template-columns:1fr 1fr;
  gap:10px;
}

.box
{
  background:#0e1216;
  padding:10px;
  border-radius:10px;
}

input
{
  width:140px;
  font-size:18px;
  padding:7px;
  border:0;
  border-radius:7px;
  text-align:center;
}

.slider
{
  width:92%;
}

button
{
  font-size:16px;
  padding:12px 16px;
  margin:5px;
  border:0;
  border-radius:9px;
}

.blue
{
  background:#1976D2;
  color:white;
}

.green
{
  background:#2E7D32;
  color:white;
}

.red
{
  background:#C62828;
  color:white;
}

.orange
{
  background:#F9A825;
  color:black;
}

.backward
{
  background:#1565C0;
  color:white;
}

.state
{
  font-size:22px;
  font-weight:bold;
  margin:12px;
}

.freq
{
  font-size:25px;
  font-weight:bold;
}

table
{
  width:100%;
  border-collapse:collapse;
}

td
{
  padding:7px;
  border-bottom:1px solid #333;
}

.left
{
  text-align:left;
}

.right
{
  text-align:right;
}

.small
{
  font-size:12px;
  opacity:0.75;
}

</style>

</head>

<body>

<div class="card">

<h2>
DUAL REACTION-WHEEL UNICYCLE
</h2>

<div class="section">

<h2>
REACTION WHEEL BALANCE
</h2>

<div class="grid">

<div class="box">

Kp

<br>

<input
id="kp"
type="number"
value="1400"
min="0"
max="5000"
step="10">

</div>

<div class="box">

Kd

<br>

<input
id="kd"
type="number"
value="55"
min="0"
max="500"
step="1">

</div>

<div class="box">

K3 (commanded speed feedback)

<br>

<input
id="k3"
type="number"
value="0.15"
min="0"
max="1"
step="0.01">

</div>

<div class="box">

Base Frequency

<br>

<input
id="basef"
type="number"
value="1500"
min="1500"
max="12000"
step="500">

<br>

<span class="small">
1500 - 12000 Hz; raise toward 4000 if weak
</span>

</div>

<div class="box">

Maximum Frequency

<br>

<input
id="maxf"
type="number"
value="12000"
min="12000"
max="18000"
step="500">

<br>

<span class="small">
12000 - 18000 Hz
</span>

</div>

<div class="box">

Normal Ramp

<br>

<input
id="normalramp"
type="number"
value="180000"
step="5000">

</div>

<div class="box">

Reversal Ramp

<br>

<input
id="revramp"
type="number"
value="500000"
step="50000">

</div>

<div class="box">

Hold Angle

<br>

<input
id="holdangle"
type="number"
value="0.60"
step="0.10">

</div>

<div class="box">

Reaction Bias (%)

<br>

<input
id="bias"
type="number"
value="0"
min="0"
max="100"
step="1">

<br>

<span class="small">
0 = normal reversing; above 0 wheels keep one direction
</span>

</div>

</div>

<br>

<button
class="blue"
onclick="updateBalanceValues()">

UPDATE BALANCE VALUES

</button>

<br>

<button
class="green"
onclick="startBalance()">

START BALANCE

</button>

<button
class="red"
onclick="stopBalance()">

STOP BALANCE

</button>

<button
class="orange"
onclick="clearSafety()">

CLEAR SAFETY

</button>

<div
class="state"
id="balanceState">

STOP

</div>

<table>

<tr>

<td class="left">
Angle
</td>

<td class="right">
<span id="angle">0</span> deg
</td>

</tr>

<tr>

<td class="left">
Gyro
</td>

<td class="right">
<span id="gyro">0</span> deg/s
</td>

</tr>

<tr>

<td class="left">
Target Frequency
</td>

<td class="right">
<span id="reactionTarget">0</span> Hz
</td>

</tr>

<tr>

<td class="left">
Current Frequency
</td>

<td class="right">
<span id="reactionCurrent">0</span> Hz
</td>

</tr>

<tr>

<td class="left">
Reaction RPM
</td>

<td class="right">
<span id="reactionRPM">0</span>
</td>

</tr>

<tr>

<td class="left">
Direction
</td>

<td class="right">
<span id="reactionDirection">0</span>
</td>

</tr>

<tr>

<td class="left">
Reversal
</td>

<td class="right">
<span id="reactionReversal">NO</span>
</td>

</tr>

<tr>

<td class="left">
Live Base Hz
</td>

<td class="right">
<span id="liveBase">1500</span>
</td>

</tr>

<tr>

<td class="left">
Live Max Hz
</td>

<td class="right">
<span id="liveMax">12000</span>
</td>

</tr>

<tr>

<td class="left">
Battery
</td>

<td class="right">
<span id="batteryVolts">0.0</span> V
</td>

</tr>

</table>

</div>

<div class="section">

<h2>Buzzer and Battery Settings</h2>

<div class="grid">

<div class="box">
Buzzer GPIO
<br>
<input id="buzzerpin" type="number" value="4" min="2" max="17" step="1">
<br><span class="small">Allowed: 2, 4, 5, 15, 16, 17. Avoid pins used by motors and sensors. GPIO 2, 5 and 15 affect boot.</span>
</div>

<div class="box">
Low Battery Alarm (V)
<br>
<input id="batlow" type="number" value="7.7" min="6.5" max="8.4" step="0.1">
</div>

<div class="box">
Battery Voltage Correction
<br>
<input id="batcorrection" type="number" value="1.161" min="0.5" max="2" step="0.001">
</div>

</div>

<button class="blue" onclick="setBuzzerSettings()">UPDATE BUZZER SETTINGS</button>

<p class="small" id="buzzerSettingsResult"></p>

</div>

<div class="section">

<h2>
GROUND LOCOMOTION - NIDEC 24H
</h2>

<p class="small">START BALANCE calibrates upright and enables the ground-wheel pitch PID at the configured engage angle. Manual slider, FORWARD or BACKWARD take control; STOP LOCOMOTION stops the wheel and returns control to the ground PID while balancing. STOP BALANCE and E-STOP stop all motors.</p>

<div
class="state"
id="nidecState">

STOP

</div>

<button
class="green"
onclick="nidecForward()">

FORWARD

</button>

<button
class="backward"
onclick="nidecBackward()">

BACKWARD

</button>

<button
class="red"
onclick="nidecStop()">

STOP LOCOMOTION

</button>

<hr>

<h3>
Manual Nidec Frequency
</h3>

<div class="freq">

<span id="nidecFreqText">
1000
</span>

Hz

</div>

<br>

<input
type="range"
min="100"
max="1000"
step="100"
value="1000"
class="slider"
id="nidecFrequency">

<br>

<div class="small">

100 Hz - 1000 Hz

<br>

Adjustment step = 100 Hz. Release the slider to apply; FORWARD and BACKWARD also apply the selected value.

</div>

<br>

<button
class="blue"
onclick="setNidecFrequency()">

SET NIDEC FREQUENCY

</button>

<table>

<tr>

<td class="left">
Nidec Direction
</td>

<td class="right">
<span id="nidecDirection">STOP</span>
</td>

</tr>

<tr>

<td class="left">
Nidec GPIO32 PFM (not motor RPM)
</td>

<td class="right">
<span id="nidecLiveFrequency">1000</span> Hz
</td>

</tr>

</table>

<hr>

<h3>
Ground-Wheel Pitch PID
</h3>

<p class="small">Engages at the set tilt from calibrated upright while balancing (unless manual control is active). A 0.2 degree hysteresis band prevents chatter; low output stops the ground wheel below disengage. At 15-20 degrees only the reaction wheels receive the 4000 Hz recovery assist. Check direction on a restrained chassis before free balancing; these gains are untested starting values.</p>

<div class="grid">

<div class="box">

Ground Kp (Hz/deg)

<br>

<input
id="reckp"
type="number"
value="65"
min="0"
max="500"
step="5">

</div>

<div class="box">

Ground Ki (Hz/(deg*s))

<br>

<input
id="recki"
type="number"
value="12"
min="0"
max="200"
step="1">

</div>

<div class="box">

Ground Kd (Hz per deg/s)

<br>

<input
id="reckd"
type="number"
value="2.5"
min="0"
max="200"
step="0.1">

</div>

<div class="box">

Ground Min Hz

<br>

<input
id="recmin"
type="number"
value="500"
min="100"
max="1000"
step="50">

<br>

<span class="small">
100 - 1000 Hz
</span>

</div>

<div class="box">

Ground Max Hz

<br>

<input
id="recmax"
type="number"
value="1000"
min="100"
max="4000"
step="50">

<br>

<span class="small">
100 - 4000 Hz
</span>

</div>

<div class="box">

Ground Ramp

<br>

<input
id="recramp"
type="number"
value="1200"
min="10"
max="2000"
step="10">

<br>

<span class="small">
Hz/s, small = slower
</span>

</div>

<div class="box">

Ground PID Engage Angle (deg)

<br>

<input
id="recengage"
type="number"
value="0.8"
min="0.3"
max="10"
step="0.1">

</div>

</div>

<br>

<button
class="blue"
onclick="setRecoveryValues()">

UPDATE GROUND PID

</button>

<table>

<tr>

<td class="left">
Ground PID
</td>

<td class="right">
<span id="nidecRecovery">OFF</span>
</td>

</tr>

<tr>

<td class="left">
PID Frequency
</td>

<td class="right">
<span id="nidecRecoveryFrequency">0</span> Hz
</td>

</tr>

</table>

</div>

<p class="small">

Reaction wheel STEP pulses = ESP32 hardware LEDC

<br>

Nidec PFM = ESP32 hardware LEDC

</p>

</div>

<script>

let nidecSlider =
  document.getElementById(
    "nidecFrequency"
  );

let nidecFreqText =
  document.getElementById(
    "nidecFreqText"
  );

let nidecSliderDirty =
  false;

nidecSlider.oninput =
function()
{
  nidecFreqText.innerHTML =
    this.value;

  nidecSliderDirty =
    true;
};

nidecSlider.onchange =
function()
{
  setNidecFrequency();
};

async function updateBalanceValues()
{
  let url =

    "/setBalance?"

    +

    "kp=" +
    encodeURIComponent(
      document.getElementById("kp").value
    )

    +

    "&kd=" +
    encodeURIComponent(
      document.getElementById("kd").value
    )

    +

    "&k3=" +
    encodeURIComponent(
      document.getElementById("k3").value
    )

    +

    "&basef=" +
    encodeURIComponent(
      document.getElementById("basef").value
    )

    +

    "&maxf=" +
    encodeURIComponent(
      document.getElementById("maxf").value
    )

    +

    "&normalramp=" +
    encodeURIComponent(
      document.getElementById("normalramp").value
    )

    +

    "&revramp=" +
    encodeURIComponent(
      document.getElementById("revramp").value
    )

    +

    "&holdangle=" +
    encodeURIComponent(
      document.getElementById("holdangle").value
    )

    +

    "&bias=" +
    encodeURIComponent(
      document.getElementById("bias").value
    );

  await fetch(
    url,
    {
      cache:"no-store"
    }
  );

  getStatus();
}

async function startBalance()
{
  await fetch(
    "/balanceStart",
    {
      cache:"no-store"
    }
  );
}

async function stopBalance()
{
  await fetch(
    "/balanceStop",
    {
      cache:"no-store"
    }
  );
}

async function clearSafety()
{
  await fetch(
    "/clearSafety",
    {
      cache:"no-store"
    }
  );
}

async function nidecForward()
{
  await setNidecFrequency();

  await fetch(
    "/nidecForward",
    {
      cache:"no-store"
    }
  );

  getStatus();
}

async function nidecBackward()
{
  await setNidecFrequency();

  await fetch(
    "/nidecBackward",
    {
      cache:"no-store"
    }
  );

  getStatus();
}

async function nidecStop()
{
  await fetch(
    "/nidecStop",
    {
      cache:"no-store"
    }
  );

  getStatus();
}

async function setNidecFrequency()
{
  let frequency =

    document.getElementById(
      "nidecFrequency"
    ).value;

  let response = await fetch(

    "/nidecFrequency?value="

    +

    encodeURIComponent(
      frequency
    ),

    {
      cache:"no-store"
    }
  );

  if (!response.ok)
  {
    throw new Error("Nidec frequency update failed");
  }

  if (nidecSlider.value == frequency)
  {
    nidecSliderDirty = false;
  }

  getStatus();
}

async function setRecoveryValues()
{
  let url =

    "/setRecovery?"

    +

    "reckp=" +
    encodeURIComponent(
      document.getElementById("reckp").value
    )

    +

    "&recki=" +
    encodeURIComponent(
      document.getElementById("recki").value
    )

    +

    "&reckd=" +
    encodeURIComponent(
      document.getElementById("reckd").value
    )

    +

    "&recmin=" +
    encodeURIComponent(
      document.getElementById("recmin").value
    )

    +

    "&recmax=" +
    encodeURIComponent(
      document.getElementById("recmax").value
    )

    +

    "&recramp=" +
    encodeURIComponent(
      document.getElementById("recramp").value
    )

    +

    "&recengage=" +
    encodeURIComponent(
      document.getElementById("recengage").value
    );

  await fetch(
    url,
    {
      cache:"no-store"
    }
  );

  getStatus();
}

async function setBuzzerSettings()
{
  const result = document.getElementById("buzzerSettingsResult");
  try
  {
    const url = "/setBuzzer?buzzerpin=" +
      encodeURIComponent(document.getElementById("buzzerpin").value) +
      "&batlow=" +
      encodeURIComponent(document.getElementById("batlow").value) +
      "&batcorrection=" +
      encodeURIComponent(document.getElementById("batcorrection").value);
    const response = await fetch(url, {cache:"no-store"});
    const text = await response.text();
    if (!response.ok) throw new Error(text);
    result.innerText = "Saved";
    getStatus();
  }
  catch (error)
  {
    result.innerText = error.message;
  }
}

let tuningsLoaded = false;

async function getStatus()
{
  try
  {
    const response =

      await fetch(
        "/status?t=" +
        Date.now(),
        {
          cache:"no-store"
        }
      );

    const d =
      await response.json();

    if (!tuningsLoaded)
    {
      for (const id of ["kp", "kd", "k3", "basef", "maxf",
                        "normalramp", "revramp", "holdangle", "bias",
                        "reckp", "recki", "reckd", "recmin", "recmax", "recramp", "recengage",
                        "buzzerpin", "batlow", "batcorrection"])
      {
        const key = id === "basef" ? "baseFrequency" :
                    id === "maxf" ? "maxFrequency" : id;
        document.getElementById(id).value = d[key];
      }
      tuningsLoaded = true;
    }

    document.getElementById(
      "balanceState"
    ).innerText =
      d.balanceState;

    document.getElementById(
      "angle"
    ).innerText =
      Number(
        d.angle
      ).toFixed(2);

    document.getElementById(
      "gyro"
    ).innerText =
      Number(
        d.gyro
      ).toFixed(1);

    document.getElementById(
      "reactionTarget"
    ).innerText =
      Number(
        d.reactionTarget
      ).toFixed(0);

    document.getElementById(
      "reactionCurrent"
    ).innerText =
      Number(
        d.reactionCurrent
      ).toFixed(0);

    document.getElementById(
      "reactionRPM"
    ).innerText =
      Number(
        d.reactionRPM
      ).toFixed(1);

    document.getElementById(
      "reactionDirection"
    ).innerText =
      d.reactionDirection;

    document.getElementById(
      "reactionReversal"
    ).innerText =

      d.reactionReversal

      ?

      "FAST"

      :

      "NO";

    document.getElementById(
      "liveBase"
    ).innerText =
      Number(
        d.baseFrequency
      ).toFixed(0);

    document.getElementById(
      "liveMax"
    ).innerText =
      Number(
        d.maxFrequency
      ).toFixed(0);

    document.getElementById(
      "batteryVolts"
    ).innerText =
      Number(
        d.batteryVolts
      ).toFixed(1);

    document.getElementById(
      "nidecState"
    ).innerText =
      d.nidecState;

    document.getElementById(
      "nidecDirection"
    ).innerText =
      d.nidecDirection;

    document.getElementById(
      "nidecLiveFrequency"
    ).innerText =
      Number(
        d.nidecOutputFrequency
      ).toFixed(0);

    if (
      !nidecSliderDirty &&
      document.activeElement !==
      nidecSlider
    )
    {
      nidecSlider.value =
        d.nidecFrequency;

      nidecFreqText.innerHTML =
        d.nidecFrequency;
    }

    document.getElementById(
      "nidecRecovery"
    ).innerText =

      d.nidecRecovery

      ?

      d.nidecRecoveryDirection

      :

      "OFF";

    document.getElementById(
      "nidecRecoveryFrequency"
    ).innerText =
      Number(
        d.nidecRecoveryFrequency
      ).toFixed(0);
  }

  catch(error)
  {
    document.getElementById(
      "balanceState"
    ).innerText =
      "WEB ERROR";
  }
}

setInterval(
  getStatus,
  750
);

getStatus();

</script>

</body>

</html>

)rawliteral";
void addNoCacheHeaders()
{
  server.sendHeader(
    "Cache-Control",
    "no-store, no-cache, must-revalidate, max-age=0"
  );
  server.sendHeader(
    "Pragma",
    "no-cache"
  );
  server.sendHeader(
    "Expires",
    "-1"
  );
}
void enableReactionDrivers()
{
  if (
    !reactionDriversEnabled
  )
  {
    digitalWrite(
      M1_EN,
      LOW
    );
    digitalWrite(
      M2_EN,
      LOW
    );
    reactionDriversEnabled =
      true;
  }
}
void disableReactionDrivers()
{
  digitalWrite(
    M1_EN,
    HIGH
  );
  digitalWrite(
    M2_EN,
    HIGH
  );
  reactionDriversEnabled =
    false;
}
void stopReactionSteps()
{
  ledcWrite(
    M1_STEP,
    0
  );
  ledcWrite(
    M2_STEP,
    0
  );
}
void setReactionFrequency(
  uint32_t frequency
)
{
  if (
    frequency <
    1
  )
  {
    stopReactionSteps();
    return;
  }
  ledcWriteTone(
    M1_STEP,
    frequency
  );
  ledcWriteTone(
    M2_STEP,
    frequency
  );
  ledcWrite(
    M1_STEP,
    REACTION_STEP_DUTY
  );
  ledcWrite(
    M2_STEP,
    REACTION_STEP_DUTY
  );
}
void setReactionDirection(
  int direction
)
{
  stopReactionSteps();
  delayMicroseconds(
    100
  );
  if (
    direction >
    0
  )
  {
    digitalWrite(
      M1_DIR,
      LOW
    );
    digitalWrite(
      M2_DIR,
      LOW
    );
  }
  else
  {
    digitalWrite(
      M1_DIR,
      HIGH
    );
    digitalWrite(
      M2_DIR,
      HIGH
    );
  }
  delayMicroseconds(
    100
  );
  activeReactionDirection =
    direction;
}
void stopReactionImmediate()
{
  reactionTargetFrequency =
    0.0f;
  reactionCurrentFrequency =
    0.0f;
  controllerDemand =
    0.0f;
  reactionReversalActive =
    false;
  reactionRecoveryTransitionActive =
    false;
  reactionSpinUpActive =
    false;
  activeReactionDirection =
    0;
  stopReactionSteps();
  disableReactionDrivers();
}
void stopNidecImmediate();
void stopBalance()
{
  if (oledOK && (balanceEngageToast || oledBalancingShown))
  {
    oledTxActive = false;
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(40, 24);
    display.print("STOP");
    display.display();
  }
  balanceEngageToast = false;
  oledBalancingShown = false;
  balanceActive = false;
  stopReactionImmediate();
  stopNidecImmediate();
}
void stopNidecImmediate()
{
  ledcWrite(
    NIDEC_YELLOW,
    0
  );
  digitalWrite(
    NIDEC_BLUE,
    LOW
  );
  nidecRunning =
    false;
  nidecManualRequested =
    false;
  nidecState =
    NIDEC_IDLE;
  nidecRecoveryActive =
    false;
  nidecPidEngaged =
    false;
  nidecRecoveryIntegral =
    0.0f;
  nidecRecoveryFrequency =
    0.0f;
}
void stopNidecManual()
{
  stopNidecImmediate();
  nidecManualRequested = !(balanceActive && !safetyTrip);
}
void requestNidecDirection(
  bool forward
)
{
  if (nidecState != NIDEC_IDLE &&
      nidecPendingForward == forward)
  {
    return;
  }
  if (
    nidecRunning
    &&
    nidecForward ==
    forward
    &&
    nidecState ==
    NIDEC_IDLE
  )
  {
    return;
  }
  ledcWrite(
    NIDEC_YELLOW,
    0
  );
  digitalWrite(
    NIDEC_BLUE,
    LOW
  );
  nidecRunning =
    false;
  nidecPendingForward =
    forward;
  nidecState =
    NIDEC_WAIT_DIRECTION;
  nidecStateTimer =
    millis();
}
void takeoverNidecManual(
  bool forward
)
{
  nidecManualRequested = true;
  nidecRecoveryActive = false;
  nidecRecoveryIntegral = 0.0f;
  nidecRecoveryFrequency = 0.0f;
  requestNidecDirection(
    forward
  );
  if (
    nidecRunning
    &&
    nidecState ==
    NIDEC_IDLE
    &&
    nidecForward ==
    forward
  )
  {
    ledcChangeFrequency(
      NIDEC_YELLOW,
      nidecFrequency,
      8
    );
    ledcWrite(
      NIDEC_YELLOW,
      128
    );
  }
}
void updateNidec()
{
  uint32_t now =
    millis();
  if (
    nidecState ==
    NIDEC_WAIT_DIRECTION
  )
  {
    if (
      now -
      nidecStateTimer >=
      100
    )
    {
      nidecForward =
        nidecPendingForward;
      if (
        nidecForward
      )
      {
        digitalWrite(
          NIDEC_GREEN,
          HIGH
        );
      }
      else
      {
        digitalWrite(
          NIDEC_GREEN,
          LOW
        );
      }
      nidecState =
        NIDEC_WAIT_ENABLE;
      nidecStateTimer =
        now;
    }
  }
  else if (
    nidecState ==
    NIDEC_WAIT_ENABLE
  )
  {
    if (
      now -
      nidecStateTimer >=
      50
    )
    {
      ledcChangeFrequency(
        NIDEC_YELLOW,
        constrain(
          nidecRecoveryActive
          ?
          (int)nidecRecoveryFrequency
          :
          nidecFrequency,
          NIDEC_MIN_FREQ,
          NIDEC_MANUAL_MAX_FREQ
        ),
        8
      );
      digitalWrite(
        NIDEC_BLUE,
        HIGH
      );
      ledcWrite(
        NIDEC_YELLOW,
        128
      );
      nidecRunning =
        true;
      nidecState =
        NIDEC_IDLE;
      Serial.print(
        "NIDEC "
      );
      Serial.print(
        nidecForward
        ?
        "FORWARD"
        :
        "BACKWARD"
      );
      Serial.print(
        " | "
      );
      Serial.print(
        nidecFrequency
      );
      Serial.println(
        " Hz"
      );
    }
  }
}
void setNidecFrequency(
  int frequency
)
{
  nidecFrequency =
    constrain(
      frequency,
      NIDEC_MIN_FREQ,
      NIDEC_MANUAL_MAX_FREQ
    );
  nidecManualRequested = true;
  nidecRecoveryActive = false;
  nidecPidEngaged = false;
  nidecRecoveryIntegral = 0.0f;
  nidecRecoveryFrequency = 0.0f;
  if (settingsReady && (!settings.isKey("nidecf") || settings.getInt("nidecf") != nidecFrequency))
    settings.putInt("nidecf", nidecFrequency);
  if (
    nidecRunning &&
    nidecState == NIDEC_IDLE
  )
  {
    ledcChangeFrequency(
      NIDEC_YELLOW,
      nidecFrequency,
      8
    );
    ledcWrite(
      NIDEC_YELLOW,
      128
    );
  }
  Serial.print(
    "NIDEC MANUAL SETPOINT = "
  );
  Serial.print(
    nidecFrequency
  );
  Serial.println(
    " Hz"
  );
}
float calculateAccelY(
  sensors_event_t &a
)
{
  return
    atan2(
      -a.acceleration.x,
      sqrt(
        a.acceleration.y *
        a.acceleration.y
        +
        a.acceleration.z *
        a.acceleration.z
      )
    )
    *
    180.0f /
    PI;
}
void calibrateGyro()
{
  stopBalance();
  Serial.println();
  Serial.println(
    "GYRO CALIBRATION"
  );
  Serial.println(
    "KEEP ROBOT STILL"
  );
  delay(
    1000
  );
  sensors_event_t a;
  sensors_event_t g;
  sensors_event_t temp;
  double sumY =
    0.0;
  for (
    int i = 0;
    i < 1000;
    i++
  )
  {
    mpu.getEvent(
      &a,
      &g,
      &temp
    );
    sumY +=
      g.gyro.y
      *
      180.0 /
      PI;
    delay(
      2
    );
  }
  gyroOffsetY =
    sumY /
    1000.0;
  Serial.print(
    "GYRO OFFSET Y = "
  );
  Serial.println(
    gyroOffsetY,
    4
  );
}
void calibrateUpright()
{
  stopReactionSteps();
  disableReactionDrivers();
  Serial.println();
  Serial.println(
    "UPRIGHT CALIBRATION"
  );
  Serial.println(
    "HOLD ROBOT UPRIGHT + STILL"
  );
  if (
    oledOK
  )
  {
    oledTxActive =
      false;
    display.clearDisplay();
    display.setTextSize(
      1
    );
    display.setTextColor(
      SSD1306_WHITE
    );
    display.setCursor(
      0,
      0
    );
    display.println(
      "UPRIGHT CAL"
    );
    display.println();
    display.println(
      "Hold upright"
    );
    display.println(
      "Keep still"
    );
    display.display();
  }
  delay(
    1000
  );
  sensors_event_t a;
  sensors_event_t g;
  sensors_event_t temp;
  float sum =
    0.0f;
  for (
    int i = 0;
    i < 250;
    i++
  )
  {
    mpu.getEvent(
      &a,
      &g,
      &temp
    );
    sum +=
      calculateAccelY(a);
    delay(
      4
    );
  }
  uprightY =
    sum /
    250.0f;
  filteredY =
    uprightY;
  balanceY =
    0.0f;
  Serial.print(
    "UPRIGHT Y = "
  );
  Serial.println(
    uprightY,
    3
  );
}
void updateMPU()
{
  sensors_event_t a;
  sensors_event_t g;
  sensors_event_t temp;
  mpu.getEvent(
    &a,
    &g,
    &temp
  );
  gyroY =
    (
      g.gyro.y
      *
      180.0f /
      PI
    )
    -
    gyroOffsetY;
  if (
    fabs(
      gyroY
    )
    <
    0.15f
  )
  {
    gyroY =
      0.0f;
  }
  accelY =
    calculateAccelY(a);
  filteredY =
    ALPHA
    *
    (
      filteredY
      +
      gyroY *
      CONTROL_DT
    )
    +
    (
      1.0f -
      ALPHA
    )
    *
    accelY;
  balanceY =
    filteredY -
    uprightY;
}
void calculateBalanceTarget()
{
  if (
    !balanceActive ||
    safetyTrip
  )
  {
    return;
  }
  if (
    fabs(
      balanceY
    )
    >=
    FALL_ANGLE
  )
  {
    safetyTrip =
      true;
    Serial.println();
    Serial.println(
      "*** FALL DETECTED ***"
    );
    stopBalance();
    return;
  }
  float error =
    -balanceY;
  controllerDemand =
    (
      Kp *
      error
      -
      Kd *
      gyroY
    )
    *
    BALANCE_SIGN;
  float reactionBiasSpeed =
    (
      REACTION_BIAS_PERCENT /
      100.0f
    )
    *
    MAX_FREQ;
  float biasedDemand =
    controllerDemand +
    reactionBiasSpeed;
  float speedAdjustedDemand =
    max(0.0f, fabs(biasedDemand) -
      K3 * reactionCurrentFrequency);
  if (
    fabs(
      balanceY
    )
    >
    HOLD_ANGLE
  )
  {
    if (
      biasedDemand >
      0.0f
    )
    {
      requestedReactionDirection =
        +1;
    }
    else if (
      biasedDemand <
      0.0f
    )
    {
      requestedReactionDirection =
        -1;
    }
  }
  reactionTargetFrequency =
    speedAdjustedDemand;
  if (
    reactionTargetFrequency <
    BASE_FREQ
  )
  {
    reactionTargetFrequency =
      BASE_FREQ;
  }
  if (
    reactionTargetFrequency >
    MAX_FREQ
  )
  {
    reactionTargetFrequency =
      MAX_FREQ;
  }
}
float moveToward(
  float currentValue,
  float targetValue,
  float maxChange
)
{
  if (
    currentValue <
    targetValue
  )
  {
    currentValue +=
      maxChange;
    if (
      currentValue >
      targetValue
    )
    {
      currentValue =
        targetValue;
    }
  }
  else if (
    currentValue >
    targetValue
  )
  {
    currentValue -=
      maxChange;
    if (
      currentValue <
      targetValue
    )
    {
      currentValue =
        targetValue;
    }
  }
  return currentValue;
}
void updateNidecRecovery()
{
  reactionRecoveryAssistActive = balanceActive && !safetyTrip &&
    fabs(balanceY) >= REACTION_RECOVERY_START_ANGLE;
  if (!balanceActive || safetyTrip || nidecManualRequested)
  {
    nidecRecoveryActive = false;
    nidecPidEngaged = false;
    nidecRecoveryIntegral = 0.0f;
    nidecRecoveryFrequency = 0.0f;
    return;
  }
  float error = -balanceY;
  float derivative = -gyroY;
  float oldIntegral = nidecRecoveryIntegral;
  float candidateIntegral = constrain(
    oldIntegral + error * CONTROL_DT,
    -NIDEC_PID_INTEGRAL_LIMIT,
    NIDEC_PID_INTEGRAL_LIMIT
  );
  float raw = NIDEC_PID_KP * error +
              NIDEC_PID_KI * candidateIntegral +
              NIDEC_PID_KD * derivative;
  if ((raw > NIDEC_PID_MAX_FREQ && error > 0.0f) ||
      (raw < -NIDEC_PID_MAX_FREQ && error < 0.0f))
  {
    candidateIntegral = oldIntegral;
    raw = NIDEC_PID_KP * error +
          NIDEC_PID_KI * candidateIntegral +
          NIDEC_PID_KD * derivative;
  }
  nidecRecoveryIntegral = candidateIntegral;
  raw = constrain(raw, -NIDEC_PID_MAX_FREQ, NIDEC_PID_MAX_FREQ);
  if (fabs(error) < 0.25f && fabs(gyroY) < 2.0f)
  {
    nidecRecoveryIntegral = moveToward(
      nidecRecoveryIntegral, 0.0f, 2.0f * CONTROL_DT);
    raw = 0.0f;
  }
  float demand = fabs(raw);

  bool angleEngage = fabs(error) >=
    (nidecPidEngaged ? NIDEC_PID_ENGAGE_DEG - NIDEC_PID_HYSTERESIS_DEG :
     NIDEC_PID_ENGAGE_DEG);
  if (!nidecPidEngaged &&
      (angleEngage || demand >= NIDEC_PID_MIN_FREQ))
  {
    nidecPidEngaged = true;
    Serial.println("[NIDEC PID] engaged");
  }
  else if (nidecPidEngaged && !angleEngage && demand < NIDEC_MIN_FREQ)
  {
    nidecPidEngaged = false;
    Serial.println("[NIDEC PID] disengaged");
  }
  float desired = 0.0f;
  if (nidecPidEngaged)
  {
    desired = angleEngage ?
      (demand < NIDEC_PID_MIN_FREQ ? NIDEC_PID_MIN_FREQ : demand) :
      ((demand < NIDEC_MIN_FREQ) ? 0.0f :
      (demand < NIDEC_PID_MIN_FREQ ? (float)NIDEC_MIN_FREQ : demand));
  }
  bool wantForward = angleEngage ? error > 0.0f : raw > 0.0f;
  if (NIDEC_PID_DIR_SIGN < 0) wantForward = !wantForward;
  bool reversing = desired > 0.0f && nidecRecoveryActive &&
                   nidecRecoveryForward != wantForward;
  if (reversing) desired = 0.0f;
  nidecRecoveryFrequency = moveToward(
    nidecRecoveryFrequency,
    desired,
    NIDEC_PID_RAMP * CONTROL_DT
  );
  if (nidecRecoveryFrequency < NIDEC_MIN_FREQ)
  {
    if (nidecRecoveryActive || nidecRunning || nidecState != NIDEC_IDLE)
    {
      ledcWrite(NIDEC_YELLOW, 0);
      digitalWrite(NIDEC_BLUE, LOW);
      nidecRunning = false;
      nidecState = NIDEC_IDLE;
      nidecRecoveryActive = false;
    }
    return;
  }
  nidecRecoveryActive = true;
  nidecRecoveryForward = wantForward;
  if (!nidecRunning || nidecForward != wantForward)
  {
    requestNidecDirection(wantForward);
  }
  if (nidecRunning && nidecState == NIDEC_IDLE)
  {
    ledcChangeFrequency(NIDEC_YELLOW,
      (uint32_t)constrain(nidecRecoveryFrequency,
        (float)NIDEC_MIN_FREQ, (float)NIDEC_MANUAL_MAX_FREQ), 8);
    ledcWrite(NIDEC_YELLOW, 128);
  }
}
void updateReactionWheels()
{
  if (
    !balanceActive ||
    safetyTrip
  )
  {
    return;
  }
  if (reactionRecoveryAssistActive)
  {
    reactionRecoveryTransitionActive = true;
    requestedReactionDirection =
      (-balanceY * BALANCE_SIGN > 0.0f) ? +1 : -1;
    reactionTargetFrequency = REACTION_RECOVERY_FREQ;
  }
  if (
    !reactionDriversEnabled
  )
  {
    enableReactionDrivers();
  }
  if (
    requestedReactionDirection ==
    activeReactionDirection
  )
  {
    reactionReversalActive =
      false;
    float step =
      (reactionRecoveryTransitionActive
        ? REACTION_RECOVERY_RAMP
        : (reactionSpinUpActive
          ? REACTION_SPINUP_RAMP
          : NORMAL_RAMP))
      *
      CONTROL_DT;
    reactionCurrentFrequency =
      moveToward(
        reactionCurrentFrequency,
        reactionTargetFrequency,
        step
      );
    if (
      reactionRecoveryTransitionActive &&
      !reactionRecoveryAssistActive &&
      reactionCurrentFrequency == reactionTargetFrequency
    )
    {
      reactionRecoveryTransitionActive = false;
    }
    if (
      reactionSpinUpActive &&
      !reactionRecoveryTransitionActive &&
      reactionCurrentFrequency == reactionTargetFrequency
    )
    {
      reactionSpinUpActive = false;
    }
    if (
      !reactionRecoveryTransitionActive &&
      reactionCurrentFrequency <
      BASE_FREQ
    )
    {
      reactionCurrentFrequency =
        BASE_FREQ;
    }
    setReactionFrequency(
      (uint32_t)
      reactionCurrentFrequency
    );
    return;
  }
  reactionReversalActive =
    true;
  float reversalStep =
    REVERSAL_RAMP
    *
    CONTROL_DT;
  if (
    reactionCurrentFrequency >
    reversalStep
  )
  {
    reactionCurrentFrequency -=
      reversalStep;
    setReactionFrequency(
      (uint32_t)
      reactionCurrentFrequency
    );
  }
  else
  {
    stopReactionSteps();
    reactionCurrentFrequency =
      0.0f;
    setReactionDirection(
      requestedReactionDirection
    );
    reactionCurrentFrequency =
      reactionRecoveryAssistActive ? REACTION_RECOVERY_FREQ : BASE_FREQ;
    setReactionFrequency(
      (uint32_t)
      reactionCurrentFrequency
    );
    reactionReversalActive =
      false;
  }
}
void startBalance()
{
  safetyTrip =
    false;
  calibrateUpright();
  if (digitalRead(ESTOP_PIN) == LOW)
  {
    safetyTrip = true;
    stopBalance();
    return;
  }
  requestedReactionDirection =
    +1;
  activeReactionDirection =
    0;
  reactionCurrentFrequency =
    BASE_FREQ;
  reactionTargetFrequency =
    BASE_FREQ;
  reactionReversalActive =
    false;
  reactionRecoveryTransitionActive =
    false;
  reactionSpinUpActive =
    true;
  if (!nidecRunning && nidecState == NIDEC_IDLE)
    nidecManualRequested = false;
  nidecRecoveryActive = false;
  nidecRecoveryIntegral = 0.0f;
  nidecRecoveryFrequency = 0.0f;
  reactionRecoveryAssistActive = false;
  enableReactionDrivers();
  setReactionDirection(
    requestedReactionDirection
  );
  setReactionFrequency(
    (uint32_t)
    BASE_FREQ
  );
  balanceActive =
    true;
  balanceEngageToast = true;
  balanceEngageToastAt = millis();
  buzzerOneShot(
    BUZZER_SINGLE
  );
  nextControlTime =
    micros() +
    CONTROL_PERIOD_US;
  if (oledOK)
  {
    oledTxActive = false;
    display.clearDisplay();
    display.drawBitmap(40, 8, THUMBS_UP_BITMAP, 48, 48, SSD1306_WHITE);
    display.display();
  }
  Serial.println();
  Serial.println(
    "BALANCE ACTIVE"
  );
}
String getBalanceStateText()
{
  if (
    digitalRead(
      ESTOP_PIN
    )
    ==
    LOW
  )
  {
    return
      "E-STOP";
  }
  if (
    safetyTrip
  )
  {
    return
      "SAFETY";
  }
  if (
    balanceActive
  )
  {
    return
      "BALANCE";
  }
  return
    "STOP";
}
String getNidecStateText()
{
  if (
    nidecState !=
    NIDEC_IDLE
  )
  {
    return
      "CHANGING DIRECTION";
  }
  if (
    !nidecRunning
  )
  {
    return
      "STOP";
  }
  if (
    nidecForward
  )
  {
    return
      "FORWARD";
  }
  return
    "BACKWARD";
}
void handleStatus()
{
  float reactionRPM =
    reactionCurrentFrequency
    *
    60.0f /
    STEPS_PER_REV;
  String reactionDirectionText;
  if (
    activeReactionDirection >
    0
  )
  {
    reactionDirectionText =
      "+";
  }
  else if (
    activeReactionDirection <
    0
  )
  {
    reactionDirectionText =
      "-";
  }
  else
  {
    reactionDirectionText =
      "0";
  }
  String json;
  json.reserve(
    1200
  );
  json =
    "{";
  json +=
    "\"balanceState\":\"";
  json +=
    getBalanceStateText();
  json +=
    "\"";
  json +=
    ",\"angle\":";
  json +=
    String(
      balanceY,
      3
    );
  json +=
    ",\"gyro\":";
  json +=
    String(
      gyroY,
      2
    );
  json +=
    ",\"reactionTarget\":";
  json +=
    String(
      reactionTargetFrequency,
      1
    );
  json +=
    ",\"reactionCurrent\":";
  json +=
    String(
      reactionCurrentFrequency,
      1
    );
  json +=
    ",\"reactionRPM\":";
  json +=
    String(
      reactionRPM,
      1
    );
  json +=
    ",\"reactionDirection\":\"";
  json +=
    reactionDirectionText;
  json +=
    "\"";
  json +=
    ",\"reactionReversal\":";
  json +=
    reactionReversalActive
    ?
    "true"
    :
    "false";
  json +=
    ",\"baseFrequency\":";
  json +=
    String(
      BASE_FREQ,
      0
    );
  json +=
    ",\"maxFrequency\":";
  json +=
    String(
      MAX_FREQ,
      0
    );
  json += ",\"kp\":" + String(Kp, 2);
  json += ",\"kd\":" + String(Kd, 2);
  json += ",\"k3\":" + String(K3, 4);
  json += ",\"normalramp\":" + String(NORMAL_RAMP, 0);
  json += ",\"revramp\":" + String(REVERSAL_RAMP, 0);
  json += ",\"holdangle\":" + String(HOLD_ANGLE, 2);
  json += ",\"bias\":" + String(REACTION_BIAS_PERCENT, 1);
  json += ",\"reckp\":" + String(NIDEC_PID_KP, 2);
  json += ",\"recki\":" + String(NIDEC_PID_KI, 2);
  json += ",\"reckd\":" + String(NIDEC_PID_KD, 2);
  json += ",\"recmin\":" + String(NIDEC_PID_MIN_FREQ, 0);
  json += ",\"recmax\":" + String(NIDEC_PID_MAX_FREQ, 0);
  json += ",\"recramp\":" + String(NIDEC_PID_RAMP, 0);
  json += ",\"recengage\":" + String(NIDEC_PID_ENGAGE_DEG, 2);
  json += ",\"buzzerpin\":" + String(BUZZER_PIN);
  json += ",\"batlow\":" + String(BAT_LOW_VOLTS, 2);
  json += ",\"batcorrection\":" + String(BAT_ADC_CORRECTION, 3);
  json += ",\"balanceActive\":";
  json += balanceActive ? "true" : "false";
  json +=
    ",\"nidecState\":\"";
  json +=
    getNidecStateText();
  json +=
    "\"";
  json +=
    ",\"nidecDirection\":\"";
  json +=
    getNidecStateText();
  json +=
    "\"";
  json +=
    ",\"nidecFrequency\":";
  json +=
    String(
      nidecFrequency
    );
  json +=
    ",\"nidecOutputFrequency\":";
  json +=
    String(
      nidecRunning ? ledcReadFreq(NIDEC_YELLOW) : 0
    );
  json +=
    ",\"nidecRecovery\":";
  json +=
    nidecRecoveryActive
    ?
    "true"
    :
    "false";
  json +=
    ",\"nidecRecoveryDirection\":\"";
  json +=
    nidecRecoveryForward
    ?
    "FORWARD"
    :
    "BACKWARD";
  json +=
    "\"";
  json +=
    ",\"nidecRecoveryFrequency\":";
  json +=
    String(
      nidecRecoveryFrequency,
      1
    );
  json +=
    ",\"batteryVolts\":";
  json +=
    String(
      batteryVolts,
      2
    );
  json +=
    "}";
  addNoCacheHeaders();
  server.send(
    200,
    "application/json",
    json
  );
}
void saveTuning(const char* key, float value)
{
  if (settingsReady && (!settings.isKey(key) || settings.getFloat(key) != value))
    settings.putFloat(key, value);
}

void handleSetBalance()
{
  if (
    server.hasArg(
      "kp"
    )
  )
  {
    Kp =
      constrain(
        server.arg("kp")
        .toFloat(),
        0.0f,
        5000.0f
      );
    saveTuning("kp", Kp);
  }
  if (
    server.hasArg(
      "kd"
    )
  )
  {
    Kd =
      constrain(
        server.arg("kd")
        .toFloat(),
        0.0f,
        500.0f
      );
    saveTuning("kd", Kd);
  }
  if (server.hasArg("k3"))
  {
    K3 = constrain(
      server.arg("k3").toFloat(),
      0.0f,
      1.0f
    );
    saveTuning("k3", K3);
  }
  if (
    server.hasArg(
      "basef"
    )
  )
  {
    BASE_FREQ =
      constrain(
        server.arg("basef")
        .toFloat(),
        BASE_FREQ_MIN,
        BASE_FREQ_MAX
      );
    saveTuning("basef", BASE_FREQ);
  }
  if (
    server.hasArg(
      "maxf"
    )
  )
  {
    MAX_FREQ =
      constrain(
        server.arg("maxf")
        .toFloat(),
        MAX_FREQ_MIN,
        MAX_FREQ_MAX
      );
    saveTuning("maxf", MAX_FREQ);
  }
  if (
    MAX_FREQ <
    BASE_FREQ
  )
  {
    MAX_FREQ =
      BASE_FREQ;
    saveTuning("maxf", MAX_FREQ);
  }
  if (
    server.hasArg(
      "normalramp"
    )
  )
  {
    NORMAL_RAMP =
      constrain(
        server.arg("normalramp")
        .toFloat(),
        5000.0f,
        1000000.0f
      );
    saveTuning("normalramp", NORMAL_RAMP);
  }
  if (
    server.hasArg(
      "revramp"
    )
  )
  {
    REVERSAL_RAMP =
      constrain(
        server.arg("revramp")
        .toFloat(),
        50000.0f,
        2000000.0f
      );
    saveTuning("revramp", REVERSAL_RAMP);
  }
  if (
    server.hasArg(
      "holdangle"
    )
  )
  {
    HOLD_ANGLE =
      constrain(
        server.arg("holdangle")
        .toFloat(),
        0.10f,
        3.0f
      );
    saveTuning("holdangle", HOLD_ANGLE);
  }
  if (
    server.hasArg(
      "bias"
    )
  )
  {
    REACTION_BIAS_PERCENT =
      constrain(
        server.arg("bias")
        .toFloat(),
        0.0f,
        100.0f
      );
    saveTuning("bias", REACTION_BIAS_PERCENT);
  }
  if (
    balanceActive
    &&
    reactionCurrentFrequency <
    BASE_FREQ
  )
  {
    reactionCurrentFrequency =
      BASE_FREQ;
  }
  if (
    reactionCurrentFrequency >
    MAX_FREQ
  )
  {
    reactionCurrentFrequency =
      MAX_FREQ;
  }
  if (
    reactionTargetFrequency >
    MAX_FREQ
  )
  {
    reactionTargetFrequency =
      MAX_FREQ;
  }
  Serial.println();
  Serial.println(
    "BALANCE VALUES UPDATED"
  );
  Serial.print(
    "Kp = "
  );
  Serial.println(
    Kp
  );
  Serial.print(
    "Kd = "
  );
  Serial.println(
    Kd
  );
  Serial.print("K3 = ");
  Serial.println(K3, 3);
  Serial.print(
    "BASE = "
  );
  Serial.print(
    BASE_FREQ
  );
  Serial.println(
    " Hz"
  );
  Serial.print(
    "MAX = "
  );
  Serial.print(
    MAX_FREQ
  );
  Serial.println(
    " Hz"
  );
  Serial.print(
    "NORMAL RAMP = "
  );
  Serial.println(
    NORMAL_RAMP
  );
  Serial.print(
    "REVERSAL RAMP = "
  );
  Serial.println(
    REVERSAL_RAMP
  );
  addNoCacheHeaders();
  server.send(
    200,
    "text/plain",
    "BALANCE VALUES UPDATED"
  );
}
void handleBalanceStart()
{
  if (
    digitalRead(
      ESTOP_PIN
    )
    ==
    LOW
  )
  {
    addNoCacheHeaders();
    server.send(
      409,
      "text/plain",
      "E-STOP ACTIVE"
    );
    return;
  }
  webBalanceStartRequest =
    true;
  addNoCacheHeaders();
  server.send(
    200,
    "text/plain",
    "BALANCE START REQUESTED"
  );
}
void handleBalanceStop()
{
  webBalanceStartRequest =
    false;
  stopBalance();
  addNoCacheHeaders();
  server.send(
    200,
    "text/plain",
    "BALANCE STOPPED"
  );
}
void handleClearSafety()
{
  if (
    digitalRead(
      ESTOP_PIN
    )
    ==
    HIGH
  )
  {
    safetyTrip =
      false;
  }
  addNoCacheHeaders();
  server.send(
    200,
    "text/plain",
    "SAFETY CLEARED"
  );
}
void handleNidecForward()
{
  if (
    digitalRead(
      ESTOP_PIN
    )
    ==
    LOW
  )
  {
    addNoCacheHeaders();
    server.send(
      409,
      "text/plain",
      "E-STOP ACTIVE"
    );
    return;
  }
  takeoverNidecManual(
    true
  );
  addNoCacheHeaders();
  server.send(
    200,
    "text/plain",
    "NIDEC FORWARD"
  );
}
void handleNidecBackward()
{
  if (
    digitalRead(
      ESTOP_PIN
    )
    ==
    LOW
  )
  {
    addNoCacheHeaders();
    server.send(
      409,
      "text/plain",
      "E-STOP ACTIVE"
    );
    return;
  }
  takeoverNidecManual(
    false
  );
  addNoCacheHeaders();
  server.send(
    200,
    "text/plain",
    "NIDEC BACKWARD"
  );
}
void handleNidecStop()
{
  stopNidecManual();
  addNoCacheHeaders();
  server.send(
    200,
    "text/plain",
    "NIDEC STOPPED"
  );
}
void handleNidecFrequency()
{
  if (
    server.hasArg(
      "value"
    )
  )
  {
    int newFrequency =
      server.arg(
        "value"
      )
      .toInt();
    setNidecFrequency(
      newFrequency
    );
  }
  addNoCacheHeaders();
  server.send(
    200,
    "text/plain",
    "NIDEC FREQUENCY UPDATED"
  );
}
void handleSetRecovery()
{
  if (
    server.hasArg(
      "reckp"
    )
  )
  {
    NIDEC_PID_KP =
      constrain(
        server.arg("reckp")
        .toFloat(),
        0.0f,
        500.0f
      );
    saveTuning("reckp", NIDEC_PID_KP);
  }
  if (
    server.hasArg(
      "recki"
    )
  )
  {
    NIDEC_PID_KI =
      constrain(
        server.arg("recki")
        .toFloat(),
        0.0f,
        200.0f
      );
    saveTuning("recki", NIDEC_PID_KI);
  }
  if (
    server.hasArg(
      "reckd"
    )
  )
  {
    NIDEC_PID_KD =
      constrain(
        server.arg("reckd")
        .toFloat(),
        0.0f,
        200.0f
      );
    saveTuning("reckd", NIDEC_PID_KD);
  }
  if (
    server.hasArg(
      "recmin"
    )
  )
  {
    NIDEC_PID_MIN_FREQ =
      constrain(
        server.arg("recmin")
        .toFloat(),
        100.0f,
        1000.0f
      );
    saveTuning("recmin", NIDEC_PID_MIN_FREQ);
  }
  if (
    server.hasArg(
      "recmax"
    )
  )
  {
    NIDEC_PID_MAX_FREQ =
      constrain(
        server.arg("recmax")
        .toFloat(),
        (float)NIDEC_MIN_FREQ,
        4000.0f
      );
    saveTuning("recmax", NIDEC_PID_MAX_FREQ);
  }
  if (
    server.hasArg(
      "recramp"
    )
  )
  {
    NIDEC_PID_RAMP =
      constrain(
        server.arg("recramp")
        .toFloat(),
        10.0f,
        2000.0f
      );
    saveTuning("recramp", NIDEC_PID_RAMP);
  }
  if (server.hasArg("recengage"))
  {
    String engageText = server.arg("recengage");
    float engage = engageText.toFloat();
    if (engageText.length() == 0 || !isfinite(engage) ||
        engage < 0.3f || engage > 10.0f)
    {
      addNoCacheHeaders();
      server.send(400, "text/plain", "Ground PID engage angle: 0.3-10 degrees");
      return;
    }
    NIDEC_PID_ENGAGE_DEG = engage;
    saveTuning("recengage", NIDEC_PID_ENGAGE_DEG);
  }
  Serial.println();
  Serial.println(
    "GROUND PID VALUES UPDATED"
  );
  Serial.print(
    "GROUND PID Kp = "
  );
  Serial.println(
    NIDEC_PID_KP
  );
  Serial.print(
    "GROUND PID Ki = "
  );
  Serial.println(
    NIDEC_PID_KI
  );
  Serial.print(
    "GROUND PID Kd = "
  );
  Serial.println(
    NIDEC_PID_KD
  );
  Serial.print(
    "GROUND PID MIN = "
  );
  Serial.print(
    NIDEC_PID_MIN_FREQ
  );
  Serial.println(
    " Hz"
  );
  Serial.print(
    "GROUND PID MAX = "
  );
  Serial.print(
    NIDEC_PID_MAX_FREQ
  );
  Serial.println(
    " Hz"
  );
  Serial.print(
    "GROUND PID RAMP = "
  );
  Serial.print(
    NIDEC_PID_RAMP
  );
  Serial.println(
    " Hz/s"
  );
  addNoCacheHeaders();
  server.send(
    200,
    "text/plain",
    "GROUND PID VALUES UPDATED"
  );
}
bool buzzerPinAllowed(int pin)
{
  return pin == 2 || pin == 4 || pin == 5 ||
         pin == 15 || pin == 16 || pin == 17;
}
void handleSetBuzzer()
{
  if (!server.hasArg("buzzerpin") || !server.hasArg("batlow") ||
      !server.hasArg("batcorrection"))
  {
    addNoCacheHeaders();
    server.send(400, "text/plain", "All three settings are required");
    return;
  }
  String pinText = server.arg("buzzerpin");
  int pin = pinText.toInt();
  if (pinText != String(pin) || !buzzerPinAllowed(pin))
  {
    addNoCacheHeaders();
    server.send(400, "text/plain", "GPIO must be 2, 4, 5, 15, 16 or 17");
    return;
  }
  String lowText = server.arg("batlow");
  String correctionText = server.arg("batcorrection");
  float low = lowText.toFloat();
  float correction = correctionText.toFloat();
  if (!isfinite(low) || low < 6.5f || low > 8.4f ||
      !isfinite(correction) || correction < 0.5f || correction > 2.0f)
  {
    addNoCacheHeaders();
    server.send(400, "text/plain", "Low alarm: 6.5-8.4 V; correction: 0.5-2.0");
    return;
  }
  if (pin != BUZZER_PIN)
  {
    digitalWrite(BUZZER_PIN, LOW);
    pinMode(BUZZER_PIN, INPUT);
    BUZZER_PIN = pin;
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
    buzzerPattern = BUZZER_IDLE;
    buzzerStep = 0;
    if (settingsReady) settings.putInt("buzzpin", pin);
    Serial.print("Buzzer GPIO = ");
    Serial.println(BUZZER_PIN);
  }
  if (low != BAT_LOW_VOLTS)
  {
    BAT_LOW_VOLTS = low;
    saveTuning("batlow", low);
  }
  if (correction != BAT_ADC_CORRECTION)
  {
    BAT_ADC_CORRECTION = correction;
    saveTuning("batcorr", correction);
  }
  addNoCacheHeaders();
  server.send(200, "text/plain", "Buzzer settings saved");
}
void handleRoot()
{
  addNoCacheHeaders();
  server.send_P(
    200,
    "text/html",
    MAIN_PAGE
  );
}
void setupWeb()
{
  WiFi.mode(
    WIFI_AP
  );
  WiFi.setSleep(
    false
  );
  WiFi.softAP(
    AP_SSID,
    AP_PASSWORD
  );
  server.on(
    "/",
    HTTP_GET,
    handleRoot
  );
  server.on(
    "/status",
    HTTP_GET,
    handleStatus
  );
  server.on(
    "/setBalance",
    HTTP_GET,
    handleSetBalance
  );
  server.on(
    "/balanceStart",
    HTTP_GET,
    handleBalanceStart
  );
  server.on(
    "/balanceStop",
    HTTP_GET,
    handleBalanceStop
  );
  server.on(
    "/clearSafety",
    HTTP_GET,
    handleClearSafety
  );
  server.on(
    "/nidecForward",
    HTTP_GET,
    handleNidecForward
  );
  server.on(
    "/nidecBackward",
    HTTP_GET,
    handleNidecBackward
  );
  server.on(
    "/nidecStop",
    HTTP_GET,
    handleNidecStop
  );
  server.on(
    "/nidecFrequency",
    HTTP_GET,
    handleNidecFrequency
  );
  server.on(
    "/setRecovery",
    HTTP_GET,
    handleSetRecovery
  );
  server.on(
    "/setBuzzer",
    HTTP_GET,
    handleSetBuzzer
  );
  server.begin();
  Serial.println();
  Serial.println(
    "WEB SERVER READY"
  );
  Serial.print(
    "WiFi = "
  );
  Serial.println(
    AP_SSID
  );
  Serial.print(
    "IP = "
  );
  Serial.println(
    WiFi.softAPIP()
  );
}
void handleSerial()
{
  if (
    !Serial.available()
  )
  {
    return;
  }
  char command =
    Serial.read();
  if (
    command == 'B' ||
    command == 'b'
  )
  {
    if (
      digitalRead(
        ESTOP_PIN
      )
      ==
      HIGH
    )
    {
      startBalance();
    }
  }
  else if (
    command == 'S' ||
    command == 's'
  )
  {
    stopBalance();
  }
  else if (
    command == 'C' ||
    command == 'c'
  )
  {
    if (
      digitalRead(
        ESTOP_PIN
      )
      ==
      HIGH
    )
    {
      safetyTrip =
        false;
    }
  }
  else if (
    command == 'R' ||
    command == 'r'
  )
  {
    BALANCE_SIGN *=
      -1;
    Serial.print(
      "BALANCE SIGN = "
    );
    Serial.println(
      BALANCE_SIGN
    );
  }
  else if (
    command == 'F' ||
    command == 'f'
  )
  {
    if (digitalRead(ESTOP_PIN) == HIGH)
      takeoverNidecManual(true);
  }
  else if (
    command == 'V' ||
    command == 'v'
  )
  {
    if (digitalRead(ESTOP_PIN) == HIGH)
      takeoverNidecManual(false);
  }
  else if (
    command == 'X' ||
    command == 'x'
  )
  {
    stopNidecManual();
  }
}
void printStatus()
{
  if (
    millis() -
    lastSerialTime <
    SERIAL_PERIOD_MS
  )
  {
    return;
  }
  lastSerialTime =
    millis();
  float reactionRPM =
    reactionCurrentFrequency
    *
    60.0f /
    STEPS_PER_REV;
  Serial.print(
    "Y="
  );
  Serial.print(
    balanceY,
    2
  );
  Serial.print(
    " | GY="
  );
  Serial.print(
    gyroY,
    1
  );
  Serial.print(
    " | BASE="
  );
  Serial.print(
    BASE_FREQ,
    0
  );
  Serial.print(
    " | MAX="
  );
  Serial.print(
    MAX_FREQ,
    0
  );
  Serial.print(
    " | REACTION="
  );
  Serial.print(
    reactionCurrentFrequency,
    0
  );
  Serial.print(
    "Hz"
  );
  Serial.print(
    " | RPM="
  );
  Serial.print(
    reactionRPM,
    1
  );
  Serial.print(
    " | RDIR="
  );
  Serial.print(
    activeReactionDirection
  );
  Serial.print(
    " | REV="
  );
  Serial.print(
    reactionReversalActive
    ?
    "YES"
    :
    "NO"
  );
  Serial.print(
    " | NIDEC="
  );
  Serial.print(
    getNidecStateText()
  );
  Serial.print(
    " "
  );
  Serial.print(
    nidecFrequency
  );
  Serial.print(
    "Hz"
  );
  Serial.print(
    " | GROUND PID="
  );
  if (
    nidecRecoveryActive
  )
  {
    Serial.print(
      nidecRecoveryForward
      ?
      "FWD "
      :
      "REV "
    );
    Serial.print(
      nidecRecoveryFrequency,
      0
    );
  }
  else
  {
    Serial.print(
      "OFF"
    );
  }
  Serial.println();
}
void oledLiveBeginTx()
{
  oledTxIndex =
    0;
  Wire.beginTransmission(
    OLED_ADDRESS
  );
  Wire.write(
    0x00
  );
  Wire.write(
    0x20
  );
  Wire.write(
    0x00
  );
  Wire.write(
    0x21
  );
  Wire.write(
    0x00
  );
  Wire.write(
    0x7F
  );
  Wire.write(
    0x22
  );
  Wire.write(
    0x00
  );
  Wire.write(
    0x07
  );
  Wire.endTransmission();
  oledTxActive =
    true;
}
void oledTxService()
{
  if (
    !oledTxActive ||
    !oledOK
  )
  {
    return;
  }
  uint8_t *buf =
    display.getBuffer();
  uint16_t n =
    1024 -
    oledTxIndex;
  if (
    n >
    OLED_TX_CHUNK
  )
  {
    n =
      OLED_TX_CHUNK;
  }
  Wire.beginTransmission(
    OLED_ADDRESS
  );
  Wire.write(
    0x40
  );
  for (
    uint16_t i = 0;
    i < n;
    i++
  )
  {
    Wire.write(
      buf[
        oledTxIndex +
        i
      ]
    );
  }
  Wire.endTransmission();
  oledTxIndex +=
    n;
  if (
    oledTxIndex >=
    1024
  )
  {
    oledTxActive =
      false;
  }
}
void drawOledLive()
{
  if (!oledOK)
  {
    return;
  }
  float reactionRPM =
    reactionCurrentFrequency
    *
    60.0f /
    STEPS_PER_REV;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(balanceActive ? "BALANCING" : "STANDBY");
  display.setCursor(0, 16);
  display.print("ANG  ");
  display.print(balanceY, 2);
  display.print(" deg");
  display.setCursor(0, 28);
  display.print("GYR  ");
  display.print(gyroY, 1);
  display.print(" d/s");
  display.setCursor(0, 40);
  display.print("RPM  ");
  display.print(activeReactionDirection * reactionRPM, 0);
  display.setCursor(0, 52);
  display.print("BAT  ");
  display.print(batteryVolts, 2);
  display.print(" V");
  oledLiveBeginTx();
  oledBalancingShown = balanceActive;
  lastOledLiveTime = millis();
}
void updateOledLive()
{
  if (!oledOK || safetyTrip || balanceEngageToast || oledTxActive)
  {
    return;
  }
  if (oledStartupPending)
  {
    if (buzzerPattern == BUZZER_STARTUP_DOUBLE)
    {
      return;
    }
    oledStartupPending = false;
  }
  if ((uint32_t)(millis() - lastOledLiveTime) < OLED_LIVE_PERIOD_MS)
  {
    return;
  }
  drawOledLive();
}
void finishBalanceEngageToast()
{
  if (!balanceEngageToast || (uint32_t)(millis() - balanceEngageToastAt) < 1000)
  {
    return;
  }
  balanceEngageToast = false;
  if (oledOK && balanceActive)
  {
    drawOledLive();
  }
}
void updateBattery()
{
  if (
    millis() -
    lastBatReadTime <
    BAT_READ_PERIOD_MS
  )
  {
    return;
  }
  lastBatReadTime =
    millis();
  uint16_t adcSamples[32];
  for (uint8_t i = 0; i < 32; i++)
  {
    uint16_t sample = analogRead(BAT_ADC_PIN);
    uint8_t j = i;
    while (j > 0 && adcSamples[j - 1] > sample)
    {
      adcSamples[j] = adcSamples[j - 1];
      j--;
    }
    adcSamples[j] = sample;
  }
  float adcMedian =
    (adcSamples[15] + adcSamples[16]) * 0.5f;
  static bool batteryFilterReady = false;
  static float filteredAdc = 0.0f;
  if (!batteryFilterReady)
  {
    filteredAdc = adcMedian;
    batteryFilterReady = true;
  }
  else
  {
    filteredAdc = 0.85f * filteredAdc + 0.15f * adcMedian;
  }
  batteryVolts =
    (filteredAdc / 4095.0f) *
    3.3f *
    (127.0f / 27.0f) *
    BAT_ADC_CORRECTION;
  if (
    batteryVolts >=
    BAT_LOW_VOLTS + 0.2f
  )
  {
    batterySeenHealthy =
      true;
  }
}
void buzzerOneShot(
  BuzzerPattern pattern
)
{
  if (
    buzzerPattern ==
    BUZZER_FAST_REPEAT
  )
  {
    return;
  }
  buzzerPattern =
    pattern;
  buzzerStep =
    0;
  digitalWrite(
    BUZZER_PIN,
    HIGH
  );
  buzzerNextStepTime =
    millis() +
    120;
}
void updateBuzzer()
{
  bool alarmActive =
    (
      digitalRead(
        ESTOP_PIN
      )
      ==
      LOW
    )
    ||
    safetyTrip;
  bool batteryLow =
    (
      batteryVolts >
      0.5f
    )
    &&
    (
      batteryVolts <=
      BAT_LOW_VOLTS
    )
    &&
    (
      batterySeenHealthy ||
      batteryVolts >= 6.5f
    );
  if (
    alarmActive
  )
  {
    if (
      buzzerPattern !=
      BUZZER_FAST_REPEAT
    )
    {
      buzzerPattern =
        BUZZER_FAST_REPEAT;
      buzzerStep =
        0;
      digitalWrite(
        BUZZER_PIN,
        HIGH
      );
      buzzerNextStepTime =
        millis() +
        120;
    }
  }
  else if (
    buzzerPattern ==
    BUZZER_FAST_REPEAT
  )
  {
    buzzerPattern =
      BUZZER_IDLE;
    buzzerStep =
      0;
    digitalWrite(
      BUZZER_PIN,
      LOW
    );
  }
  if (
    !alarmActive &&
    (
      buzzerPattern ==
      BUZZER_IDLE ||
      buzzerPattern ==
      BUZZER_SLOW_REPEAT
    )
  )
  {
    if (
      batteryLow &&
      buzzerPattern ==
      BUZZER_IDLE
    )
    {
      buzzerPattern =
        BUZZER_SLOW_REPEAT;
      buzzerStep =
        0;
      digitalWrite(
        BUZZER_PIN,
        HIGH
      );
      buzzerNextStepTime =
        millis() +
        150;
    }
    else if (
      !batteryLow &&
      buzzerPattern ==
      BUZZER_SLOW_REPEAT
    )
    {
      buzzerPattern =
        BUZZER_IDLE;
      buzzerStep =
        0;
      digitalWrite(
        BUZZER_PIN,
        LOW
      );
    }
  }
  uint32_t now =
    millis();
  if (
    (int32_t)(
      now -
      buzzerNextStepTime
    )
    <
    0
  )
  {
    return;
  }
  switch (
    buzzerPattern
  )
  {
    case BUZZER_SINGLE:
      digitalWrite(
        BUZZER_PIN,
        LOW
      );
      buzzerPattern =
        BUZZER_IDLE;
      break;
    case BUZZER_STARTUP_DOUBLE:
      if (
        buzzerStep ==
        0
      )
      {
        digitalWrite(
          BUZZER_PIN,
          LOW
        );
        buzzerStep =
          1;
        buzzerNextStepTime =
          now +
          120;
      }
      else if (
        buzzerStep ==
        1
      )
      {
        digitalWrite(
          BUZZER_PIN,
          HIGH
        );
        buzzerStep =
          2;
        buzzerNextStepTime =
          now +
          120;
      }
      else
      {
        digitalWrite(
          BUZZER_PIN,
          LOW
        );
        buzzerPattern =
          BUZZER_IDLE;
      }
      break;
    case BUZZER_FAST_REPEAT:
      if (
        buzzerStep ==
        0
      )
      {
        digitalWrite(
          BUZZER_PIN,
          LOW
        );
        buzzerStep =
          1;
        buzzerNextStepTime =
          now +
          180;
      }
      else
      {
        digitalWrite(
          BUZZER_PIN,
          HIGH
        );
        buzzerStep =
          0;
        buzzerNextStepTime =
          now +
          120;
      }
      break;
    case BUZZER_SLOW_REPEAT:
      if (
        buzzerStep ==
        0
      )
      {
        digitalWrite(
          BUZZER_PIN,
          LOW
        );
        buzzerStep =
          1;
        buzzerNextStepTime =
          now +
          1000;
      }
      else
      {
        digitalWrite(
          BUZZER_PIN,
          HIGH
        );
        buzzerStep =
          0;
        buzzerNextStepTime =
          now +
          150;
      }
      break;
    default:
      break;
  }
}
void emergencyStopAll()
{
  webBalanceStartRequest =
    false;
  stopBalance();
  stopNidecImmediate();
}
void loadSavedTunings()
{
  settingsReady = settings.begin("unicycle", false);
  if (!settingsReady)
  {
    Serial.println("NVS settings unavailable; using compiled defaults");
    return;
  }
  Kp = constrain(settings.getFloat("kp", Kp), 0.0f, 5000.0f);
  Kd = constrain(settings.getFloat("kd", Kd), 0.0f, 500.0f);
  K3 = constrain(settings.getFloat("k3", K3), 0.0f, 1.0f);
  BASE_FREQ = constrain(settings.getFloat("basef", BASE_FREQ), BASE_FREQ_MIN, BASE_FREQ_MAX);
  MAX_FREQ = constrain(settings.getFloat("maxf", MAX_FREQ), MAX_FREQ_MIN, MAX_FREQ_MAX);
  if (MAX_FREQ < BASE_FREQ) MAX_FREQ = BASE_FREQ;
  NORMAL_RAMP = constrain(settings.getFloat("normalramp", NORMAL_RAMP), 5000.0f, 1000000.0f);
  REVERSAL_RAMP = constrain(settings.getFloat("revramp", REVERSAL_RAMP), 50000.0f, 2000000.0f);
  HOLD_ANGLE = constrain(settings.getFloat("holdangle", HOLD_ANGLE), 0.10f, 3.0f);
  REACTION_BIAS_PERCENT = constrain(settings.getFloat("bias", REACTION_BIAS_PERCENT), 0.0f, 100.0f);
  NIDEC_PID_KP = constrain(settings.getFloat("reckp", NIDEC_PID_KP), 0.0f, 500.0f);
  NIDEC_PID_KI = constrain(settings.getFloat("recki", NIDEC_PID_KI), 0.0f, 200.0f);
  NIDEC_PID_KD = constrain(settings.getFloat("reckd", NIDEC_PID_KD), 0.0f, 200.0f);
  NIDEC_PID_MIN_FREQ = constrain(settings.getFloat("recmin", NIDEC_PID_MIN_FREQ), 100.0f, 1000.0f);
  NIDEC_PID_MAX_FREQ = constrain(settings.getFloat("recmax", NIDEC_PID_MAX_FREQ), (float)NIDEC_MIN_FREQ, 4000.0f);
  NIDEC_PID_RAMP = constrain(settings.getFloat("recramp", NIDEC_PID_RAMP), 10.0f, 2000.0f);
  NIDEC_PID_ENGAGE_DEG = constrain(settings.getFloat("recengage", NIDEC_PID_ENGAGE_DEG), 0.3f, 10.0f);
  nidecFrequency = constrain(settings.getInt("nidecf", nidecFrequency), NIDEC_MIN_FREQ, NIDEC_MANUAL_MAX_FREQ);
  int savedBuzzerPin = settings.getInt("buzzpin", BUZZER_PIN);
  if (buzzerPinAllowed(savedBuzzerPin)) BUZZER_PIN = savedBuzzerPin;
  BAT_LOW_VOLTS = constrain(settings.getFloat("batlow", BAT_LOW_VOLTS), 6.5f, 8.4f);
  BAT_ADC_CORRECTION = constrain(settings.getFloat("batcorr", BAT_ADC_CORRECTION), 0.5f, 2.0f);
}

void setup()
{
  Serial.begin(
    115200
  );
  delay(
    500
  );
  loadSavedTunings();
  Serial.print("Buzzer GPIO = ");
  Serial.println(BUZZER_PIN);
  pinMode(
    M1_DIR,
    OUTPUT
  );
  pinMode(
    M1_EN,
    OUTPUT
  );
  pinMode(
    M2_DIR,
    OUTPUT
  );
  pinMode(
    M2_EN,
    OUTPUT
  );
  digitalWrite(
    M1_EN,
    HIGH
  );
  digitalWrite(
    M2_EN,
    HIGH
  );
  pinMode(
    ESTOP_PIN,
    INPUT_PULLUP
  );
  pinMode(
    NIDEC_GREEN,
    OUTPUT
  );
  pinMode(
    NIDEC_BLUE,
    OUTPUT
  );
  digitalWrite(
    NIDEC_GREEN,
    LOW
  );
  digitalWrite(
    NIDEC_BLUE,
    LOW
  );
  pinMode(
    BUZZER_PIN,
    OUTPUT
  );
  digitalWrite(
    BUZZER_PIN,
    LOW
  );
  analogReadResolution(
    12
  );
  analogSetPinAttenuation(
    BAT_ADC_PIN,
    ADC_11db
  );
  bool ledc1OK =
    ledcAttach(
      M1_STEP,
      1000,
      REACTION_LEDC_RESOLUTION
    );
  bool ledc2OK =
    ledcAttach(
      M2_STEP,
      1000,
      REACTION_LEDC_RESOLUTION
    );
  if (
    !ledc1OK ||
    !ledc2OK
  )
  {
    Serial.println(
      "REACTION LEDC ATTACH FAILED"
    );
    while (1)
    {
      delay(
        100
      );
    }
  }
  stopReactionSteps();
  bool nidecLedcOK =
    ledcAttach(
      NIDEC_YELLOW,
      NIDEC_MIN_FREQ,
      8
    );
  if (
    !nidecLedcOK
  )
  {
    Serial.println(
      "NIDEC LEDC ATTACH FAILED"
    );
    while (1)
    {
      delay(
        100
      );
    }
  }
  ledcWrite(
    NIDEC_YELLOW,
    0
  );
  Wire.begin(
    SDA_PIN,
    SCL_PIN
  );
  Wire.setClock(
    400000
  );
  oledOK =
    display.begin(
      SSD1306_SWITCHCAPVCC,
      OLED_ADDRESS
    );
  if (oledOK)
  {
    display.clearDisplay();
    display.drawBitmap(0, 0, ROBOT_SPLASH_BITMAP, 128, 64, SSD1306_WHITE);
    display.display();
    delay(2000);
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(12, 3);
    display.println("WELCOME");
    display.setCursor(12, 24);
    display.println("UNICYCLE");
    display.setCursor(34, 45);
    display.println("ROBOT");
    display.display();
    delay(2000);
    for (int row = 0; row < 64; row += 8)
    {
      display.fillRect(0, row, 128, 8, SSD1306_BLACK);
      display.display();
    }
    for (int row = 0; row < 64; row += 8)
    {
      display.clearDisplay();
      display.setTextSize(2);
      display.setCursor(0, 0);
      display.println("UNICYCLE");
      display.setCursor(0, 20);
      display.println("ROBOT");
      display.setCursor(0, 40);
      display.println("STARTING");
      if (row < 56)
      {
        display.fillRect(0, row + 8, 128, 56 - row, SSD1306_BLACK);
      }
      display.display();
    }
  }
  if (
    !mpu.begin()
  )
  {
    Serial.println(
      "MPU6050 NOT FOUND"
    );
    while (1)
    {
      delay(
        100
      );
    }
  }
  mpu.setAccelerometerRange(
    MPU6050_RANGE_4_G
  );
  mpu.setGyroRange(
    MPU6050_RANGE_500_DEG
  );
  mpu.setFilterBandwidth(
    MPU6050_BAND_94_HZ
  );
  Serial.println(
    "MPU6050 FOUND"
  );
  calibrateGyro();
  setupWeb();
  nextControlTime =
    micros()
    +
    CONTROL_PERIOD_US;
  Serial.println();
  Serial.println(
    "========================================"
  );
  Serial.println(
    "FINAL WEB CONTROL READY"
  );
  Serial.println(
    "========================================"
  );
  Serial.println(
    "WiFi: YOUR_ROBOT_WIFI"
  );
  Serial.println(
    "Password: YOUR_PASSWORD"
  );
  Serial.println(
    "Open: 192.168.4.1"
  );
  Serial.println();
  Serial.println(
    "REACTION WHEEL:"
  );
  Serial.println(
    "Base range = 1500 - 12000 Hz"
  );
  Serial.println(
    "Max range  = 12000 - 18000 Hz"
  );
  Serial.println();
  Serial.println(
    "NIDEC LOCOMOTION:"
  );
  Serial.println(
    "Manual range = 100 - 1000 Hz"
  );
  Serial.println(
    "Step = 100 Hz"
  );
  Serial.println(
    "========================================"
  );
  updateBattery();
  buzzerOneShot(
    BUZZER_STARTUP_DOUBLE
  );
  oledStartupPending = true;
}
void loop()
{
  if (
    digitalRead(
      ESTOP_PIN
    )
    ==
    LOW
  )
  {
    safetyTrip =
      true;
    emergencyStopAll();
    updateBattery();
    updateBuzzer();
    server.handleClient();
    finishBalanceEngageToast();
    return;
  }
  uint32_t now =
    micros();
  if (
    (int32_t)(
      now -
      nextControlTime
    )
    >=
    0
  )
  {
    nextControlTime +=
      CONTROL_PERIOD_US;
    updateMPU();
    if (
      balanceActive
    )
    {
      calculateBalanceTarget();
      updateNidecRecovery();
      updateReactionWheels();
    }
    if (
      (int32_t)(
        micros() -
        nextControlTime
      )
      >
      (int32_t)
      CONTROL_PERIOD_US
    )
    {
      controlOverruns++;
      nextControlTime =
        micros()
        +
        CONTROL_PERIOD_US;
    }
  }
  updateNidec();
  server.handleClient();
  if (
    webBalanceStartRequest
  )
  {
    webBalanceStartRequest =
      false;
    if (
      digitalRead(
        ESTOP_PIN
      )
      ==
      HIGH
    )
    {
      startBalance();
    }
  }
  handleSerial();
  printStatus();
  finishBalanceEngageToast();
  updateBattery();
  updateBuzzer();
  oledTxService();
  updateOledLive();
}
