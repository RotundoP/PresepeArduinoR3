#ifndef Cam_H
#define Cam_H
    #include <Arduino.h>
    #include "point.h"
    #include "constant.h"

    class Cam
    {
        public:
            Cam();
            Cam(int16_t masterPeriod);
            int16_t GetCamValue(int16_t masterVal);
            void printPoints();
            bool addPoint(int16_t x_value, int16_t y_value);
            bool clearPoints();
            void ChangePeriod(int16_t period);

        private:
            bool pointsDefOk;
            uint8_t nrPoints;
            PointXY points[MAX_CAM_POINTS];
            bool pointsValidation();
            int16_t masterPeriod;
    };

#endif