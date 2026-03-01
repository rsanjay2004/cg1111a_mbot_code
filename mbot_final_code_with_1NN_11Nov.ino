#include <MeMCore.h>

//LED Colors
MeRGBLed led(0,30);

// PIN DEFINITIONS & COMPONENT INITIALIZATION

// Ultrasonic sensor on Port 1 or 2 (using digital pins)
MeUltrasonicSensor ultrasonic(PORT_1);

// Line sensor on Port 2 (using digital pins)
MeLineFollower lineSensor(PORT_2);

// Motor control
MeDCMotor motorLeft(M1);
MeDCMotor motorRight(M2);

// HD74LS139P 2-to-4 Decoder Control Pins
#define PIN_DECODER_A A2
#define PIN_DECODER_B A3

// LDR and IR Detector analog reading pins
#define PIN_LDR_SENSE A0  // LDR voltage reading
#define PIN_IR_SENSE A1   // IR detector voltage reading

#define DECODER_GREEN 0  // Y0 = Green LED
#define DECODER_BLUE 1   // Y1 = Blue LED
#define DECODER_RED 2    // Y2 = Red LED
#define DECODER_IR 3     // Y3 = IR Emitter (via L293D motor driver)

// Motor speeds
#define MOTOR_SPEED 220  // Normal forward speed (0-255)
#define TURN_SPEED 120   // Speed during turns
#define NUDGE_SPEED 180  // Speed for small corrections

// Distance thresholds (in cm)
#define WALL_TOO_CLOSE 9.0  // Too close to wall
#define WALL_TOO_FAR 15.0   // Too far from wall
#define WALL_IDEAL 11.0     // Ideal distance from wall

// IR sensor settings
#define IR_SETTLE_TIME 5     // ms to wait after turning on IR emitter
#define IR_BASELINE_WAIT 10  // ms to wait when measuring ambient IR

// LDR settle time
#define LDR_SETTLE_TIME 100  // ms to wait after turning on LED for LDR reading

// RED paper thresholds
#define RED_R_MIN 30.90
#define RED_R_MAX 31.60
#define RED_G_MIN 32.85
#define RED_G_MAX 33.35
#define RED_B_MIN 35.15
#define RED_B_MAX 36.75

// GREEN paper thresholds
#define GREEN_R_MIN 27.25
#define GREEN_R_MAX 28.0
#define GREEN_G_MIN 33.25
#define GREEN_G_MAX 34.0
#define GREEN_B_MIN 38.25
#define GREEN_B_MAX 39.10

// BLUE paper thresholds
#define BLUE_R_MIN 28.75
#define BLUE_R_MAX 29.25
#define BLUE_G_MIN 30.75
#define BLUE_G_MAX 31.50
#define BLUE_B_MIN 39.25
#define BLUE_B_MAX 40.0

// ORANGE paper thresholds
#define ORANGE_R_MIN 29.25
#define ORANGE_R_MAX 30.0
#define ORANGE_G_MIN 33.50
#define ORANGE_G_MAX 34.0
#define ORANGE_B_MIN 36.25
#define ORANGE_B_MAX 36.90

// PINK paper thresholds
#define PINK_R_MIN 27.25
#define PINK_R_MAX 28.00
#define PINK_G_MIN 31.90
#define PINK_G_MAX 32.40
#define PINK_B_MIN 39.75
#define PINK_B_MAX 40.25

// WHITE paper thresholds
#define WHITE_R_MIN 25.25
#define WHITE_R_MAX 25.90
#define WHITE_G_MIN 31.50
#define WHITE_G_MAX 32.10
#define WHITE_B_MIN 42.15
#define WHITE_B_MAX 42.75

