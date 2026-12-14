#include "dayLight.h"

// DayLight points and cam definition
PointXY dayLight_p0(0, 0.0f);
PointXY dayLight_p1(30, 30.0f);
PointXY dayLight_p2(60, 50.0f);
PointXY dayLight_p3(90, 30.0f);
PointXY dayLight_p4(120, 0.0f);
PointXY dayLight_p5(150, 0.0f);
PointXY dayLight_p6(180, 0.0f);
PointXY dayLight_p7(210, 0.0f);
PointXY dayLight_p8(240, 0.0f);

PointXY *dayLight_poly[] = {&dayLight_p0, &dayLight_p1, &dayLight_p2, &dayLight_p3, &dayLight_p4, &dayLight_p5, &dayLight_p6, &dayLight_p7, &dayLight_p8}; // Array of pointer to the class type
Cam DayLight(dayLight_poly, 9, (int)(masterCamPeriod/sampleTime));

