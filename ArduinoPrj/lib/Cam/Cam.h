#ifndef Cam_H
#define Cam_H
    #include <Arduino.h>
    #include "point.h"
    #include "constant.h"

    class Cam
    {
        public:
            Cam();
            float UpdateCam(unsigned int masterVal);
            bool isPointDefOk();
            void printPoints();
            void addPoint(uint16_t x_value, uint16_t y_value);

        private:
            bool pointsDefOk;
            uint8_t nrPoints;
            PointXY points[MAX_CAM_POINTS];
            bool pointsValidation();
    };

#endif