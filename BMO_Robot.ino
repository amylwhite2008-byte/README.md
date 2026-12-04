
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==================================================
// LCD
// ==================================================

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ==================================================
// Ultrasonic Sensor
// ==================================================

const int trigPin = 7;
const int echoPin = 8;

// ==================================================
// L298N Motor Driver
// ==================================================

const int in1 = 4;
const int in2 = 5;
const int in3 = 9;
const int in4 = 10;

// ==================================================
// SETTINGS
// ==================================================

const int detectionDistance = 15;
const int releaseDistance = 20;

const unsigned long searchDuration = 10000;
const unsigned long leftTurnTime = 500;
const unsigned long rightTurnTime = 500;
const unsigned long turnPause = 150;

// ==================================================
// ROBOT STATES
// ==================================================

enum RobotMode {
  FOLLOWING,
  SEARCHING,
  QUESTIONING
};

RobotMode robotMode = FOLLOWING;

// ==================================================
// SEARCH STATES
// ==================================================

enum SearchPhase {
  TURNING_LEFT,
  PAUSE_LEFT,
  TURNING_RIGHT,
  PAUSE_RIGHT
};

SearchPhase searchPhase = TURNING_LEFT;

unsigned long searchStartTime = 0;
unsigned long phaseStartTime = 0;

// ==================================================
// QUESTION STATES
// ==================================================

enum QuestionPhase {
  INTRO,
  WAIT_FOR_CLEAR,
  WAIT_FOR_WAVE,
  SHOW_FEEDBACK,
  SHOW_COMPLETION
};

QuestionPhase questionPhase = INTRO;

unsigned long questionTimer = 0;
unsigned long clearStartTime = 0;

bool clearTiming = false;

int questionIndex = 0;

// ==================================================
// LCD DISPLAY TRACKING
// ==================================================

bool happyFaceVisible = false;

// ==================================================
// QUESTIONS
// ==================================================

const char* line1[] = {
  "Packed your",
  "Have all",
  "Wiped your",
  "Trash under",
  "Know your ride",
  "How was",
  "How can you"
};

const char* line2[] = {
  "backpack?",
  "belongings?",
  "desk?",
  "your desk?",
  "home?",
  "your day?",
  "improve tmrw?"
};

const int totalQuestions = 7;

// ==================================================
// DISTANCE FUNCTION
// ==================================================

long getDistance() {

  long total = 0;
  int validReadings = 0;

  for (int i = 0; i < 3; i++) {

    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    unsigned long duration =
      pulseIn(echoPin, HIGH, 25000UL);

    // Ignore readings with no echo

    if (duration > 0) {

      long distance = duration * 0.0343 / 2;

      total += distance;
      validReadings++;
    }

    delay(10);
  }

  // Return 0 if no valid readings were received

  if (validReadings == 0) {
    return 0;
  }

  return total / validReadings;
}

// ==================================================
// OBJECT DETECTION
// ==================================================

bool studentDetected() {

  long distance = getDistance();

  return (distance > 0 &&
          distance < detectionDistance);
}

// ==================================================
// MOTOR FUNCTIONS
// ==================================================

void moveForward() {

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);

  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void stopRobot() {

  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);

  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

void turnLeft() {

  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);

  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnRight() {

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);

  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

// ==================================================
// LCD FUNCTIONS
// ==================================================

void showHappyFace() {

  lcd.clear();

  lcd.setCursor(6, 0);
  lcd.print("^-^");

  happyFaceVisible = true;
}

void showSearching() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Searching...");

  happyFaceVisible = false;
}

void showQuestion() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(line1[questionIndex]);

  lcd.setCursor(0, 1);
  lcd.print(line2[questionIndex]);
}

// ==================================================
// START SEARCHING
// ==================================================

void startSearching() {

  robotMode = SEARCHING;

  stopRobot();

  showSearching();

  searchStartTime = millis();

  searchPhase = TURNING_LEFT;

  phaseStartTime = millis();

  turnLeft();
}

// ==================================================
// SEARCH ROUTINE
// ==================================================

