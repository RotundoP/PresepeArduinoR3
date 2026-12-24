#include <Arduino.h>
#include <Ticker.h>
#include "MasterCam.h"
#include "Cam.h"
#include "Jr6001.h"
#include "constant.h"
#include "main.h"
#include <SoftwareSerial.h>

//#define DubugMode
#ifdef DubugMode
    #include "avr8-stub.h"
    #include "app_api.h"
#endif

#define COMETSTARPWM_PIN 3     
#define SKYPWM_PIN 9   
#define DAYLIGHTPWM_PIN 6  
#define CHANGE_MODE_PIN 12

MasterCam Master(240, 1);
Ticker tickerMaster(masterUpdate, 1000.0f, 0, MILLIS);

Cam Sky(100);
Cam Comet(100);
Cam DayLight(100);

Jr6001 audioModule;
char TX_toAudioModule[10];

int incomingByte = 0; // for incoming serial data

SoftwareSerial mp3Serial(10, 11); // RX = 10 (da TX MP3), TX = 11 (verso RX MP3)

int mode;
int prevMode;
float pwmValue = 0.0;
bool newScene;

void setup() {
    #ifdef DubugMode
        debug_init();
    #else
        Serial.begin(9600);
    #endif
    
    pinMode(COMETSTARPWM_PIN, OUTPUT);
    pinMode(SKYPWM_PIN, OUTPUT);
    pinMode(DAYLIGHTPWM_PIN, OUTPUT);
    pinMode(CHANGE_MODE_PIN, INPUT);

    mp3Serial.begin(9600);

    tickerMaster.start();
    mode = 0;
    prevMode = -1;
}

void loop() {
    // send data only when you receive data:
    if (Serial.available() > 0) {
        // read the incoming byte:
        incomingByte = Serial.read();

        switch (incomingByte){
            case '0':
                mode = MODE_CLASSIC_SLOW;
                break;
            case '1':
                mode = MODE_CLASSIC_FAST;
                break;
            case '2':
                mode = MODE_STORM;
                break;
            case '3':
                mode = MODE_RAIN;
                break;
            case '4':
                mode = MODE_CLASSIC_AUDIO;
                break;
            case '5':
                mode = MODE_CLASSIC_AUDIO_2;
                break;  
            default:
                break;
        }

        // say what you got:
        //Serial.print("I received: ");
        //Serial.println(incomingByte, DEC);
    }

    if (digitalRead(CHANGE_MODE_PIN) == true){
        mode = MODE_STORM;
        //Serial.println("Storm mode activated");
    }

    if (Master.startingNewCycle){
        if (mode == MODE_STORM)
            mode = MODE_CLASSIC_SLOW;
    }    

    // Trigger if mode is changed
    if (mode != prevMode)
        newScene = true;
    else
        newScene = false;
    prevMode = mode;

    switch (mode){
        case MODE_CLASSIC_SLOW:
            classicScene(newScene, 500, 240);
            break;

        case MODE_CLASSIC_FAST:
            classicScene(newScene, 50, 240);
            break;

        case MODE_STORM:
            stormScene(newScene, 100, 100);
            break;

        case MODE_RAIN:
            rainScene(newScene, 100, 230);
            break;

        case MODE_CLASSIC_AUDIO:
            classicAudioScene(newScene, 500, 360);
            break;
        
        case MODE_CLASSIC_AUDIO_2:
            classicAudioScene_2(newScene, 500, 360);
            break;

        default:
            break;
    } 
    
    tickerMaster.update();
}

void masterUpdate()
{
    //Serial.println(Master.GetActualValue());
    Master.Update();
}

/// @brief Classic scene with 3 cams
/// @param newSetup a boolean to indicate if the scene is new and needs setup
/// @param interval interval in ms for the master ticker
/// @param camPeriod period for the cam [units]. 
void classicScene(bool newSetup, uint32_t interval, uint16_t camPeriod){
    if (newSetup){
        classicSceneSetup(interval, camPeriod);
        return;
    }
    
    pwmValue = Sky.GetCamValue(Master.GetActualValue());
    analogWrite(SKYPWM_PIN,round(pwmValue));

    pwmValue = Comet.GetCamValue(Master.GetActualValue());
    analogWrite(COMETSTARPWM_PIN,round(pwmValue));

    pwmValue = DayLight.GetCamValue(Master.GetActualValue());
    analogWrite(DAYLIGHTPWM_PIN,round(pwmValue));
}

