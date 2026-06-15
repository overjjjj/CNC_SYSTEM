#include "calculate.h"

#include <iostream>
#include <algorithm>

//向量内积
double Calculate::dot(Vector a,Vector b)
{
    return a.x*b.x+a.y*b.y;
}

//向量外积
double Calculate::cross(Vector a,Vector b)
{
    return abs(a.x*b.y-a.y*b.x);
}

//正交
bool Calculate::isOrthogonal(Vector a,Vector b)
{
    return a.x*b.x+a.y*b.y==0;
}
//平行
bool Calculate::isParallel(Vector a,Vector b)
{
    return a.x*b.y-a.y*b.x==0;
}

//投影
Point Calculate::project(Point a,Point b,Point c)
{
    Vector ab(b.x-a.x,b.y-a.y);
    Vector ac(c.x-a.x,c.y-a.y);
    double  r=dot(ab,ac)/ab.norm();//比例
    Vector h(ab*r);
    return Point(a.x+h.x,a.y+h.y);
}

//映象
Point Calculate::reflect(Point a,Point b,Point c)
{
    //c到ab的投影点
    Point r=project(a,b,c);
    Vector cr(r.x-c.x,r.y-c.y);
    //cr扩大二倍
    Vector cr_2=cr*2;//上面重载过*
    //向量加法
    return Point(c.x+cr_2.x,c.y+cr_2.y);
}

//两点间距离
double Calculate::getDistancePP(Point a,Point b)
{
    Point c(b.x-a.x,b.y-a.y);
    return  c.abs();
}

//点到直线距离(利用外积平行四边形)
double Calculate::getDistancePL(Point a,Point b,Point c)
{
    Vector ab(b.x-a.x,b.y-a.y);
    Vector ac(c.x-a.x,c.y-a.y);

    return cross(ab,ac)/ab.abs();
}

//点到线段距离
double Calculate::getDistancePS(Point a,Point b,Point c)
{
    //定义4个向量
    Vector ab(b.x-a.x,b.y-a.y);
    Vector ba(a.x-b.x,a.y-b.y);
    Vector ac(c.x-a.x,c.y-a.y);
    Vector bc(c.x-b.x,c.y-b.y);

    if(dot(ab,ac)<0.0) return getDistancePP(a,c);
    if(dot(ba,bc)<0.0) return getDistancePP(b,c);

    return getDistancePL(a,b,c);
}


//线段到线段的距离
double Calculate::getDistanceSS(Point a,Point b,Point c,Point d)
{
    //从4个点到2线段距离中取最小
    return std::min(std::min(getDistancePS(c,d,a),getDistancePS(c,d,b)),std::min(getDistancePS(a,b,c),getDistancePS(a,b,d)));
}

double Calculate::getDistanceSS(double x0, double y0, double x1, double y1, double x2, double y2, double x3, double y3)
{

}

//判断两条线段是否平行
bool Calculate::areParallel(QLineF line1, QLineF line2)
{
    double slope1 = (line1.p2().y() - line1.p1().y()) / (line1.p2().x() - line1.p1().x());
    double slope2 = (line2.p2().y() - line2.p1().y()) / (line2.p2().x() - line2.p1().x());
    return std::abs(slope1 - slope2) < 1e-9;
}


// 判断两条线段是否相交
bool Calculate::isIntersect(Point p1, Point p2, Point p3, Point p4)
{
    int d1 = (p4.x - p3.x) * (p1.y - p3.y) - (p4.y - p3.y) * (p1.x - p3.x);
    int d2 = (p4.x - p3.x) * (p2.y - p3.y) - (p4.y - p3.y) * (p2.x - p3.x);
    int d3 = (p2.x - p1.x) * (p3.y - p1.y) - (p2.y - p1.y) * (p3.x - p1.x);
    int d4 = (p2.x - p1.x) * (p4.y - p1.y) - (p2.y - p1.y) * (p4.x - p1.x);
    return (d1 * d2 <= 0 && d3 * d4 <= 0);
}

double Calculate::calculateDistance(std::pair<Point, Point>& segment1, std::pair<Point, Point>& segment2)
{
    // 根据需要计算两条线段的距离，可以使用欧氏距离或其他几何方法
    // 在此处，以简单示例的欧氏距离为例
    double dx = segment1.first.x - segment2.first.x;
    double dy = segment1.first.y - segment2.first.y;
    double distance = sqrt(dx * dx + dy * dy);

    return distance;
}

double Calculate::calculateDistance(QPointF p1, QPointF p2, QPointF p3, QPointF p4)
{
    // 根据需要计算两条线段的距离，可以使用欧氏距离或其他几何方法
    // 在此处，以简单示例的欧氏距离为例
    double dx = p1.x() - p2.x();
    double dy = p1.y() - p2.y();
    double distance = sqrt(dx * dx + dy * dy);

    return distance;
}

// 判断点是否在多边形内
bool Calculate::isInsidePolygon(Point point, std::vector<Point>& polygon)
{
    int count = 0;
    int size = polygon.size();
    Point p1, p2;
    p1 = polygon[0];
    for (int i = 1; i <= size; i++) {
        p2 = polygon[i % size];
        if (point.y > std::min(p1.y, p2.y)) {
            if (point.y <= std::max(p1.y, p2.y)) {
                if (point.x <= std::max(p1.x, p2.x)) {
                    if (p1.y != p2.y) {
                        double xinters = (point.y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y) + p1.x;
                        if (p1.x == p2.x || point.x <= xinters) {
                            count++;
                        }
                    }
                }
            }
        }
        p1 = p2;
    }
    return (count % 2 != 0);
}

#if 0
int main()
{
    int x0,y0,x1,y1,x2,y2,x3,y3;
    std::cin>>x0>>y0>>x1>>y1>>x2>>y2;
    Point a(x0,y0);
    Point b(x1,y1);
    std::cout<<"a,b两点间距离"<<Calculate::getDistancePP(a,b)<<std::endl;
    Point c(x2,y2);
    std::cout<<"c点到直线ab距离"<<Calculate::getDistancePL(a,b,c)<<std::endl;

    std::cout<<"c点到线段ab的距离"<<Calculate::getDistancePS(a,b,c)<<std::endl;
    std::cin>>x3>>y3;

    Point d(x3,y3);
    std::cout<<"线段ab到线段cd的距离"<<Calculate::getDistanceSS(a,b,c,d)<<std::endl;

    return 0;
}
#endif
