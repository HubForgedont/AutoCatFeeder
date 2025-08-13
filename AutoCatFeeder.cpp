// AutoCatFeeder.ino

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <RTClib.h>
#include "FeedScheduler.h"
#include "DisplayManager.h"
#include "FoodDispenser.h"

// Pin definitions
#define SERVO_PIN 9
#define FOOD_SENSOR_PIN 7
#define MANUAL_FEED_BTN 2
#define MENU_BTN 3
#define SELECT_BTN 4

// Global objects
RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo dispenserServo;
FeedScheduler scheduler;
DisplayManager display(&lcd);
FoodDispenser dispenser(&dispenserServo, SERVO_PIN);

// Feeding schedule (hour, minute)
int feedTimes[4][2] = {
  {7, 0},   // 7:00 AM
  {12, 0},  // 12:00 PM
  {17, 0},  // 5:00 PM
  {22, 0}   // 10:00 PM
};

bool lowFoodWarning = false;
unsigned long lastCheckTime = 0;
const unsigned long CHECK_INTERVAL = 60000; // Check every minute

void setup() {
  Serial.begin(9600);
  
  // Initialize RTC
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }
  
  if (rtc.lostPower()) {
    Serial.println("RTC lost power, setting the time!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  
  // Initialize dispenser
  dispenser.init();
  
  // Initialize buttons
  pinMode(MANUAL_FEED_BTN, INPUT_PULLUP);
  pinMode(MENU_BTN, INPUT_PULLUP);
  pinMode(SELECT_BTN, INPUT_PULLUP);
  
  // Initialize food level sensor
  pinMode(FOOD_SENSOR_PIN, INPUT);
  
  // Set up feeding schedule
  for (int i = 0; i < 4; i++) {
    scheduler.addFeedingTime(feedTimes[i][0], feedTimes[i][1]);
  }
  
  // Display welcome message
  display.showWelcomeMessage();
  delay(2000);
}

void loop() {
  DateTime now = rtc.now();
  
  // Check if it's time to feed
  if (scheduler.checkFeedingTime(now.hour(), now.minute())) {
    dispenser.dispenseFood();
    display.showFeeding();
    delay(2000);
  }
  
  // Check for manual feed button press
  if (digitalRead(MANUAL_FEED_BTN) == LOW) {
    dispenser.dispenseFood();
    display.showManualFeeding();
    delay(2000);
  }
  
  // Check food level periodically
  if (millis() - lastCheckTime > CHECK_INTERVAL) {
    checkFoodLevel();
    lastCheckTime = millis();
  }
  
  // Update display with current status
  display.updateStatus(scheduler.getNextFeedingTime(now.hour(), now.minute()), lowFoodWarning);
  
  // Check for menu button press to enter settings
  if (digitalRead(MENU_BTN) == LOW) {
    enterSettingsMenu();
  }
  
  delay(100);
}

void checkFoodLevel() {
  // IR sensor returns LOW when food is detected
  if (digitalRead(FOOD_SENSOR_PIN) == HIGH) {
    lowFoodWarning = true;
  } else {
    lowFoodWarning = false;
  }
}

void enterSettingsMenu() {
  // Simple settings menu implementation
  display.showSettingsMenu();
  delay(500);
  
  bool inMenu = true;
  int menuOption = 0;
  const int MAX_OPTION = 2;
  
  while (inMenu) {
    // Navigate menu with MENU button
    if (digitalRead(MENU_BTN) == LOW) {
      menuOption = (menuOption + 1) % MAX_OPTION;
      display.updateSettingsMenu(menuOption);
      delay(300);
    }
    
    // Select option with SELECT button
    if (digitalRead(SELECT_BTN) == LOW) {
      switch (menuOption) {
        case 0: // Adjust portion size
          adjustPortionSize();
          break;
        case 1: // Exit menu
          inMenu = false;
          break;
      }
      delay(300);
    }
    
    delay(100);
  }
  
  display.clearDisplay();
}

void adjustPortionSize() {
  int currentSize = dispenser.getPortionSize();
  display.showPortionSizeMenu(currentSize);
  delay(500);
  
  bool adjusting = true;
  
  while (adjusting) {
    // Increase with MENU button
    if (digitalRead(MENU_BTN) == LOW) {
      currentSize = min(currentSize + 1, 5);
      display.showPortionSizeMenu(currentSize);
      delay(300);
    }
    
    // Confirm with SELECT button
    if (digitalRead(SELECT_BTN) == LOW) {
      dispenser.setPortionSize(currentSize);
      adjusting = false;
      delay(300);
    }
    
    delay(100);
  }
}
