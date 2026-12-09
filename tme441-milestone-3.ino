/* TME 441
*  Milestone 3 - Object manipulation
*
*  This template includes example code to test your stepper and servo motors.
*  Once you are done testing, you should create your own Arduino sketch and
*  import the rest of your reusable code (motor_control.h and other *.ino files).
*
*  @author Matthew Ford
*  @version 2026
*/
#include <Stepper.h>
#include <Encoder.h>
#include <Servo.h>
#include "motor_control.h"
#include "HUSKYLENS.h"
#include "Servo.h"


HUSKYLENS cam;


volatile long targetDistance = 0;
// Global variables for the stepper motor homing function (see below)

volatile bool swPressed = false;  // Flag to indicate if the limit switch is pressed

// Initialize stepper motor with 2048 steps per revolution
// Replace In1, In2, In3, In4 with the pin numbers connected to the stepper motor driver
Stepper stm(2048, 30, 32, 31, 33);

// Initialize servo motor

Servo svm1;
Servo svm2;



int main() {
  init();
  int tolerance = 15;
  // Initialize communication interfaces
  Serial.begin(115200);  // USB serial for debugging

  /* Initialize the servo motor
  Replace PIN with the pin number connected to the servo motor control signal.
  The second and third parameters specify the minimum and maximum pulse widths
  corresponding to 0 and 180 degrees. If your servo motor does not turn far
  enough, try adjusting these values.


  
   */

  





  svm1.attach(3, 500, 2500);
  svm2.attach(2, 500, 2500);

  

  // Move servos to default starting position
  delay(1000);
  
  svm1.write(80);

  delay(1000);

  svm2.write(180);
 

  delay(1000);

 // initMotors();
 // openClaw();
 // delay(1000);
  liftUp();


  int testRangeSensor() {
  int range = rangeToTarget();
  while (range == 0 || range > 70) {   // Retry bad readings
    delay(100);
    range = rangeToTarget();
  }
  Serial.print("Range to target: ");
  Serial.print(range);
  Serial.println(" cm");
  return range;
}
  int range = testRangeSensor();

 

  liftDown();
  delay(1000);
  
  
 
  driveDistance(range+5);  
  delay(5000);



  closeClaw();
  delay(1000);

  liftUp();
  delay(1000);
 
 

  rotateDown();
  delay(1000);

  liftDown();
  delay(1000);

  openClaw();
  delay(1000);

  driveDistance(-15);

  closeClaw();
  delay(1000);

  liftDownReset();
  delay(1000);



;
}








void testRangeSensor() {
  while (true) {
    int range = rangeToTarget();
    Serial.print("Range to target: ");
    Serial.print(range);
    Serial.println(" cm");
    delay(1000);
    return range;
  }
 
}

void closeClaw() {
  // Closes the claw by moving the servo to 0 degrees
  svm2.write(90);    // Move servo to 0 degrees
  delay(3000);     // Wait for servo to finish moving
  

}


void liftUp() {
  // Rotates the claw by moving the servo 90 degrees
  stm.setSpeed(10);  // Set speed to 10 RPM
      stm.step(500);  // Rotate 1 revolution clockwise
      delay(1000);     // Wait for 1 second

}

void rotateDown() {
  // Rotates the claw by moving the servo 90 degrees
  svm1.write(0);
  delay(1000);
}


void liftDown() {
  // Rotates the claw by moving the servo 90 degrees
  stm.setSpeed(10);  // Set speed to 10 RPM
      stm.step(-275);  // Rotate 1 revolution clockwise
      delay(1000);     // Wait for 1 second

}

void openClaw() {
  // Opens the claw by moving the servo 90 degrees
  svm2.write(180);
}



void liftDownReset() {
  // Rotates the claw by moving the servo 90 degrees
  stm.setSpeed(10);  // Set speed to 10 RPM
      stm.step(-500);  // Rotate 1 revolution clockwise
      delay(1000);     // Wait for 1 second

}



/*******************************************************************************
 * Helper functions
 *******************************************************************************/

/**
 * Home a stepper motor by rotating until the limit switch is triggered,
 * then backing off slightly to release the switch and establish a known start position.
 * 
 * @param s1 The stepper motor object to home
 * @param SWITCH_PIN The pin number connected to the limit switch
 */
void findStepperHome(Stepper s1, int SWITCH_PIN) {

  s1.setSpeed(10);  // Set speed to 10 RPM

  // Initialize the limit switch
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(SWITCH_PIN), toggleSwitch, FALLING);

  while (!swPressed) {
    s1.step(5);  // Rotate by a small increment
  }

  s1.step(-10);  // Reverse a small amount to unpress the switch

  // Detach the interrupt to prevent further triggering
  detachInterrupt(digitalPinToInterrupt(SWITCH_PIN));
}

// Interrupt to toggle limit switch
void toggleSwitch() {
  swPressed = true;
}

/**
 * Measure range to target with ultrasonic sensor
 * @return Range to target in centimeters
 */
int rangeToTarget() {
  const int TRIG = 22;  // Pin connected to the ultrasonic sensor TRIG
  const int ECHO = 23;  // Pin connected to the ultrasonic sensor ECHO

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // Send trigger pulse
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(15);
  digitalWrite(TRIG, LOW);

  // Measure echo pulse
  long dt = pulseIn(ECHO, HIGH);

  return dt / 58;  // Estimate range to target
}