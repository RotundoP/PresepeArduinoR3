#include <Arduino.h>
#include <Ticker.h>
#include "header.h"
#include "MasterCam.h"
#include "Cam.h"
#include "Jr6001.h"
#include "constant.h"
#include "sky.h"
#include "dayLight.h"
#include "comet.h"

//#define DubugMode
#ifdef DubugMode
    #include "avr8-stub.h"
    #include "app_api.h"
#endif

#define CometStarPwmPin 3     
#define SkyPwmPin 5  
#define DayLightPwmPin 6  


MasterCam Master(sampleTime, masterCamPeriod);
Ticker tickerMaster(masterUpdate, sampleTime * 1000.0f, 0, MILLIS);

Jr6001 audioModule;
char TX_toAudioModule[10];


void setup() {
    #ifdef DubugMode
        debug_init();
    #else
        Serial.begin(9600);
    #endif
    
    pinMode(CometStarPwmPin, OUTPUT);
    pinMode(SkyPwmPin, OUTPUT);
    pinMode(DayLightPwmPin, OUTPUT);

    tickerMaster.start();
}

void loop() {
    float pwmValue;
    static int trackNr = 1;
    tickerMaster.update();

    pwmValue = Sky.UpdateCam(Master.GetActualValue());
    analogWrite(SkyPwmPin,round(pwmValue));

    pwmValue = Comet.UpdateCam(Master.GetActualValue());
    analogWrite(CometStarPwmPin,round(pwmValue));

    pwmValue = DayLight.UpdateCam(Master.GetActualValue());
    analogWrite(DayLightPwmPin,round(pwmValue));
    //DayLight.printPoints();
  
    audioModule.play(TX_toAudioModule);
    Serial.print(TX_toAudioModule);
    delay(2000);
    audioModule.setVolume(TX_toAudioModule, 5);
    Serial.print(TX_toAudioModule);
    delay(2000);
    audioModule.playTrack(TX_toAudioModule, trackNr++);
    Serial.print(TX_toAudioModule);
    //Serial.println(trackNr);
    delay(2000);
}

void masterUpdate()
{
    //Serial.println(Master.actValue);
    Master.Update();
}

void storm(void){
    
}