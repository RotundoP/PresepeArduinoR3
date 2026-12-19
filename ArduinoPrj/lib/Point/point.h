#ifndef POINT_H
#define POINT_H

#include <Arduino.h>

    class PointXY
    {
        public:
            PointXY();
            PointXY(int16_t Px, int16_t Py);
            int16_t getX();
            int16_t getY();
            bool setX(int16_t value);
            bool setY(int16_t value);

        private:
            int16_t x;
            int16_t y;
    };

#endif