//paper MEANS
float RED_R_MEAN = (RED_R_MIN + RED_R_MAX) / 2;
  float RED_G_MEAN = (RED_G_MIN + RED_G_MAX) / 2;
  float RED_B_MEAN = (RED_B_MIN + RED_B_MAX) / 2;
  float GREEN_R_MEAN = (GREEN_R_MIN + GREEN_R_MAX) / 2;
  float GREEN_G_MEAN = (GREEN_G_MIN + GREEN_G_MAX) / 2;
  float GREEN_B_MEAN = (GREEN_B_MIN + GREEN_B_MAX) / 2;
  float BLUE_R_MEAN = (BLUE_R_MIN + BLUE_R_MAX) / 2;
  float BLUE_G_MEAN = (BLUE_G_MIN + BLUE_G_MAX) / 2;
  float BLUE_B_MEAN = (BLUE_B_MIN + BLUE_B_MAX) / 2;
  float ORANGE_R_MEAN = (ORANGE_R_MIN + ORANGE_R_MAX) / 2;
  float ORANGE_G_MEAN = (ORANGE_G_MIN + ORANGE_G_MAX) / 2;
  float ORANGE_B_MEAN = (ORANGE_B_MIN + ORANGE_B_MAX) / 2;
  float PINK_R_MEAN = (PINK_R_MIN + PINK_R_MAX) / 2;
  float PINK_G_MEAN = (PINK_G_MIN + PINK_G_MAX) / 2;
  float PINK_B_MEAN = (PINK_B_MIN + PINK_B_MAX) / 2;
  float WHITE_R_MEAN = (WHITE_R_MIN + WHITE_R_MAX) / 2;
  float WHITE_G_MEAN = (WHITE_G_MIN + WHITE_G_MAX) / 2;
  float WHITE_B_MEAN = (WHITE_B_MIN + WHITE_B_MAX) / 2;

// Color codes
#define COLOR_RED 1
#define COLOR_GREEN 2
#define COLOR_ORANGE 3
#define COLOR_PINK 4
#define COLOR_BLUE 5
#define COLOR_WHITE 6
#define COLOR_UNKNOWN 0

// Line sensor states
#define S1_IN_S2_IN 0
#define S1_IN_S2_OUT 1
#define S1_OUT_S2_IN 2
#define S1_OUT_S2_OUT 3

// HD74LS139P DECODER CONTROL FUNCTIONS

void selectDecoderOutput(int output) {
  switch (output) {
    case 0:  // Y0 active
      digitalWrite(PIN_DECODER_A, HIGH);
      digitalWrite(PIN_DECODER_B, LOW);
      break;

    case 1:  // Y1 active
      digitalWrite(PIN_DECODER_A, LOW);
      digitalWrite(PIN_DECODER_B, LOW);
      break;

    case 2:  // Y2 active
      digitalWrite(PIN_DECODER_A, LOW);
      digitalWrite(PIN_DECODER_B, HIGH);
      break;

    case 3:  // Y3 active
      digitalWrite(PIN_DECODER_A, HIGH);
      digitalWrite(PIN_DECODER_B, HIGH);
      break;

    default:
      // Invalid output, keep previous state
      break;
  }
}

void turnOffAllLEDs() {
}

void shineRed() {
  selectDecoderOutput(DECODER_RED);
}

void shineGreen() {
  selectDecoderOutput(DECODER_GREEN);
}

void shineBlue() {
  selectDecoderOutput(DECODER_BLUE);
}

void shineIR() {
  selectDecoderOutput(DECODER_IR);
}

// MOTOR CONTROL FUNCTIONS
void stopMotor() {
  motorLeft.stop();
  motorRight.stop();
}

void moveForward(int speed, int duration) {
  motorLeft.run(-speed);
  motorRight.run(speed);
  if (duration > 0) {
    delay(duration);
  }
}

void moveForward() {
  motorLeft.run(-MOTOR_SPEED);
  motorRight.run(MOTOR_SPEED);
}

void nudgeLeft() {
  motorLeft.run(-NUDGE_SPEED * 0.5);
  motorRight.run(NUDGE_SPEED);
  delay(20);
}

void nudgeRight() {
  motorLeft.run(-NUDGE_SPEED);
  motorRight.run(NUDGE_SPEED * 0.5);
  delay(20);
}

