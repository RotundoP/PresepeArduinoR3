#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h>

void classicScene(bool newSetup, uint32_t interval, uint16_t camPeriod);
void classicSceneSetup(uint32_t timerInerval, uint16_t camPeriod);
void stormScene(bool newSetup, uint32_t interval, uint16_t camPeriod);
void stormSceneSetup(uint32_t timerInerval, uint16_t camPeriod);
void increaseFade(int* value, int increaseUnit);
void masterUpdate();
void clearOldScene(void);

enum soundEffect {
  ROOSTER_1 = 1,
  ROOSTER_2 = 2,
  DONKEY = 3,
  CAMEL = 4,
  DOG = 5,
  HORSE = 6,
  CHICKEN = 7,
  COW = 8,
  DUCK = 10,
  STORM = 3,
  TUNDER = 4,
}; 

enum modeScene {
    MODE_CLASSIC_SLOW = 0,
    MODE_CLASSIC_FAST = 1,
    MODE_STORM = 2,
};

#endif