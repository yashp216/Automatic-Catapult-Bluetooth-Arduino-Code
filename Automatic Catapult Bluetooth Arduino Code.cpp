// C++ code
//Setting all pins to variables


#define FORWARD 'F'
#define BACKWARD 'B'
#define LEFT 'L'
#define RIGHT 'R'
#define CIRCLE 'C'
#define CROSS 'X'
#define TRIANGLE 'T'
#define SQUARE 'S'
#define START 'A'
#define PAUSE 'P'


#include <Servo.h>
Servo FirstServo;  // create servo object to control a servo
Servo SecondServo;  // create servo object to control a servo


const int Motor1Pin1 = 2;
const int Motor1Pin2 = 3;
const int Motor2Pin1 = 4;
const int Motor2Pin2 = 5;
const int microSwitch = 6;
const int FrontSensorTrig = 8;
const int FrontSensorEcho = 9;
const int buzzer = 11;


//Setting all operational variables
int MotorState = 0;
int TurnState = 0;
int OldMotorState = 0;
int OldTurnState = 0;
int delayTime = 10;
bool winding = false;
bool launchReady = false;
float idealDist = 45;
float timer = 0;


void setup()
{
  //Setup Pins
  Serial.begin(9600);
  pinMode(Motor1Pin1, OUTPUT);
  pinMode(Motor1Pin2, OUTPUT);
  pinMode(Motor2Pin1, OUTPUT);
  pinMode(Motor2Pin2, OUTPUT);
  pinMode(buzzer, OUTPUT);
  FirstServo.attach(7);
  SecondServo.attach(10);
  pinMode(microSwitch, INPUT_PULLUP);
}


void loop()
{
  noTone(buzzer);
  timer += 1;
  if(timer >= 50)
  {
    float FrontSensorCm = 0.01723 * readUltrasonicDistance(FrontSensorTrig, FrontSensorEcho);
    if(FrontSensorCm != 0 && FrontSensorCm < 100)
    {
      float difference = FrontSensorCm - idealDist;
      if(difference < 0)
      {
        tone(buzzer, 1000); // Send 1KHz sound signal...
      } else {
        noTone(buzzer);
      }
    } else {
      noTone(buzzer);
    }
    timer=0;
  }
  //run a loop
  //The delay time is added for the backup buzzer
  //So when it is backing up the time it takes for this code to reach the buzzer code changes
  if (Serial.available()) {
    char command = Serial.read();
    //1111111111111Serial.println(command);
    executeCommand(command);
  }


  int switchState = digitalRead(microSwitch);
  if(winding)
  {
    SecondServo.write(180);
    FirstServo.writeMicroseconds(1000);              // tell servo to go to position in variable 'pos'
    if(switchState == LOW)
    {
      Serial.println("stopping");
      SecondServo.write(90);
      FirstServo.writeMicroseconds(1500);  
      delay(3000);
      FirstServo.writeMicroseconds(1600);  
      delay(10000);
      Serial.println("LAUNCHING");
      SecondServo.write(180);
      FirstServo.writeMicroseconds(1500);
      winding = false;
   }
  }
}




void changeMotorsState()
{
  if(OldMotorState != MotorState || OldTurnState != TurnState)
  {
    digitalWrite(Motor1Pin1, LOW);
    digitalWrite(Motor1Pin2, LOW);
    digitalWrite(Motor2Pin1, LOW);
    digitalWrite(Motor2Pin2, LOW);
    delay(15);
    OldMotorState = MotorState;
    OldTurnState = TurnState;
  }
  SetMotors(MotorState);
  MotorTurn(TurnState);
}




//Set motors to whatever the variable is
void SetMotors(int MotorS)
{
// If the car is not turning
  if(TurnState == 0)
  {
    //And the input is 0 turn off the motors
    if(MotorS == 0)
     {
        digitalWrite(Motor1Pin1, LOW);
        digitalWrite(Motor1Pin2, LOW);
        digitalWrite(Motor2Pin1, LOW);
        digitalWrite(Motor2Pin2, LOW);
     } else if (MotorS == 1)
       {
  //And the input is 1 turn on the motors going forward
          digitalWrite(Motor1Pin1, LOW);
          digitalWrite(Motor1Pin2, HIGH);
          digitalWrite(Motor2Pin1, LOW);
          digitalWrite(Motor2Pin2, HIGH);
       } else if (MotorS == -1)
       {
  //And the input is -1 turn on the motors going backwards
          digitalWrite(Motor1Pin1, HIGH);
          digitalWrite(Motor1Pin2, LOW);
          digitalWrite(Motor2Pin1, HIGH);
          digitalWrite(Motor2Pin2, LOW);
       }
  }
}


//Basically the same function as motor state but instead of moving backwards and forwards it moves right and left
void MotorTurn(int TurnS)
{
    if (TurnS == 1)
       {
          digitalWrite(Motor1Pin1, LOW); //13
          digitalWrite(Motor1Pin2, HIGH); //12
          digitalWrite(Motor2Pin1, HIGH); //11
          digitalWrite(Motor2Pin2, LOW); //10
       } else if (TurnS == -1)
       {
          digitalWrite(Motor1Pin1, HIGH); //13
          digitalWrite(Motor1Pin2, LOW); //12
          digitalWrite(Motor2Pin1, LOW); //11
          digitalWrite(Motor2Pin2, HIGH); //10
       }
}

//Function takes 2 pins one connected to sensor trigger and the other to echo
long readUltrasonicDistance(int triggerPin, int echoPin)
{
  pinMode(triggerPin, OUTPUT);  // Clear the trigger
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(8);
  // Sets the trigger pin to HIGH state for 10 microseconds
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(15);
  digitalWrite(triggerPin, LOW);
  pinMode(echoPin, INPUT);
  // Reads the echo pin, and returns the sound wave travel time in microseconds
  return pulseIn(echoPin, HIGH, 10000);
}

void executeCommand(char command) {
  switch (command) {
    case FORWARD:
      MotorState = 1;
      changeMotorsState();
      break;
    case BACKWARD:
      MotorState = -1;
      changeMotorsState();
      break;
    case LEFT:
      TurnState = 1;
      changeMotorsState();
      break;
    case RIGHT:
      TurnState = -1;
      changeMotorsState();
      // Perform action for tur ning right
      break;
    case CIRCLE:
      // Perform action for circle
      break;
    case CROSS:
      break;
    case TRIANGLE:
      winding = true;
      break;
    case SQUARE:
      break;
    case START:
      // Perform action for starting a process or operation
      break;
    case PAUSE:
      // Perform action for pausing a process or operation
      break;
    case 'O':
      MotorState = 0;
      TurnState = 0;
      changeMotorsState();
      break;
    default:
      MotorState = 0;
      TurnState = 0;
      changeMotorsState();
      break;
  }
}
