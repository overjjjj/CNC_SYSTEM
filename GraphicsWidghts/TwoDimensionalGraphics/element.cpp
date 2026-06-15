#include "element.h"

#include <QPen>
#include <QPainter>
#include <QtMath>
#include <algorithm>

int AbstractElement::m_status;
double AbstractElement::m_xoff;
double AbstractElement::m_yoff;

PenColorElement::PenColorElement(const QColor &color)
    :AbstractElement(PEN_COLOR),
     m_color(color)
{

}

void PenColorElement::draw(QPainter &painter, float progress, double &scale_x, double &scale_z)
{
    Q_UNUSED(progress)
    Q_UNUSED(scale_x)
    Q_UNUSED(scale_z)

    QPen pen = painter.pen();
    pen.setColor(m_color);
    painter.setPen(pen);
}

PenWidthElement::PenWidthElement(int width)
    :AbstractElement(PEN_WIDTH),
     m_width(width)
{

}

void PenWidthElement::draw(QPainter &painter, float progress, double &scale_x, double &scale_z)
{
    Q_UNUSED(progress)
    Q_UNUSED(scale_x)
    Q_UNUSED(scale_z)

    QPen pen = painter.pen();
    pen.setWidth(m_width);
    painter.setPen(pen);
}

PenStyleElement::PenStyleElement(Qt::PenStyle style)
    :AbstractElement(PEN_STYLE),
     m_style(style)
{

}

void PenStyleElement::draw(QPainter &painter, float progress, double &scale_x, double &scale_z)
{
    Q_UNUSED(progress)
    Q_UNUSED(scale_x)
    Q_UNUSED(scale_z)

    QPen pen = painter.pen();
    pen.setStyle(m_style);
    painter.setPen(pen);
}

LineElement::LineElement(const QLineF &line)
    :AbstractElement(LINE_ELEMENT),
     m_line(line)
{
    m_len = line.length();
}

void LineElement::draw(QPainter &painter, float progress, double &scale_x, double &scale_z)
{
    ///< 返回progress参数位置的点，0返回起点，1返回终点
    QLineF line = QLineF(m_line.x1() * scale_x, m_line.y1() * scale_z,
                         m_line.x2() * scale_x, m_line.y2() * scale_z);
    line.setP2(line.pointAt(progress));
    line.setLine(line.x1() + m_xoff, line.y1() + m_yoff, line.x2() + m_xoff, line.y2() + m_yoff);
    painter.drawLine(line);

#if 0
    QLineF half_line(line.p1(), line.pointAt(0.5));
    double angle = std::atan2(-half_line.dy(), half_line.dx());
    qreal arrowSize = 20;
    QPointF arrowP1 = half_line.p2() - QPointF(sin(angle + M_PI / 3) * arrowSize,
                                    cos(angle + M_PI / 3) * arrowSize);
    QPointF arrowP2 = half_line.p2() - QPointF(sin(angle + M_PI - M_PI / 3) * arrowSize,
                                    cos(angle + M_PI - M_PI / 3) * arrowSize);

    painter.drawLine(half_line.p2(), arrowP1);
    painter.drawLine(half_line.p2(), arrowP2);
#endif
}

int LineElement::length() const
{
    return m_len;
}

ArcElement::ArcElement(const QRectF &rect, double start_angle, double span_angle)
    :AbstractElement(ARC_ELEMENT),
     m_rect(rect),
     m_startAngle(start_angle),
     m_spanAngle(span_angle)
{
    m_len = std::ceil(std::abs(span_angle)*M_PI*(rect.width()/2)/180.0);
}

ArcElement::ArcElement(const QPointF &center, double radius, double start_angle, double span_angle)
    :AbstractElement(ARC_ELEMENT),
     m_center(center),
     m_radius(radius),
     m_startAngle(start_angle),
     m_spanAngle(span_angle)
{
    m_len = std::ceil(std::abs(span_angle)*M_PI*radius/180.0);
}

void ArcElement::draw(QPainter &painter, float progress, double &scale_x, double &scale_z)
{
#if 0
    painter.drawArc(m_rect, m_startAngle * 16, m_spanAngle * progress * 16);
#else
    double radius_x = m_radius * scale_x;
    double radius_z = m_radius * scale_z;
    QPointF center = QPointF(m_center.x() * scale_x, m_center.y() * scale_z);

    QRectF rect = QRectF((center.x() - radius_x) + m_xoff, (center.y() - radius_z) + m_yoff , radius_x * 2, radius_z * 2);
    painter.drawArc(rect, (m_startAngle -90) * 16, (m_spanAngle * 16));
//    QRectF rect = QRectF((center.x() - radius), -(center.y() + radius) , radius * 2, radius * 2);
//    painter.drawArc(rect, (m_startAngle * 16), (m_spanAngle * progress * 16));
#endif
}

int ArcElement::length() const
{
    return m_len;
}
