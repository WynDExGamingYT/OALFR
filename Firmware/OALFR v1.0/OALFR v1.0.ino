#define enA 10 //Enable1 L298 Pin enA 
#define in1 9  //Motor1  L298 Pin in1 
#define in2 8  //Motor1  L298 Pin in2 
#define in3 6  //Motor2  L298 Pin in3 
#define in4 7  //Motor2  L298 Pin in4 
#define enB 5  //Enable2 L298 Pin enB 
#define L_S A0 //ir sensor Left
#define M_S 12 //ir sensor Middle (pin 12)
#define R_S A1 //ir sensor Right
#define echo A2    //Echo pin
#define trigger A3 //Trigger pin
#define servo A5

// Safety Sensor & Buzzer (Flame sensor on A4 to avoid conflict with pin 5)
#define flame_sensor_pin A4
#define buzzer_pin 4

// Musical frequencies (Hz) for Phantom 4-style startup chime
#define NOTE_C6  1047
#define NOTE_D6  1175
#define NOTE_G6  1568

int Set = 15;
int distance_L, distance_F, distance_R;

// 0 = no active overshoot lock, -1 = locked left, +1 = locked right
int turnDir = 0;

void setup(){ 
Serial.begin(9600); // start serial communication at 9600bps
pinMode(R_S, INPUT); // declare ir sensor as input  
pinMode(M_S, INPUT); // declare middle ir sensor as input
pinMode(L_S, INPUT); // declare ir sensor as input
pinMode(echo, INPUT); // declare ultrasonic sensor Echo pin as input
pinMode(trigger, OUTPUT); // declare ultrasonic sensor Trigger pin as Output  
pinMode(enA, OUTPUT); // declare as output for L298 Pin enA 
pinMode(in1, OUTPUT); // declare as output for L298 Pin in1 
pinMode(in2, OUTPUT); // declare as output for L298 Pin in2 
pinMode(in3, OUTPUT); // declare as output for L298 Pin in3   
pinMode(in4, OUTPUT); // declare as output for L298 Pin in4 
pinMode(enB, OUTPUT); // declare as output for L298 Pin enB 

// Setup safety pins
pinMode(flame_sensor_pin, INPUT);
pinMode(buzzer_pin, OUTPUT);
digitalWrite(buzzer_pin, LOW);

TCCR1B = TCCR1B & 0b11111000 | 0x03;  // Set prescaler to 32 for 2 kHz (enA)
TCCR0B = TCCR0B & 0b11111000 | 0x03;  // Set prescaler to 32 for 2 kHz (enB)

pinMode(servo, OUTPUT);
 for (int angle = 70; angle <= 140; angle += 5)  {
   servoPulse(servo, angle);  }
 for (int angle = 140; angle >= 0; angle -= 5)  {       
   servoPulse(servo, angle);  }
 for (int angle = 0; angle <= 70; angle += 5)  {
   servoPulse(servo, angle);  }
distance_F = Ultrasonic_read();
djiStartupTone();
delay(500);
}

void loop(){  
//==============================================
//     Safety / Flame & Hazard Check
//==============================================  
int flame_value = digitalRead(flame_sensor_pin);
if(flame_value == LOW) {
  Stop();
  digitalWrite(buzzer_pin, HIGH);
  delay(100);
  return; // Halts line following while hazard is present
} else {
  digitalWrite(buzzer_pin, LOW);
}

//==============================================
//     Line Follower and Obstacle Avoiding
//==============================================  
distance_F = Ultrasonic_read();
Serial.print("D F=");Serial.println(distance_F);

if (distance_F <= Set) {
  turnDir = 0;
  Stop();
  tripleBeep();
  Check_side();
  delay(2);
  return;
}

int lVal = digitalRead(L_S);
int mVal = digitalRead(M_S);
int rVal = digitalRead(R_S);

if (mVal == 1) {
  // Middle sensor sees the line: clear overshoot lock and do normal live left/right tracking
  turnDir = 0;
  if (lVal == 1 && rVal == 0) {
    turnLeft();
  } else if (rVal == 1 && lVal == 0) {
    turnRight();
  } else {
    forword();
  }
} else {
  // Middle sensor is off the line: record side detection and hold last turn direction through overshoot
  if (lVal == 1 && rVal == 0) {
    turnDir = -1;
  } else if (rVal == 1 && lVal == 0) {
    turnDir = 1;
  }

  if (turnDir == -1) {
    turnLeft();
  } else if (turnDir == 1) {
    turnRight();
  } else {
    forword();
  }
}
    
delay(2);
}

void playToneStep(int freq, int durationMs, int pauseMs = 30) {
  tone(buzzer_pin, freq, durationMs);
  delay(durationMs + pauseMs);
  noTone(buzzer_pin);
}

