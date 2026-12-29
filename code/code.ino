// ================= MOTOR PINS =================
int PWMA = 4;
int AIN1 = 17;
int AIN2 = 16;

int PWMB = 21;
int BIN1 = 19;
int BIN2 = 18;

int STBY = 5;

// ================= SENSOR PINS =================
int sensorPins[12] = {
  13, 12, 14, 27, 26, 25,
  33, 32, 35, 34, 36, 39
};

int sensorValues[12];

// ================= PID =================
float Kp = 15;
float Kd = 28;
float Ki = 0;

float error = 0, lastError = 0;
float smoothError = 0;

// ================= SETUP =================
void setup() {

  Serial.begin(115200);

  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);

  pinMode(PWMB, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);

  for(int i = 0; i < 12; i++) {
    pinMode(sensorPins[i], INPUT);
  }
}

// ================= READ =================
void readSensors() {
  for(int i = 0; i < 12; i++) {
    sensorValues[i] = analogRead(sensorPins[i]);
  }
}

// ================= ERROR CALC =================
float calculateError() {

  float weights[12] = {
    -8, -6,
    -3, -2,
    -1, -0.5,
     0.5, 1,
     2, 3,
     6, 8
  };

  float gain[12] = {
    1.2, 1.2,
    1.5, 2.0,
    3.5, 4.0,   // 🔥 center boost
    4.0, 3.5,
    2.0, 1.5,
    1.2, 1.2
  };

  float num = 0, den = 0;

  for(int i = 0; i < 12; i++) {

    float val = map(sensorValues[i], 0, 4095, 0, 1000);

    if(val < 200) val = 0;

    val *= gain[i];

    num += val * weights[i];
    den += val;
  }

  if(den == 0) return lastError;

  return num / den;
}

// ================= MOTOR =================
void setMotor(int left, int right) {

  // LEFT MOTOR
  if(left >= 0){
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
  } else {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);
    left = -left;
  }

  // RIGHT MOTOR (INVERTED)
  if(right >= 0){
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);
  } else {
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);
    right = -right;
  }

  left = constrain(left, 0, 150);
  right = constrain(right, 0, 150);

  analogWrite(PWMA, left);
  analogWrite(PWMB, right);
}

// ================= LOOP =================
void loop() {

  readSensors();

  error = calculateError();

  // 🔥 smoothing filter
  smoothError = 0.7 * smoothError + 0.3 * error;

  // 🔥 dead zone for straight line
  if(abs(smoothError) < 0.2) smoothError = 0;

  float derivative = smoothError - lastError;
  float correction = Kp * smoothError + Kd * derivative;

  lastError = smoothError;

  // 🔥 dynamic speed
  int dynamicSpeed;

  if(abs(smoothError) < 0.5) {
    dynamicSpeed = 120;   // FAST straight
  }
  else if(abs(smoothError) < 2) {
    dynamicSpeed = 120;
  }
  else {
    dynamicSpeed = 120;
  }

  if(abs(smoothError) > 4) {
    dynamicSpeed = 90;    // sharp turn
  }

  int leftSpeed = dynamicSpeed + correction;
  int rightSpeed = dynamicSpeed - correction;

  setMotor(leftSpeed, rightSpeed);

  Serial.println(smoothError);
}