#include "point.h"

PointXY::PointXY(int Px, float Py)
{
    x = Px;
    y = Py;
}

int PointXY::getX()
{
    return x;
}

float PointXY::getY()
{
    return y;
}

