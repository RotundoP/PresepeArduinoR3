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

void initCometCam() {
    Comet.addPoint(comet_p0.getX(), comet_p0.getY());
    Comet.addPoint(comet_p1.getX(), comet_p1.getY());
    Comet.addPoint(comet_p2.getX(), comet_p2.getY());
    Comet.addPoint(comet_p3.getX(), comet_p3.getY());
    Comet.addPoint(comet_p4.getX(), comet_p4.getY());
    Comet.addPoint(comet_p5.getX(), comet_p5.getY());
    Comet.addPoint(comet_p6.getX(), comet_p6.getY());
    Comet.addPoint(comet_p7.getX(), comet_p7.getY());
    Comet.addPoint(comet_p8.getX(), comet_p8.getY());
}

