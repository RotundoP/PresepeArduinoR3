#include <MasterCam.h>

/// @brief MasterCam constructor
/// @param period Max number of increments before restart
/// @param incr Increment for each call
MasterCam::MasterCam(unsigned int period, unsigned int incr)
{
    camPeriod = period;
    incrsPerSample = incr;
}

void MasterCam::Update()
{
    counter = counter + incrsPerSample;

    if (counter > camPeriod)
        counter = 0;

}

void MasterCam::Reset()
{
    counter = 0;
}

unsigned int MasterCam::GetActualValue(){
    return counter;
}