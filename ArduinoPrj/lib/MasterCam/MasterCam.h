#ifndef MASTERCAM_H
#define MASTERCAM_H

#include <Arduino.h>

    class MasterCam
    {
        public:
            MasterCam(uint16_t period, uint16_t incr); // constructor
            void Update(void);
            void Reset(void);
            uint16_t GetActualValue(void);
            void ChangePeriod(uint16_t period);
            bool startingNewCycle;

        private:
            uint16_t maxVal;
            uint16_t samplesTot;
            uint16_t camPeriod;
            uint16_t incrsPerSample;
            uint16_t counter;
    };

#endif
