#include <Arduino.h>
#include <Ticker.h>
#include "MasterCam.h"
#include "Cam.h"
#include "Jr6001.h"
#include "constant.h"
#include "sky.h"
#include "dayLight.h"
#include "comet.h"
#include "main.h"

//#define DubugMode
#ifdef DubugMode
    #include "avr8-stub.h"
    #include "app_api.h"
#endif

#define CometStarPwmPin 3     
#define SkyPwmPin 5  
#define DayLightPwmPin 6  


MasterCam Master(240, 1);
Ticker tickerMaster(masterUpdate, 1000.0f, 0, MILLIS);

Cam Sky(100);
Cam Comet(100);
Cam DayLight(100);

Jr6001 audioModule;
char TX_toAudioModule[10];

int mode = 0;
int prevMode = 0;
float pwmValue = 0.0;
bool newScene = false;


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
    
    static int trackNr = 1;
    tickerMaster.update();

    // Trigger if mode is changed
    if (mode != prevMode)
        newScene = true;
    else
        newScene = false;

    prevMode = mode;

    switch (mode){
        case 0:
            classicScene(newScene, 500, 120);
            break;

        case 1:
            classicScene(newScene, 50, 120);
            break;
        
        default:
            break;
    } 


    //DayLight.printPoints();
  

    //audioModule.play(TX_toAudioModule);
    //Serial.print(TX_toAudioModule);
    //delay(2000);
    //audioModule.setVolume(TX_toAudioModule, 5);
    //Serial.print(TX_toAudioModule);
    //delay(2000);
    //audioModule.playTrack(TX_toAudioModule, trackNr++);
    //Serial.print(TX_toAudioModule);
    //////Serial.println(trackNr);
    //delay(2000);
}

void masterUpdate()
{
    //Serial.println(Master.GetActualValue());
    Master.Update();
}

void classicScene(bool newSetup, uint32_t interval, uint16_t camPeriod){
    if (newSetup){
        classicSceneSetup(interval);
        return;
    }
    
    pwmValue = Sky.GetCamValue(Master.GetActualValue());
    analogWrite(SkyPwmPin,round(pwmValue));

    pwmValue = Comet.GetCamValue(Master.GetActualValue());
    analogWrite(CometStarPwmPin,round(pwmValue));

    pwmValue = DayLight.GetCamValue(Master.GetActualValue());
    analogWrite(DayLightPwmPin,round(pwmValue));
}

void classicSceneSetup(uint32_t timerInerval){
    tickerMaster.interval(timerInerval);
    Master.Reset();
}

void stormScene(void){
    
}