void classicSceneSetup(uint32_t timerInterval, uint16_t camPeriod){
    tickerMaster.stop();
    tickerMaster.interval(timerInterval);
    
    Master.Reset();
    Master.ChangePeriod(camPeriod);

    // Setup the cams
    clearOldScene();

    Sky.ChangePeriod(camPeriod);
    Sky.addPoint(0, 0.0f);
    Sky.addPoint(30, 0.0f);
    Sky.addPoint(60, 0.0f);
    Sky.addPoint(90, 0.0f);
    Sky.addPoint(120, 5.0f);
    Sky.addPoint(150, 10.0f);       
    Sky.addPoint(180, 10.0f);
    Sky.addPoint(210, 5.0f);
    Sky.addPoint(240, 5.0f);

    Comet.ChangePeriod(camPeriod);
    Comet.addPoint(0, 0.0f);
    Comet.addPoint(30, 0.0f);
    Comet.addPoint(60, 0.0f);               
    Comet.addPoint(90, 0.0f);
    Comet.addPoint(120, 5.0f);
    Comet.addPoint(150, 10.0f);
    Comet.addPoint(180, 10.0f);
    Comet.addPoint(210, 5.0f);
    Comet.addPoint(240, 5.0f);

    DayLight.ChangePeriod(camPeriod);
    DayLight.addPoint(0, 0.0f);
    DayLight.addPoint(30, 30.0f);
    DayLight.addPoint(60, 50.0f);        
    DayLight.addPoint(90, 30.0f);
    DayLight.addPoint(120, 0.0f);
    DayLight.addPoint(150, 0.0f);
    DayLight.addPoint(180, 0.0f);
    DayLight.addPoint(210, 0.0f);
    DayLight.addPoint(240, 0.0f);

    audioModule.stop(TX_toAudioModule);
    mp3Serial.print(TX_toAudioModule);
    delay(500);

    tickerMaster.start();
}

void stormScene(bool newSetup, uint32_t interval, uint16_t camPeriod){
    static bool thunderPlayed = false;

    if (newSetup){
        stormSceneSetup(interval, camPeriod);
        return;
    }

    pwmValue = Sky.GetCamValue(Master.GetActualValue());
    analogWrite(SKYPWM_PIN,round(pwmValue));

    pwmValue = Comet.GetCamValue(Master.GetActualValue());
    analogWrite(COMETSTARPWM_PIN,round(pwmValue));

    pwmValue = DayLight.GetCamValue(Master.GetActualValue());
    analogWrite(DAYLIGHTPWM_PIN,round(pwmValue));
    
    if (Master.GetActualValue() == 24 && !thunderPlayed){
        audioModule.playTrack(TX_toAudioModule, TUNDER);
        mp3Serial.print(TX_toAudioModule);
        thunderPlayed = true;
    } else if (thunderPlayed && Master.GetActualValue() != 30){
        thunderPlayed = false;
    }
}


void stormSceneSetup(uint32_t timerInterval, uint16_t camPeriod){
    tickerMaster.stop();
    tickerMaster.interval(timerInterval);
    //Serial.println("Interval: " + String(timerInterval) + " ms");

    Master.Reset();
    Master.ChangePeriod(camPeriod);

    // Setup the cams
    clearOldScene();

    Sky.ChangePeriod(camPeriod);
    Sky.addPoint(0, 0.0f);
    Sky.addPoint(35, 40.0f);
    Sky.addPoint(60, 40.0f);
    Sky.addPoint(100, 0.0f);

    Comet.ChangePeriod(camPeriod);
    Comet.addPoint(0, 0.0f);
    Comet.addPoint(35, 20.0f);
    Comet.addPoint(60, 20.0f);
    Comet.addPoint(100, 0.0f);

    DayLight.ChangePeriod(camPeriod);
    DayLight.addPoint(0, 0.0f);
    DayLight.addPoint(25, 0.0f);
    DayLight.addPoint(28, 250.0f);
    DayLight.addPoint(30, 40.0f);        
    DayLight.addPoint(32, 180.0f);
    DayLight.addPoint(35, 0.0f);
    DayLight.addPoint(60, 0.0f);
    DayLight.addPoint(70, 0.0f);
    DayLight.addPoint(80, 0.0f);
    DayLight.addPoint(100, 0.0f);

    // Audio module setup
    audioModule.setVolume(TX_toAudioModule, AUDIO_MODULE_VOLUME);
    mp3Serial.print(TX_toAudioModule);
    delay(500);
    audioModule.stop(TX_toAudioModule);
    mp3Serial.print(TX_toAudioModule);
    delay(500);

    tickerMaster.start();
}

