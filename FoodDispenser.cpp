// FoodDispenser.h
#ifndef FOOD_DISPENSER_H
#define FOOD_DISPENSER_H

#include <Servo.h>

class FoodDispenser {
public:
  FoodDispenser(Servo *servo, int pin);
  void init();
  void dispenseFood();
  void setPortionSize(int size);
  int getPortionSize();
  
private:
  Servo *_servo;
  int _servoPin;
  int _portionSize;
  const int CLOSED_POSITION = 0;
  const int OPEN_POSITION = 90;
};

#endif


// FoodDispenser.cpp
#include "FoodDispenser.h"

FoodDispenser::FoodDispenser(Servo *servo, int pin) {
  _servo = servo;
  _servoPin = pin;
  _portionSize = 3; // Default portion size
}

void FoodDispenser::init() {
  _servo->attach(_servoPin);
  _servo->write(CLOSED_POSITION);
}

void FoodDispenser::dispenseFood() {
  // Open the dispenser
  _servo->write(OPEN_POSITION);
  
  // Keep open for a duration based on portion size
  delay(_portionSize * 500);
  
  // Close the dispenser
  _servo->write(CLOSED_POSITION);
}

void FoodDispenser::setPortionSize(int size) {
  _portionSize = size;
}

int FoodDispenser::getPortionSize() {
  return _portionSize;
}