void handleSearching() {

  // Check whether an object has been found

  if (studentDetected()) {

    stopRobot();

    robotMode = FOLLOWING;

    happyFaceVisible = false;

    return;
  }

  // Check the 10-second search timer

  if (millis() - searchStartTime >= searchDuration) {

    stopRobot();

    startQuestionMode();

    return;
  }

  // LEFT TURN

  if (searchPhase == TURNING_LEFT) {

    if (millis() - phaseStartTime >= leftTurnTime) {

      stopRobot();

      searchPhase = PAUSE_LEFT;

      phaseStartTime = millis();
    }
  }

  // PAUSE AFTER LEFT TURN

  else if (searchPhase == PAUSE_LEFT) {

    if (millis() - phaseStartTime >= turnPause) {

      turnRight();

      searchPhase = TURNING_RIGHT;

      phaseStartTime = millis();
    }
  }

  // RIGHT TURN

  else if (searchPhase == TURNING_RIGHT) {

    if (millis() - phaseStartTime >= rightTurnTime) {

      stopRobot();

      searchPhase = PAUSE_RIGHT;

      phaseStartTime = millis();
    }
  }

  // PAUSE AFTER RIGHT TURN

  else if (searchPhase == PAUSE_RIGHT) {

    if (millis() - phaseStartTime >= turnPause) {

      turnLeft();

      searchPhase = TURNING_LEFT;

      phaseStartTime = millis();
    }
  }
}

// ==================================================
// START QUESTION MODE
// ==================================================

void startQuestionMode() {

  robotMode = QUESTIONING;

  stopRobot();

  questionIndex = 0;

  questionPhase = INTRO;

  questionTimer = millis();

  clearTiming = false;

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Exit Ticket!");

}

// ==================================================
// HANDLE QUESTIONS
// ==================================================

void handleQuestions() {

  long distance = getDistance();

  // ----------------------------------------------
  // INTRO MESSAGE
  // ----------------------------------------------

  if (questionPhase == INTRO) {

    if (millis() - questionTimer >= 1500) {

      showQuestion();

      questionPhase = WAIT_FOR_CLEAR;

      clearTiming = false;
    }
  }

  // ----------------------------------------------
  // WAIT FOR HAND TO BE REMOVED
  // ----------------------------------------------

  else if (questionPhase == WAIT_FOR_CLEAR) {

    // An invalid reading means no echo was received.
    // A reading of 20 cm or greater also counts as clear.

    bool sensorClear =
      (distance == 0 || distance >= releaseDistance);

    if (sensorClear) {

      if (!clearTiming) {

        clearStartTime = millis();

        clearTiming = true;
      }

      // Require the sensor to stay clear for 300 ms

      if (millis() - clearStartTime >= 300) {

        questionPhase = WAIT_FOR_WAVE;
      }
    }

    else {

      clearTiming = false;
    }
  }

  // ----------------------------------------------
  // WAIT FOR HAND WAVE
  // ----------------------------------------------

  else if (questionPhase == WAIT_FOR_WAVE) {

    if (distance > 0 && distance < detectionDistance) {

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Good Job! ^-^");

      questionTimer = millis();

      questionPhase = SHOW_FEEDBACK;
    }
  }

  // ----------------------------------------------
  // SHOW GOOD JOB
  // ----------------------------------------------

  else if (questionPhase == SHOW_FEEDBACK) {

    if (millis() - questionTimer >= 1000) {

      questionIndex++;

      // Check whether all questions are finished

      if (questionIndex >= totalQuestions) {

        lcd.clear();

        lcd.setCursor(0, 0);
        lcd.print("All Done! ^-^");

        lcd.setCursor(0, 1);
        lcd.print("Great Job! ^-^");

        questionTimer = millis();

        questionPhase = SHOW_COMPLETION;
      }

      else {

        showQuestion();

        // Require hand to be removed before next response

        questionPhase = WAIT_FOR_CLEAR;

        clearTiming = false;
      }
    }
  }

  // ----------------------------------------------
  // COMPLETION MESSAGE
  // ----------------------------------------------

  else if (questionPhase == SHOW_COMPLETION) {

    if (millis() - questionTimer >= 3000) {

      stopRobot();

      robotMode = FOLLOWING;

      happyFaceVisible = false;
    }
  }
}

// ==================================================
// SETUP
// ==================================================

void setup() {

  Serial.begin(9600);

  // Ultrasonic sensor

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Motor pins

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  stopRobot();

  // LCD initialization

  lcd.init();
  lcd.backlight();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("BMO Booting...");

  delay(2000);

  lcd.clear();
}

// ==================================================
// MAIN LOOP
// ==================================================

void loop() {

  // ----------------------------------------------
  // QUESTION MODE
  // ----------------------------------------------

  if (robotMode == QUESTIONING) {

    handleQuestions();

    return;
  }

  // ----------------------------------------------
  // SEARCHING MODE
  // ----------------------------------------------

  if (robotMode == SEARCHING) {

    handleSearching();

    return;
  }

  // ----------------------------------------------
  // FOLLOWING MODE
  // ----------------------------------------------

  if (robotMode == FOLLOWING) {

    if (studentDetected()) {

      moveForward();

      // Only update LCD when necessary

      if (!happyFaceVisible) {

        showHappyFace();
      }
    }

    else {

      stopRobot();

      // Start a new 10-second search

      startSearching();
    }
  }
}