void rainScene(bool newSetup, uint32_t interval, uint16_t camPeriod){
    static bool rainPlayed = false;

    if (newSetup){
        rainSceneSetup(interval, camPeriod);
        return;
    }

    pwmValue = Sky.GetCamValue(Master.GetActualValue());
    analogWrite(SKYPWM_PIN,round(pwmValue));

    pwmValue = Comet.GetCamValue(Master.GetActualValue());
    analogWrite(COMETSTARPWM_PIN,round(pwmValue));

    pwmValue = DayLight.GetCamValue(Master.GetActualValue());
    analogWrite(DAYLIGHTPWM_PIN,round(pwmValue));

    if (Master.GetActualValue() == 2 && !rainPlayed){
        audioModule.playTrack(TX_toAudioModule, RAIN);
        mp3Serial.print(TX_toAudioModule);
        rainPlayed = true;
    } else if (rainPlayed && Master.GetActualValue() != 2){
        rainPlayed = false;
    }
}

void rainSceneSetup(uint32_t timerInterval, uint16_t camPeriod){
    tickerMaster.stop();
    tickerMaster.interval(timerInterval);

    Master.Reset();
    Master.ChangePeriod(camPeriod);

    // Setup the cams
    clearOldScene();

    Sky.ChangePeriod(camPeriod);
    Sky.addPoint(0, 0.0f);
    Sky.addPoint(35, 40.0f);
    Sky.addPoint(180, 40.0f);
    Sky.addPoint(230, 0.0f);

    Comet.ChangePeriod(camPeriod);
    Comet.addPoint(0, 0.0f);
    Comet.addPoint(35, 20.0f);
    Comet.addPoint(180, 20.0f);
    Comet.addPoint(230, 0.0f);

    DayLight.ChangePeriod(camPeriod);
    DayLight.addPoint(0, 0.0f);
    DayLight.addPoint(230, 0.0f);

    // Audio module setup
    audioModule.setVolume(TX_toAudioModule, AUDIO_MODULE_VOLUME);
    mp3Serial.print(TX_toAudioModule);
    delay(500);
    audioModule.stop(TX_toAudioModule);
    mp3Serial.print(TX_toAudioModule);
    delay(500);

    tickerMaster.start();
}

void classicAudioScene(bool newSetup, uint32_t interval, uint16_t camPeriod){
    static bool songPlayed_1 = false;
    static bool songPlayed_2 = false;

    if (newSetup){
        classicAudioSceneSetup(interval, camPeriod);
        return;
    }

    pwmValue = Sky.GetCamValue(Master.GetActualValue());
    analogWrite(SKYPWM_PIN,round(pwmValue));

    pwmValue = Comet.GetCamValue(Master.GetActualValue());
    analogWrite(COMETSTARPWM_PIN,round(pwmValue));

    pwmValue = DayLight.GetCamValue(Master.GetActualValue());
    analogWrite(DAYLIGHTPWM_PIN,round(pwmValue));

    if (Master.GetActualValue() == 2 && !songPlayed_1){
        audioModule.playTrack(TX_toAudioModule, SONG_1);
        mp3Serial.print(TX_toAudioModule);
        Serial.println(TX_toAudioModule);
        songPlayed_1 = true;
    } else if (songPlayed_1 && Master.GetActualValue() != 2){
        songPlayed_1 = false;
    }

    if (Master.GetActualValue() == 180 && !songPlayed_2){
        audioModule.playTrack(TX_toAudioModule, SONG_2);
        mp3Serial.print(TX_toAudioModule);
        Serial.println(TX_toAudioModule);
        songPlayed_2 = true;
    } else if (songPlayed_2 && Master.GetActualValue() != 180){
        songPlayed_2 = false;
    }
}

