#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h>

void classicScene(bool newSetup, uint32_t interval, uint16_t camPeriod);
void classicSceneSetup(uint32_t timerInerval, uint16_t camPeriod);
void classicAudioSceneSetup(uint32_t timerInerval, uint16_t camPeriod);
void classicAudioScene(bool newSetup, uint32_t interval, uint16_t camPeriod);
void classicAudioScene_2(bool newSetup, uint32_t interval, uint16_t camPeriod);
void stormScene(bool newSetup, uint32_t interval, uint16_t camPeriod);
void stormSceneSetup(uint32_t timerInerval, uint16_t camPeriod);
void rainScene(bool newSetup, uint32_t interval, uint16_t camPeriod);
void rainSceneSetup(uint32_t timerInerval, uint16_t camPeriod);
void increaseFade(int* value, int increaseUnit);
void masterUpdate();
void clearOldScene(void);

enum soundEffect {
  ROOSTER_1 = 1,
  DONKEY_1 = 2,
  SHEEP = 3,
  DONKEY_2 = 4,
  DOG = 5,
  HORSE_1 = 6,
  HORSE_2 = 7,
  DUCK = 8,
  COW = 9,
  FLOCK = 10, 
  RAIN = 11,
  TUNDER = 12,
  SONG_1 = 15,
  SONG_2 = 16,
}; 

enum modeScene {
    MODE_CLASSIC_SLOW = 0,
    MODE_CLASSIC_FAST = 1,
    MODE_STORM = 2,
    MODE_RAIN = 3,
    MODE_CLASSIC_AUDIO = 4,
    MODE_CLASSIC_AUDIO_2 = 5,
};

#endif