void djiStartupTone() {
  // Opening ascending phrase: C6 -> D6 -> G6
  playToneStep(NOTE_C6, 95, 25);
  playToneStep(NOTE_D6, 95, 25);
  playToneStep(NOTE_G6, 130, 110);

  // First response motif: D6 -> G6
  playToneStep(NOTE_D6, 90, 25);
  playToneStep(NOTE_G6, 140, 110);

  // Second response motif: D6 -> G6
  playToneStep(NOTE_D6, 90, 25);
  playToneStep(NOTE_G6, 170, 40);

  digitalWrite(buzzer_pin, LOW);
}

void longBeep(){
  digitalWrite(buzzer_pin, HIGH);
  delay(500);
  digitalWrite(buzzer_pin, LOW);
}

void doubleBeep(){
  for (int i = 0; i < 2; i++) {
    digitalWrite(buzzer_pin, HIGH);
    delay(80);
    digitalWrite(buzzer_pin, LOW);
    if (i < 1) {
      delay(80);
    }
  }
}

void tripleBeep(){
  for (int i = 0; i < 3; i++) {
    digitalWrite(buzzer_pin, HIGH);
    delay(80);
    digitalWrite(buzzer_pin, LOW);
    if (i < 2) {
      delay(80);
    }
  }
}

void servoPulse (int pin, int angle){
int pwm = (angle*11) + 500;      // Convert angle to microseconds
 digitalWrite(pin, HIGH);
 delayMicroseconds(pwm);
 digitalWrite(pin, LOW);
 delay(50); // Refresh cycle of servo
}

long Ultrasonic_read(){
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);
  long time = pulseIn(echo, HIGH, 25000UL);
  if (time == 0) {
    return 999;
  }
  return time / 29 / 2;
}

void compareDistance(){
  if (distance_L > distance_R) {
    // Turn left
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enA, 140);
    analogWrite(enB, 140);
    delay(350);

    // Forward
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enA, 70);
    analogWrite(enB, 70);
    delay(600);

    // Turn right
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
    analogWrite(enA, 140);
    analogWrite(enB, 140);
    delay(350);

    // Forward
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enA, 70);
    analogWrite(enB, 70);
    delay(680);

    // Turn right
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
    analogWrite(enA, 140);
    analogWrite(enB, 140);
    delay(210);

    // Forward
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enA, 70);
    analogWrite(enB, 70);
    delay(500);
  } else {
    // Turn right
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
    analogWrite(enA, 140);
    analogWrite(enB, 140);
    delay(350);

    // Forward
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enA, 70);
    analogWrite(enB, 70);
    delay(600);

    // Turn left
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enA, 140);
    analogWrite(enB, 140);
    delay(350);

    // Forward
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enA, 70);
    analogWrite(enB, 70);
    delay(680);

    // Turn left
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enA, 120);
    analogWrite(enB, 120);
    delay(210);

    // Forward
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enA, 70);
    analogWrite(enB, 70);
    delay(250);
  }
}

void Check_side(){
    Stop();
    delay(100);
 for (int angle = 70; angle <= 140; angle += 5)  {
   servoPulse(servo, angle);  }
    delay(300);
    distance_L = Ultrasonic_read();
    Serial.print("D L=");Serial.println(distance_L);
    if (distance_L <= Set) {
      longBeep();
    } else {
      doubleBeep();
    }
    delay(100);
  for (int angle = 140; angle >= 0; angle -= 5)  {
   servoPulse(servo, angle);  }
    delay(500);
    distance_R = Ultrasonic_read();
    Serial.print("D R=");Serial.println(distance_R);
    if (distance_R <= Set) {
      longBeep();
    } else {
      doubleBeep();
    }
    delay(100);
 for (int angle = 0; angle <= 70; angle += 5)  {
   servoPulse(servo, angle);  }
    delay(300);
    compareDistance();
}

void forword(){  
digitalWrite(in1, LOW); 
digitalWrite(in2, HIGH); 
digitalWrite(in3, HIGH); 
digitalWrite(in4, LOW); 
analogWrite(enA, 80);
analogWrite(enB, 80);
}

void backword(){ 
digitalWrite(in1, HIGH); 
digitalWrite(in2, LOW); 
digitalWrite(in3, LOW); 
digitalWrite(in4, HIGH); 
analogWrite(enA, 80);
analogWrite(enB, 80);
}

void turnRight(){ 
digitalWrite(in1, LOW); 
digitalWrite(in2, HIGH); 
digitalWrite(in3, LOW); 
digitalWrite(in4, HIGH); 
analogWrite(enA, 110);
analogWrite(enB, 110);
}

void turnLeft(){ 
digitalWrite(in1, HIGH); 
digitalWrite(in2, LOW); 
digitalWrite(in3, HIGH); 
digitalWrite(in4, LOW); 
analogWrite(enA, 110);
analogWrite(enB, 110);
}

void Stop(){ 
digitalWrite(in1, LOW); 
digitalWrite(in2, LOW); 
digitalWrite(in3, LOW); 
digitalWrite(in4, LOW); 
}
