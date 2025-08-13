// DisplayManager.cpp
#include "DisplayManager.h"

DisplayManager::DisplayManager(LiquidCrystal_I2C *lcd) {
  _lcd = lcd;
}

void DisplayManager::showWelcomeMessage() {
  _lcd->clear();
  _lcd->setCursor(0, 0);
  _lcd->print("AutoCatFeeder");
  _lcd->setCursor(0, 1);
  _lcd->print("Initializing...");
}

void DisplayManager::showFeeding() {
  _lcd->clear();
  _lcd->setCursor(0, 0);
  _lcd->print("Feeding time!");
  _lcd->setCursor(0, 1);
  _lcd->print("Dispensing food");
}

void DisplayManager::showManualFeeding() {
  _lcd->clear();
  _lcd->setCursor(0, 0);
  _lcd->print("Manual feeding");
  _lcd->setCursor(0, 1);
  _lcd->print("Dispensing food");
}

void DisplayManager::updateStatus(int nextFeedHour, int nextFeedMinute, bool lowFood) {
  _lcd->clear();
  _lcd->setCursor(0, 0);
  _lcd->print("Next feed: ");
  
  // Format time with leading zeros
  if (nextFeedHour < 10) _lcd->print("0");
  _lcd->print(nextFeedHour);
  _lcd->print(":");
  if (nextFeedMinute < 10) _lcd->print("0");
  _lcd->print(nextFeedMinute);
  
  _lcd->setCursor(0, 1);
  if (lowFood) {
    _lcd->print("Low food warning!");
  } else {
    _lcd->print("Food level: OK");
  }
}

void DisplayManager::showSettingsMenu() {
  _lcd->clear();
  _lcd->setCursor(0, 0);
  _lcd->print("Settings Menu");
  _lcd->setCursor(0, 1);
  _lcd->print("> Portion Size");
}

void DisplayManager::updateSettingsMenu(int option) {
  _lcd->clear();
  _lcd->setCursor(0, 0);
  _lcd->print("Settings Menu");
  _lcd->setCursor(0, 1);
  
  switch (option) {
    case 0:
      _lcd->print("> Portion Size");
      break;
    case 1:
      _lcd->print("> Exit");
      break;
  }
}

void DisplayManager::showPortionSizeMenu(int size) {
  _lcd->clear();
  _lcd->setCursor(0, 0);
  _lcd->print("Portion Size:");
  _lcd->setCursor(0, 1);
  _lcd->print("> ");
  _lcd->print(size);
  _lcd->print(" units");
}

void DisplayManager::clearDisplay() {
  _lcd->clear();
}
