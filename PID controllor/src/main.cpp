#include <Arduino.h>

// ─── Configuration ──────────────────────────────────────────────
#define ENCODER_PIN       2        // Interrupt pin (INT0 on Mega = pin 2)
#define PULSES_PER_REV    20       // Encoder pulses per full revolution — adjust to your encoder
#define SAMPLE_INTERVAL   100      // How often to compute RPM (ms)
#define SERIAL_BAUD       115200
// ────────────────────────────────────────────────────────────────

volatile unsigned long pulseCount = 0;   // incremented in ISR
unsigned long lastSampleTime     = 0;
unsigned long lastPulseCount     = 0;

float    rpm         = 0.0f;
float    speedRPS    = 0.0f;       // revolutions per second

// ── Interrupt Service Routine ────────────────────────────────────
void encoderISR() {
  pulseCount++;
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  pinMode(ENCODER_PIN, INPUT_PULLUP);

  // Trigger on RISING edge — change to CHANGE for quadrature encoders
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN), encoderISR, RISING);

  lastSampleTime = millis();

  // Send CSV header so the dashboard can identify columns
  Serial.println("timestamp_ms,rpm,rps");
}

void loop() {
  unsigned long now = millis();

  if (now - lastSampleTime >= SAMPLE_INTERVAL) {
    // Atomically snapshot the pulse counter
    noInterrupts();
    unsigned long snapshot = pulseCount;
    interrupts();

    unsigned long deltaPulses = snapshot - lastPulseCount;
    float         deltaTimeSec = (now - lastSampleTime) / 1000.0f;

    // RPM = (pulses / pulses_per_rev) / time_sec * 60
    if (deltaTimeSec > 0) {
      speedRPS = (deltaPulses / (float)PULSES_PER_REV) / deltaTimeSec;
      rpm      = speedRPS * 60.0f;
    }

    lastPulseCount = snapshot;
    lastSampleTime = now;

    // Output: timestamp_ms,rpm,rps
    Serial.print(now);
    Serial.print(",");
    Serial.print(rpm, 2);
    Serial.print(",");
    Serial.println(speedRPS, 4);
  }
}
