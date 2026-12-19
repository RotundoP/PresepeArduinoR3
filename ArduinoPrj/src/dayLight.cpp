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


void initDayLightCam() {
    DayLight.addPoint(dayLight_p0.getX(), dayLight_p0.getY());
    DayLight.addPoint(dayLight_p1.getX(), dayLight_p1.getY());
    DayLight.addPoint(dayLight_p2.getX(), dayLight_p2.getY());
    DayLight.addPoint(dayLight_p3.getX(), dayLight_p3.getY());
    DayLight.addPoint(dayLight_p4.getX(), dayLight_p4.getY());
    DayLight.addPoint(dayLight_p5.getX(), dayLight_p5.getY());
    DayLight.addPoint(dayLight_p6.getX(), dayLight_p6.getY());
    DayLight.addPoint(dayLight_p7.getX(), dayLight_p7.getY());
    DayLight.addPoint(dayLight_p8.getX(), dayLight_p8.getY());
}