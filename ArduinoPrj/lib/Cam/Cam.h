#ifndef Cam_H
#define Cam_H
    #include <Arduino.h>
    #include "point.h"

    class Cam
    {
        public:
            Cam(PointXY **p, int nrPolyPoints, int maxCamVal);
            float UpdateCam(unsigned int masterVal);
            bool isPointDefOk();
            void printPoints();

        private:
            bool pointsDefOk;
            int nrPoints;
            PointXY **points;
    };

#endif