#include <Cam.h>
#include "constant.h"

Cam::Cam()
{
    pointsDefOk = true;
    nrPoints = 0;

  
}

float Cam::UpdateCam(unsigned int masterVal)
{
    float camValue = 0;
    float y_Pn, y_Pnn;
    int x_Pn, x_Pnn;

    if (pointsDefOk)
    {
        for (int i = 0; i < nrPoints - 1 ; i++)
        {
            x_Pn = points[i]->getX();
            y_Pn = points[i]->getY();
            x_Pnn = points[i+1]->getX();
            y_Pnn = points[i+1]->getY();

            if (masterVal >= x_Pn && masterVal <= x_Pnn)
            {
                //std::cout << "Working on segment " << i << std::endl;
                
                camValue = y_Pn + (y_Pnn - y_Pn) / (x_Pnn - x_Pn) * (masterVal - x_Pn);
            }
                
        }
    }
    else
        camValue = 0.0f;
        
    return camValue;
}

bool Cam::isPointDefOk()
{
    return pointsDefOk;
}

void Cam::printPoints()
{
    for (int i = 0; i < nrPoints ; i++)
    {
        //Serial.println(sizeof(points));
        
        Serial.print("P"); Serial.print(i); Serial.print(" ");
        Serial.print(points[i]->getX()); Serial.print(" ");
        delay(200);
        Serial.print(points[i]->getY());
        Serial.println();
        delay(200);
    }
}

void Cam::addPoint(uint16_t x_value, uint16_t y_value){
    if (nrPoints < MAX_CAM_POINTS){
        
        points[nrPoints].setX(x_value);
        points[nrPoints].setY(y_value);

        nrPoints++;
    } 

bool pointsValidation(){
    // Check points.X ascending order
    for (int i = 0; i < nrPoints - 1 ; i++)
    {
        if ((points[i])->getX() < (points[i+1])->getX())
        {
            //std::cout << "Seg. " << i << "ok" << std::endl;
            Serial.println("Class Cam verifica OK");
        }
        else
        {
            Serial.println("Class Cam Error");
            //std::cout << "Error X Points definition in Seg." << i << std::endl;
            pointsDefOk = false;
            break;
        }
    }

    // Other checks
    if (points[0]->getX() != 0 || points[nrPoints-1]->getX() != maxCamVal)
    {
        Serial.println("Class Cam Error");
        //std::cout << "Error on edge points definition" << std::endl;
        pointsDefOk = false;
    }  
}

}