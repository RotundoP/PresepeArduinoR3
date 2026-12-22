#include <Cam.h>
#include "constant.h"

Cam::Cam(){
    pointsDefOk = false;

    nrPoints = 0;
    masterPeriod = 0;
  
}

Cam::Cam(int16_t masterPeriod){
    pointsDefOk = false;

    nrPoints = 0;
    this->masterPeriod = masterPeriod;
  
}

int16_t Cam::GetCamValue(int16_t masterVal){
    float camValue = 0;
    float y_Pn, y_Pnn;
    float x_Pn, x_Pnn;

    if (!(pointsDefOk))
        pointsValidation();

    if (pointsDefOk)
    {
        for (uint8_t i = 0; i < nrPoints - 1 ; i++)
        {
            
            x_Pn = (float)points[i].getX();
            y_Pn = (float)points[i].getY();
            x_Pnn = (float)points[i+1].getX();
            y_Pnn = (float)points[i+1].getY();

            if (masterVal >= points[i].getX() && masterVal <= points[i+1].getX())
            {
                //std::cout << "Working on segment " << i << std::endl;
                
                camValue = y_Pn + (y_Pnn - y_Pn) / (x_Pnn - x_Pn) * (masterVal - x_Pn);
                //Serial.print("Cam value: "); Serial.println(camValue, 2);
                break;
            }
                
        }
    }
    else
        camValue = 0.0f;
        
    return (int16_t)camValue;
}

void Cam::printPoints()
{
    for (int i = 0; i < nrPoints ; i++)
    {
        //Serial.println(sizeof(points));
        
        Serial.print("P"); Serial.print(i); Serial.print(" ");
        Serial.print(points[i].getX()); Serial.print(" ");
        Serial.print(points[i].getY());
        Serial.println();
    }
}

bool Cam::addPoint(int16_t x_value, int16_t y_value){
    //Serial.print("Adding point: "); Serial.print(x_value); Serial.print(" "); Serial.println(y_value); Serial.print("Nr points: "); Serial.println(nrPoints);
    if (nrPoints < MAX_CAM_POINTS){
        
        points[nrPoints].setX(x_value);
        points[nrPoints].setY(y_value);
        
        nrPoints++;
        return true;
    } else
        return false; 
}

bool Cam::clearPoints(){

    for (int i = 0; i < MAX_CAM_POINTS ; i++)
    {
        points[i].setX(0);
        points[i].setY(0);
    }
    nrPoints = 0;
    pointsDefOk = false;

    return true;
}

bool Cam::pointsValidation(){
    bool result = true;

    // Check points.X ascending order
    for (int i = 0; i < nrPoints - 1 ; i++)
    {
        if (points[i].getX() > points[i+1].getX())
        {
            Serial.println("Class Cam Error 1");
            result = false;
            break;
        }
    }

    // Other checks
    //Serial.print("Master period: "); Serial.println(masterPeriod); Serial.print("First point: "); Serial.println(points[0].getX()); Serial.print("Last point: "); Serial.println(points[nrPoints-1].getX());
    if (points[0].getX() < 0 || points[nrPoints-1].getX() > masterPeriod)
    {
        Serial.println("Class Cam Error 2");
        //std::cout << "Error on edge points definition" << std::endl;
        result = false;
    }  

    pointsDefOk = result;
    return result;


}

void Cam::ChangePeriod(int16_t period)
{
    masterPeriod = period;
}