#include "point.h"

PointXY::PointXY()
{
    x = 0;
    y = 0;
}

PointXY::PointXY(int16_t Px, int16_t Py)
{
    x = Px;
    y = Py;
}

int16_t PointXY::getX()
{
    return x;
}

int16_t PointXY::getY()
{
    return y;
}

bool PointXY::setX(int16_t value)
{
    x = value;
    return true;
}

bool PointXY::setY(int16_t value)
{
    y = value;
    return true;
}
