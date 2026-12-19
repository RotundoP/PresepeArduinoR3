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


void initSkyCam() {
    Sky.addPoint(sky_p0.getX(), sky_p0.getY());
    Sky.addPoint(sky_p1.getX(), sky_p1.getY());
    Sky.addPoint(sky_p2.getX(), sky_p2.getY());
    Sky.addPoint(sky_p3.getX(), sky_p3.getY());
    Sky.addPoint(sky_p4.getX(), sky_p4.getY());
    Sky.addPoint(sky_p5.getX(), sky_p5.getY());
    Sky.addPoint(sky_p6.getX(), sky_p6.getY());
    Sky.addPoint(sky_p7.getX(), sky_p7.getY());
    Sky.addPoint(sky_p8.getX(), sky_p8.getY());
}



