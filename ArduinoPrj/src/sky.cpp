#include "sky.h"

// Sky points and cam definition
PointXY sky_p0(0, 0.0f);
PointXY sky_p1(30, 0.0f);
PointXY sky_p2(60, 0.0f);
PointXY sky_p3(90, 0.0f);
PointXY sky_p4(120, 5.0f);
PointXY sky_p5(150, 10.0f);
PointXY sky_p6(180, 10.0f);
PointXY sky_p7(210, 5.0f);
PointXY sky_p8(240, 5.0f);

PointXY *sky_poly[] = {&sky_p0, &sky_p1, &sky_p2, &sky_p3, &sky_p4, &sky_p5, &sky_p6, &sky_p7, &sky_p8}; // Array of pointer to the class type
Cam Sky(sky_poly, 9, (int)(masterCamPeriod/sampleTime));

