#ifndef CALCULATE_H
#define CALCULLATE_H

#include <vector>
#include <QPointF>
#include <QLineF>
#include "point.h"

typedef Point Vector;

class Calculate
{
public:
    static double dot(Vector a,Vector b);
    static double cross(Vector a,Vector b);
    static bool isOrthogonal(Vector a,Vector b);
    static bool isParallel(Vector a,Vector b);
    static Point project(Point a,Point b,Point c);
    static Point reflect(Point a,Point b,Point c);
    static double getDistancePP(Point a,Point b);
    static double getDistancePL(Point a,Point b,Point c);
    static double getDistancePS(Point a,Point b,Point c);
    static double getDistanceSS(Point a,Point b,Point c,Point d);
    static double getDistanceSS(double x0, double y0, double x1, double y1,
                                double x2, double y2, double x3, double y3);
    static bool isIntersect(Point p1, Point p2, Point p3, Point p4);
    static bool isInsidePolygon(Point point, std::vector<Point>& polygon);
    static double calculateDistance(std::pair<Point, Point>& segment1, std::pair<Point, Point>& segment2);
    static double calculateDistance(QPointF p1, QPointF p2, QPointF p3, QPointF p4);
    static bool areParallel(QLineF line1, QLineF line2);
};

#endif // CALCULATE_H
