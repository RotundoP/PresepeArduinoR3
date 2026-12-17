#ifndef POINT_H
#define POINT_H

#include <Arduino.h>

    class PointXY
    {
        public:
            PointXY(int Px, float Py);
            int getX();
            float getY();

        private:
            int x;
            float y;
    };

#endif