// ACE Liner X4 - 4-Sensor Competitive Line Tracing Robot 
// Arduino NANO, TB6612FNG
// Last Modified: December 1, 2026
// Any questions? Feel free to contact me at: daphneuniceacena@gmail.com 


// Motor driver pins (hardwired on the board)
const int L_A = 9;     // AIN1
const int L_B = 10;    // AIN2
const int R_A = 11;    // BIN1
const int R_B = 3;     // BIN2
const int PWMA = 6;    // must be HIGH, do not use for sensors
const int PWMB = 5;    // must be HIGH, do not use for sensors
const int STBY = 12;   // must be HIGH

// Sensors, left to right
const int S1 = 2;
const int S2 = 4;     
const int S3 = 7;
const int S4 = 8;

const bool LINE_IS_HIGH = false;  // black line reads 0, white floor reads 1

// Tuning
int   baseSpeed   = 90;    // straight-line speed (0-255)
float Kp          = 16;    // raise for tighter tracking
float Kd          = 40;    // raise to damp wobble
float slowK       = 12;    // speed removed per unit of error
float alpha       = 0.5;   // error smoothing: 1 = none, lower = smoother
int   minSpeed    = 0;     // raise to ~40 if a wheel stalls at low PWM
int   searchSpeed = 80;    // spin speed when line is lost
const unsigned long LOOP_MS = 5;

const int weights[4] = {-3, -1, 1, 3};

float filtered = 0;
float lastFiltered = 0;
int lastDir = 0;           // -1 = line last seen left, 1 = right
unsigned long lastTick = 0;

void setMotor(int pinA, int pinB, int speed) {
  speed = constrain(speed, -255, 255);
  if (speed > 0) {
    analogWrite(pinA, speed);
    analogWrite(pinB, 0);
  } else if (speed < 0) {
    analogWrite(pinA, 0);
    analogWrite(pinB, -speed);
  } else {
    analogWrite(pinA, 0);
    analogWrite(pinB, 0);
  }
}

void drive(int left, int right) {
  setMotor(L_A, L_B, left);
  setMotor(R_A, R_B, right);
}

bool readSensor(int pin) {
  bool v = digitalRead(pin);
  return LINE_IS_HIGH ? v : !v;
}

void setup() {
  pinMode(L_A, OUTPUT);
  pinMode(L_B, OUTPUT);
  pinMode(R_A, OUTPUT);
  pinMode(R_B, OUTPUT);

  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(STBY, OUTPUT);
  digitalWrite(PWMA, HIGH);
  digitalWrite(PWMB, HIGH);
  digitalWrite(STBY, HIGH);

  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);

  drive(0, 0);
  delay(1000);
}

void loop() {
  if (millis() - lastTick < LOOP_MS) return;
  lastTick = millis();

  bool s[4] = {
    readSensor(S1), readSensor(S2), readSensor(S3), readSensor(S4)
  };

  int sum = 0, count = 0;
  for (int i = 0; i < 4; i++) {
    if (s[i]) {
      sum += weights[i];
      count++;
    }
  }

  // Line lost: spin toward where it was last seen
  if (count == 0) {
    if (lastDir < 0) drive(-searchSpeed, searchSpeed);
    else             drive(searchSpeed, -searchSpeed);
    return;
  }

  // Error: negative = line left, positive = line right
  float error = (float)sum / count;
  if (error < 0) lastDir = -1;
  else if (error > 0) lastDir = 1;

  // Smooth the error, then PD on the smoothed value
  filtered = alpha * error + (1.0 - alpha) * filtered;
  float correction = Kp * filtered + Kd * (filtered - lastFiltered);
  lastFiltered = filtered;

  // Slow down the more off-center we are
  float speed = baseSpeed - slowK * fabs(filtered);

  int leftSpeed  = constrain((int)(speed + correction), minSpeed, 255);
  int rightSpeed = constrain((int)(speed - correction), minSpeed, 255);

  drive(leftSpeed, rightSpeed);
}