void classicAudioScene_2(bool newSetup, uint32_t interval, uint16_t camPeriod){
    static bool effectPlayed_1 = false;
    static bool effectPlayed_2 = false;
    static bool effectPlayed_3 = false;
    static bool effectPlayed_4 = false;
    static bool effectPlayed_5 = false;
    static bool effectPlayed_6 = false;


    if (newSetup){
        classicAudioSceneSetup(interval, camPeriod);
        return;
    }

    pwmValue = Sky.GetCamValue(Master.GetActualValue());
    analogWrite(SKYPWM_PIN,round(pwmValue));

    pwmValue = Comet.GetCamValue(Master.GetActualValue());
    analogWrite(COMETSTARPWM_PIN,round(pwmValue));

    pwmValue = DayLight.GetCamValue(Master.GetActualValue());
    analogWrite(DAYLIGHTPWM_PIN,round(pwmValue));

    if (Master.GetActualValue() == 2 && !effectPlayed_1){
        audioModule.playTrack(TX_toAudioModule, DONKEY_1);
        mp3Serial.print(TX_toAudioModule);
        Serial.println(TX_toAudioModule);
        effectPlayed_1 = true;
    } else if (effectPlayed_1 && Master.GetActualValue() != 2){
        effectPlayed_1 = false;
    }

    if (Master.GetActualValue() == 50 && !effectPlayed_2){
        audioModule.playTrack(TX_toAudioModule, DOG);
        mp3Serial.print(TX_toAudioModule);
        Serial.println(TX_toAudioModule);
        effectPlayed_2 = true;
    } else if (effectPlayed_2 && Master.GetActualValue() != 50){
        effectPlayed_2 = false;
    }

    if (Master.GetActualValue() == 130 && !effectPlayed_3){
        audioModule.playTrack(TX_toAudioModule, COW);
        mp3Serial.print(TX_toAudioModule);
        Serial.println(TX_toAudioModule);
        effectPlayed_3 = true;
    } else if (effectPlayed_3 && Master.GetActualValue() != 130){
        effectPlayed_3 = false;
    }

    if (Master.GetActualValue() == 200 && !effectPlayed_4){
        audioModule.playTrack(TX_toAudioModule, FLOCK);
        mp3Serial.print(TX_toAudioModule);
        Serial.println(TX_toAudioModule);
        effectPlayed_4 = true;
    } else if (effectPlayed_4 && Master.GetActualValue() != 200){
        effectPlayed_4 = false;
    }

    if (Master.GetActualValue() == 270 && !effectPlayed_5){
        audioModule.playTrack(TX_toAudioModule, HORSE_1);
        mp3Serial.print(TX_toAudioModule);
        Serial.println(TX_toAudioModule);
        effectPlayed_5 = true;
    } else if (effectPlayed_5 && Master.GetActualValue() != 270){
        effectPlayed_5 = false;
    }

    if (Master.GetActualValue() == 330 && !effectPlayed_6){
        audioModule.playTrack(TX_toAudioModule, DUCK);
        mp3Serial.print(TX_toAudioModule);
        Serial.println(TX_toAudioModule);
        effectPlayed_6 = true;
    } else if (effectPlayed_6 && Master.GetActualValue() != 330){
        effectPlayed_6 = false;
    }
}

void classicAudioSceneSetup(uint32_t timerInterval, uint16_t camPeriod){
    tickerMaster.stop();
    tickerMaster.interval(timerInterval);

    Master.Reset();
    Master.ChangePeriod(camPeriod);

    // Setup the cams
    clearOldScene();

    Sky.ChangePeriod(camPeriod);
    Sky.addPoint(0, 0.0f);
    Sky.addPoint(120, 0.0f);
    Sky.addPoint(140, 5.0f);
    Sky.addPoint(200, 10.0f);       
    Sky.addPoint(240, 10.0f);
    Sky.addPoint(300, 5.0f);
    Sky.addPoint(360, 5.0f);

    Comet.ChangePeriod(camPeriod);
    Comet.addPoint(0, 0.0f);             
    Comet.addPoint(120, 5.0f);
    Comet.addPoint(140, 5.0f);
    Comet.addPoint(200, 10.0f);
    Comet.addPoint(240, 10.0f);
    Comet.addPoint(300, 5.0f);
    Comet.addPoint(360, 5.0f);

    DayLight.ChangePeriod(camPeriod);
    DayLight.addPoint(0, 0.0f);
    DayLight.addPoint(180, 0.0f);

    // Audio module setup
    audioModule.setVolume(TX_toAudioModule, AUDIO_MODULE_VOLUME);
    mp3Serial.print(TX_toAudioModule);
    delay(500);
    audioModule.stop(TX_toAudioModule);
    mp3Serial.print(TX_toAudioModule);
    delay(500);
    tickerMaster.start();
}

void clearOldScene(void){
    Sky.clearPoints();
    analogWrite(SKYPWM_PIN,0);
    Comet.clearPoints();
    analogWrite(COMETSTARPWM_PIN,0);
    DayLight.clearPoints();
    analogWrite(DAYLIGHTPWM_PIN,0);
}