#include <MasterCam.h>

/// @brief MasterCam constructor
/// @param period Max number of increments before restart
/// @param incr Increment for each call
MasterCam::MasterCam(uint16_t period, uint16_t incr)
{
    camPeriod = period;
    incrsPerSample = incr;
    startingNewCycle = false;
}

void MasterCam::Update()
{
    counter = counter + incrsPerSample;

    if (counter > camPeriod){
        counter = 0;
        startingNewCycle = true;
    } else{
        startingNewCycle = false;
    }
}

void MasterCam::Reset()
{
    counter = 0;
}

uint16_t MasterCam::GetActualValue(){
    return counter;
}

void MasterCam::ChangePeriod(uint16_t period)
{
    camPeriod = period;
    Reset();
}
