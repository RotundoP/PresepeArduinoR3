#ifndef Cam_H
#define Cam_H
    #include <Arduino.h>
    #include "point.h"
    #include "constant.h"

    class Cam
    {
        public:
            Cam(PointXY **p, int nrPolyPoints, int maxCamVal);
            float UpdateCam(unsigned int masterVal);
            bool isPointDefOk();
            void printPoints();
            void addPoint(PointXY point);

        private:
            bool pointsDefOk;
            uint8_t nrPoints;
            PointXY points[MAX_CAM_POINTS];
            bool pointsValidation();
    };

#endif