void turnLeft() {
  stopMotor();
  // delay(150);

  // Turn left 90 degrees
  motorLeft.run(TURN_SPEED);
  motorRight.run(TURN_SPEED);
  delay(775);

  stopMotor();
  // delay(150);
}

void turnRight() {
  stopMotor();
  // delay(150);

  // Turn right 90 degrees
  motorLeft.run(-TURN_SPEED);
  motorRight.run(-TURN_SPEED);
  delay(725);
  stopMotor();
  // delay(150);
}

void uTurn() {
  stopMotor();
  // delay(150);

  // 180-degree turn
  motorLeft.run(-TURN_SPEED);
  motorRight.run(-TURN_SPEED);
  delay(1400);

  stopMotor();
  // delay(150);
}

void doubleLeftTurn() {
  // First left turn
  turnLeft();

  // Move forward to next grid
  moveForward(MOTOR_SPEED, 900);

  // Second left turn
  turnLeft();
}

void doubleRightTurn() {
  // First right turn
  turnRight();

  // Move forward to next grid
  moveForward(MOTOR_SPEED, 950);

  // Second right turn
  turnRight();
}

// SENSOR READING FUNCTIONS
float readUltrasonic() {
  return ultrasonic.distanceCm();
}

float readIRDistance() {
  int baselineReading, irOnReading, voltageDrop;
  selectDecoderOutput(DECODER_GREEN);
  delay(IR_BASELINE_WAIT);
  baselineReading = analogRead(PIN_IR_SENSE);

  // Now turn on IR emitter
  selectDecoderOutput(DECODER_IR);
  delay(IR_SETTLE_TIME);
  irOnReading = analogRead(PIN_IR_SENSE);

  // Calculate voltage drop (more drop = closer wall)
  voltageDrop = baselineReading - irOnReading;

  float distance;

  if (voltageDrop < 15) {
    distance = 30.0;  // Very far or no wall
  } else if (voltageDrop < 40) {
    distance = 18.0;
  } else if (voltageDrop < 70) {
    distance = 13.0;
  } else if (voltageDrop < 100) {
    distance = 10.0;
  } else if (voltageDrop < 150) {
    distance = 7.0;
  } else if (voltageDrop < 200) {
    distance = 5.0;
  } else {
    distance = 3.0;  // Very close
  }

  return distance;
}

int readLineFollower() {
  return lineSensor.readSensors();
}

float sqs(float x) {
  float y=x*x;
  return y;
}

// COLOR DETECTION FUNCTION USING HD74LS139P DECODER

