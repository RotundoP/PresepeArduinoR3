#include "comet.h"

// CometStar points and cam definition
PointXY comet_p0(0, 0.0f);
PointXY comet_p1(30, 0.0f);
PointXY comet_p2(60, 0.0f);
PointXY comet_p3(90, 0.0f);
PointXY comet_p4(120, 5.0f);
PointXY comet_p5(150, 8.0f);
PointXY comet_p6(180, 8.0f);
PointXY comet_p7(210, 5.0f);
PointXY comet_p8(240, 0.0f);

PointXY *comet_poly[] = {&comet_p0, &comet_p1, &comet_p2, &comet_p3, &comet_p4, &comet_p5, &comet_p6, &comet_p7, &comet_p8}; // Array of pointer to the class type
Cam Comet(comet_poly, 9, (int)(masterCamPeriod/sampleTime));

