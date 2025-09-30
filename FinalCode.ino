const int RightSensor = A0;
const int CenterSensor = A1;
const int LeftSensor = A2;
const int SpeedPin = 3;
const int RightWheelPower = 5;
const int LeftWheelPower = 6;
const int RightWheelTurn = 7;
const int LeftWheelTurn = 8;
const int ledPin = 13;
const int SpeedValue = 255;
const int Variation = 160;
int RightSensorValue;
int CenterSensorValue;
int LeftSensorValue;

void setup() {
  Serial.begin(9600);
  pinMode(RightSensor, INPUT);
  pinMode(CenterSensor, INPUT);
  pinMode(LeftSensor, INPUT);
  pinMode(SpeedPin, OUTPUT);
  pinMode(RightWheelPower, OUTPUT);
  pinMode(LeftWheelPower, OUTPUT);
  pinMode(RightWheelTurn, OUTPUT);
  pinMode(LeftWheelTurn, OUTPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(SpeedPin, HIGH); 
}

void loop() {
  UpdateSensors();
  if (CenterSensorValue == HIGH && LeftSensorValue == LOW && RightSensorValue == LOW) {
    Forward();
  } else if (LeftSensorValue == HIGH && RightSensorValue == LOW && CenterSensorValue == LOW) {
    MoveLeft();
  } else if (RightSensorValue == HIGH && LeftSensorValue == LOW && CenterSensorValue == LOW) {
    MoveRight();
  } else if (LeftSensorValue == HIGH && RightSensorValue == HIGH && CenterSensorValue == LOW) {
    HandleZigZag();
  } else {
    CheckAround();
  }
}

void Forward() {
  while (CenterSensorValue == HIGH) {
    UpdateSensors();
    digitalWrite(RightWheelTurn, HIGH);
    digitalWrite(LeftWheelTurn, HIGH);
    analogWrite(RightWheelPower, SpeedValue); 
    analogWrite(LeftWheelPower, SpeedValue); 
  }
}

void MoveLeft() {
  while (CenterSensorValue == LOW) {
    UpdateSensors();
    digitalWrite(RightWheelTurn, HIGH);
    digitalWrite(LeftWheelTurn, LOW);
    analogWrite(LeftWheelPower, SpeedValue - Variation);
    analogWrite(RightWheelPower, SpeedValue - Variation);
  }
}

void MoveRight() {
  while (CenterSensorValue == LOW) {
    UpdateSensors();
    digitalWrite(RightWheelTurn, LOW);
    digitalWrite(LeftWheelTurn, HIGH);
    analogWrite(RightWheelPower, SpeedValue - Variation);
    analogWrite(LeftWheelPower, SpeedValue - Variation);
  }
}

void HandleZigZag() {
  while (CenterSensorValue == LOW) {
    UpdateSensors();
    if (RightSensorValue == HIGH) {
      MoveRight();
    } else if (LeftSensorValue == HIGH) {
      MoveLeft();
    } else {
      CheckAround();
    }
  }
}

void CheckAround() {
  unsigned long checkStartTime = millis();
  unsigned long currentTime;
  int checkPhase = 0; 
  int checkDuration = 300;
  if (CenterSensorValue == HIGH) { // maybe i dont need this, try without it
    Forward();
    return;
  }

  while (CenterSensorValue == LOW) {
    currentTime = millis();
    UpdateSensors();
    if (LeftSensorValue == HIGH) {
      MoveLeft();
    }
    else if (RightSensorValue == HIGH){
      MoveRight();
    }

    if (currentTime - checkStartTime < checkDuration) {
      if (checkPhase % 2 == 0) {
        // Check right
        digitalWrite(RightWheelTurn, LOW);
        digitalWrite(LeftWheelTurn, HIGH);
      } else {
        // Check left
        digitalWrite(RightWheelTurn, HIGH);
        digitalWrite(LeftWheelTurn, LOW);
      }
      analogWrite(RightWheelPower, SpeedValue - Variation);
      analogWrite(LeftWheelPower, SpeedValue - Variation);
    } else {
      checkPhase++;
      checkStartTime = currentTime;
        if (checkPhase % 2 == 0) {
          checkDuration += 300;
        }
      }
    }
  }

void Reverse() {
  unsigned long FirstReverseMillis = millis();
  while (CenterSensorValue == LOW && LeftSensorValue == LOW && RightSensorValue == LOW) {
    UpdateSensors();
    if (millis() - FirstReverseMillis < 750) {
      digitalWrite(RightWheelTurn, LOW);
      digitalWrite(LeftWheelTurn, LOW);
      analogWrite(RightWheelPower, SpeedValue - Variation); 
      analogWrite(LeftWheelPower, SpeedValue);
    }  
    else if (millis() - FirstReverseMillis > 750 && millis() - FirstReverseMillis < 1500) {
      digitalWrite(RightWheelTurn, LOW);
      digitalWrite(LeftWheelTurn, LOW);
      analogWrite(RightWheelPower, SpeedValue); 
      analogWrite(LeftWheelPower, SpeedValue - Variation);
    }
    else {
      CheckAround();  
    }
  }
}

void StopMotors() {
  analogWrite(RightWheelPower, 0);
  analogWrite(LeftWheelPower, 0);
}

void UpdateSensors() {
  RightSensorValue = digitalRead(RightSensor);
  CenterSensorValue = digitalRead(CenterSensor);
  LeftSensorValue = digitalRead(LeftSensor);
}