int detectColour() {
  int redReading = 0, greenReading = 0, blueReading = 0;
  for (int i = 0; i < 5; i++) {
    // === READ RED LED REFLECTION ===
    selectDecoderOutput(DECODER_RED);  // Decoder activates Y2
    delay(LDR_SETTLE_TIME);            // Wait for LDR to stabilize
    redReading += analogRead(PIN_LDR_SENSE);

    // === READ GREEN LED REFLECTION ===
    selectDecoderOutput(DECODER_GREEN);  // Decoder activates Y0
    delay(LDR_SETTLE_TIME);
    greenReading += analogRead(PIN_LDR_SENSE);

    // === READ BLUE LED REFLECTION ===
    selectDecoderOutput(DECODER_BLUE);  // Decoder activates Y1
    delay(LDR_SETTLE_TIME);
    blueReading += analogRead(PIN_LDR_SENSE);

    // Turn off color LEDs
    selectDecoderOutput(DECODER_IR);
  }
  // Convert to percentage from the rgb readings
  int total = redReading + greenReading + blueReading;
  float rPercent = (redReading * 100.0) / total;
  float gPercent = (greenReading * 100.0) / total;
  float bPercent = (blueReading * 100.0) / total;

  // === DEBUG OUTPUT ===
  Serial.print("RGB Readings: R=");
  Serial.print(rPercent);
  Serial.print(", G=");
  Serial.print(gPercent);
  Serial.print(", B=");
  Serial.println(bPercent);

  // COLOR CLASSIFICATION LOGIC
  // CHECK RANGE
  // WHITE
  if (rPercent >= WHITE_R_MIN && rPercent <= WHITE_R_MAX && gPercent >= WHITE_G_MIN && gPercent <= WHITE_G_MAX && bPercent >= WHITE_B_MIN && bPercent <= WHITE_B_MAX) {
    Serial.println(">>> Detected: WHITE (End of Maze!)");
    return COLOR_WHITE;
  }

  // RED
  if (rPercent >= RED_R_MIN && rPercent <= RED_R_MAX && gPercent >= RED_G_MIN && gPercent <= RED_G_MAX && bPercent >= RED_B_MIN && bPercent <= RED_B_MAX) {
    Serial.println(">>> Detected: RED (Turn Left)");
    return COLOR_RED;
  }

  // GREEN
  if (rPercent >= GREEN_R_MIN && rPercent <= GREEN_R_MAX && gPercent >= GREEN_G_MIN && gPercent <= GREEN_G_MAX && bPercent >= GREEN_B_MIN && bPercent <= GREEN_B_MAX) {
    Serial.println(">>> Detected: GREEN (Turn Right)");
    return COLOR_GREEN;
  }

  // ORANGE
  if (rPercent >= ORANGE_R_MIN && rPercent <= ORANGE_R_MAX && gPercent >= ORANGE_G_MIN && gPercent <= ORANGE_G_MAX && bPercent >= ORANGE_B_MIN && bPercent <= ORANGE_B_MAX) {
    Serial.println(">>> Detected: ORANGE (U-Turn)");
    return COLOR_ORANGE;
  }

  // PINK
  if (rPercent >= PINK_R_MIN && rPercent <= PINK_R_MAX && gPercent >= PINK_G_MIN && gPercent <= PINK_G_MAX && bPercent >= PINK_B_MIN && bPercent <= PINK_B_MAX) {
    Serial.println(">>> Detected: PINK (Double Left Turn)");
    return COLOR_PINK;
  }

  // LIGHT BLUE
  if (rPercent >= BLUE_R_MIN && rPercent <= BLUE_R_MAX && gPercent >= BLUE_G_MIN && gPercent <= BLUE_G_MAX && bPercent >= BLUE_B_MIN && bPercent <= BLUE_B_MAX) {
    Serial.println(">>> Detected: BLUE (Double Right Turn)");
    return COLOR_BLUE;
  }
  // SINGLE NEAREST NEIGHBOUR ALGORITHM
  Serial.println(">>> Detected: UNKNOWN COLOR");
  //led_color(COLOR_UNKNOWN);
  float RED_NEAR = sqs(rPercent - RED_R_MEAN) + sqs(gPercent - RED_G_MEAN) + sqs(bPercent - RED_B_MEAN);
  float GREEN_NEAR = sqs(rPercent - GREEN_R_MEAN) + sqs(gPercent - GREEN_G_MEAN) + sqs(bPercent - GREEN_B_MEAN);
  float BLUE_NEAR = sqs(rPercent - BLUE_R_MEAN) + sqs(gPercent - BLUE_G_MEAN) + sqs(bPercent - BLUE_B_MEAN);
  float ORANGE_NEAR = sqs(rPercent - ORANGE_R_MEAN) + sqs(   gPercent - ORANGE_G_MEAN) + sqs(bPercent - ORANGE_B_MEAN);
  float PINK_NEAR = sqs(rPercent - PINK_R_MEAN) + sqs(gPercent - PINK_G_MEAN) + sqs(bPercent - PINK_B_MEAN);
  float WHITE_NEAR = sqs(rPercent - WHITE_R_MEAN) + sqs(gPercent - WHITE_G_MEAN) + sqs(bPercent - WHITE_B_MEAN);
  float mn = RED_NEAR;
  int ans = COLOR_RED;
  if (GREEN_NEAR < mn) {
    mn = GREEN_NEAR;
    ans = COLOR_GREEN;
  }
  if (BLUE_NEAR < mn) {
    mn = BLUE_NEAR;
    ans = COLOR_BLUE;
  }
  if (ORANGE_NEAR < mn) {
    mn = ORANGE_NEAR;
    ans = COLOR_ORANGE;
  }
  if (PINK_NEAR < mn) {
    mn = PINK_NEAR;
    ans = COLOR_PINK;
  }
  if (WHITE_NEAR < mn) {
    mn = WHITE_NEAR;
    ans = COLOR_WHITE;
  }
  return ans;
  //return COLOR_UNKNOWN;
}


// CELEBRATORY TUNE
MeBuzzer buzzer;

void celebrate() {
  // Play victory tune
  /*
  buzzer.tone(523, 200);  // C5
  delay(220);
  buzzer.tone(659, 200);  // E5
  delay(220);
  buzzer.tone(784, 200);  // G5
  delay(220);
  buzzer.tone(1047, 400);  // C6
  delay(420);
  buzzer.tone(784, 200);  // G5
  delay(220);
  buzzer.tone(1047, 600);  // C6
  delay(620);
  buzzer.noTone();
  */
  //Mario death sfx
  buzzer.tone(494, 500);  
  delay(700);
  buzzer.tone(698, 120); 
  delay(150);
  buzzer.tone(698, 80);  
  delay(80);
  buzzer.tone(698, 80);  
  delay(110);
  buzzer.tone(659, 100);  
  delay(110);
  buzzer.tone(587, 100);  
  delay(110);
  buzzer.tone(523, 100);
  delay(110);
  buzzer.noTone();
}

//controls the LED color
void led_color(int result) {
  if(result==COLOR_RED) {
    led.setColor(255,0,0);
    led.show();
  }
  else if(result==COLOR_GREEN) {
    led.setColor(0,255,0);
    led.show();
  }
  else if(result==COLOR_BLUE) {
    led.setColor(0,0,255);
    led.show();
  }
  else if(result==COLOR_ORANGE) {
    led.setColor(204,50,0);
    led.show();
  }
  else if(result==COLOR_PINK) {
    led.setColor(252,15,192);
    led.show();
  }
  else if(result==COLOR_WHITE) {
    led.setColor(255,255,255);
    led.show();
  }
  else if(result==COLOR_UNKNOWN) { //can remove
    led.setColorAt(0,148,0,211);
    led.setColorAt(1,0,255,255);
    led.show();
  }
  return;
}

// WAYPOINT CHALLENGE HANDLER
void handleColorChallenge() {
  stopMotor();
  delay(300);  // Stop and stabilize
  int detectedColor = detectColour();
  delay(200);  // Brief pause before action

  led_color(detectedColor); //function to control LED color

  switch (detectedColor) {
    case COLOR_RED:
      Serial.println("Action: Turning LEFT");
      turnLeft();
      break;

    case COLOR_GREEN:
      Serial.println("Action: Turning RIGHT");
      turnRight();
      break;

    case COLOR_ORANGE:
      Serial.println("Action: U-TURN");
      uTurn();
      break;

    case COLOR_PINK:
      Serial.println("Action: DOUBLE LEFT TURN");
      doubleLeftTurn();
      break;

    case COLOR_BLUE:
      Serial.println("Action: DOUBLE RIGHT TURN");
      doubleRightTurn();
      break;

    case COLOR_WHITE:
      Serial.println("=== MAZE COMPLETE! ===");
      stopMotor();
      celebrate();
      // Loop forever - maze is complete
      while (1) {
        delay(1000);
      }
      break;

    default:
      Serial.println("Action: Unknown color - moving forward cautiously");
      moveForward(MOTOR_SPEED * 0.7, 400);
      break;
  }
  led.setColor(0,0,0);
  led.show();
}

// CALIBRATION HELPER FUNCTION (call from setup for calibration mode)
void calibrateColorSensor() {
  Serial.println("\n=== COLOR SENSOR CALIBRATION MODE ===");
  Serial.println("Place color papers under robot and observe readings\n");

  while (true) {
    int red, green, blue;

    selectDecoderOutput(DECODER_RED);
    delay(LDR_SETTLE_TIME);
    red = analogRead(PIN_LDR_SENSE);

    selectDecoderOutput(DECODER_GREEN);
    delay(LDR_SETTLE_TIME);
    green = analogRead(PIN_LDR_SENSE);

    selectDecoderOutput(DECODER_BLUE);
    delay(LDR_SETTLE_TIME);
    blue = analogRead(PIN_LDR_SENSE);

    Serial.print("R: ");
    Serial.print(red);
    Serial.print("\tG: ");
    Serial.print(green);
    Serial.print("\tB: ");
    Serial.println(blue);

    delay(500);
  }
}

// SETUP
void setup() {
  Serial.begin(9600);
  Serial.println("mBot Maze Navigator with HD74LS139P Decoder");
  Serial.println("============================================\n");

  // Configure decoder control pins as outputs
  pinMode(PIN_DECODER_A, OUTPUT);
  pinMode(PIN_DECODER_B, OUTPUT);

  // Configure sensor reading pins as inputs
  pinMode(PIN_LDR_SENSE, INPUT);
  pinMode(PIN_IR_SENSE, INPUT);

  // Initialize decoder to a safe state
  selectDecoderOutput(DECODER_IR);

  Serial.println("Decoder initialized");
  Serial.println("Ready to navigate!\n");

  delay(2000);
  led.setpin(13);

  // Turn off LEDs
  led.setColor(0,0,0);
}

// MAIN NAVIGATION LOOP
void loop() {
  // === CHECK FOR BLACK LINE (WAYPOINT CHALLENGE) ===
  int lineState = readLineFollower();

  if (lineState == S1_IN_S2_IN) {
    // Both line sensors detect black - we're at a waypoint!
    Serial.println("\n*** BLACK LINE DETECTED - WAYPOINT! ***");
    handleColorChallenge();

    // Move forward past the black line
    moveForward(MOTOR_SPEED, 600);

    // Brief pause to ensure we're past the line
    delay(100);
    return;
  }

  // === WALL FOLLOWING NAVIGATION ===
  float leftDist, rightDist;

  // Read sensors (assuming ultrasonic on LEFT, IR on RIGHT)
  leftDist = readUltrasonic();
  rightDist = readIRDistance();

  bool leftWallExists = (leftDist < 25.0);
  bool rightWallExists = (rightDist < 25.0);

  if (!leftWallExists && !rightWallExists) {
    // No walls detected on either side - just go straight
    moveForward();
  } else if (leftWallExists && !rightWallExists) {
    // Only left wall exists - follow it
    if (leftDist < WALL_TOO_CLOSE) {
      nudgeRight();
    } else if (leftDist > WALL_TOO_FAR) {
      nudgeLeft();
    } else {
      moveForward();
    }
  } else if (!leftWallExists && rightWallExists) {
    // Only right wall exists - follow it
    if (rightDist < WALL_TOO_CLOSE) {
      nudgeLeft();
    } else if (rightDist > WALL_TOO_FAR) {
      nudgeRight();
    } else {
      moveForward();
    }
  } else {
    // Both walls exist - stay centered
    if (leftDist < WALL_TOO_CLOSE && rightDist > WALL_TOO_FAR) {
      // Too close to left
      nudgeRight();
    } else if (rightDist < WALL_TOO_CLOSE && leftDist > WALL_TOO_FAR) {
      // Too close to right
      nudgeLeft();
    } else if (leftDist < WALL_TOO_CLOSE && rightDist < WALL_TOO_CLOSE) {
      // Too close to both - move forward slowly
      moveForward(MOTOR_SPEED * 0.7, 100);
    } else {
      // Good position
      moveForward();
    }
  }

  // delay(5);  // Small delay for sensor stability (50)
}
