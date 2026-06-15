#include "drawarea.h"

#include <QPen>
#include <QPainter>
#include <QPainterPath>
#include <QTimer>
#include <QWheelEvent>
#include <QtMath>
#include <QDebug>
#include <cmath>
#include "calculate.h"
#include "GraphicsWidghts/TwoDimensionalGraphics/element.h"
#include "mainwindow.h"

int DrawArea::WIDTH;
int DrawArea::HEIGHT;

///< 定义常量Π*
const double PI = 3.141592653589793;


DrawArea::DrawArea(QWidget *parent)
    :QWidget(parent)
{
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &DrawArea::timeoutSlot);

    m_toolColorMap.clear();
    //! 每把刀具轨迹用不同颜色显示，从配置文件读取不同编号刀具对应颜色，默认轨迹颜色为蓝色
    QSettings settings("./system/OffestConfig.ini", QSettings::IniFormat);
    settings.setIniCodec("utf-8");
    settings.beginGroup("cut_tool_config");
    int tool_size = settings.value("table_number").toInt();
    settings.endGroup();

    for (int i = 0; i < tool_size; ++ i)
    {
        settings.beginGroup(QString("cutterhead_%1").arg(i));
        QString color = settings.value("color").toString();
        settings.endGroup();

        if (color.isEmpty())
            color = "#0000ff";

        m_toolColorMap[i] = QColor(color);
    }

    m_toolColorMap[-1] = QColor(QString("#0000ff"));
}

DrawArea::~DrawArea()
{
    qDeleteAll(m_vector);
    m_vector.clear();
}

void DrawArea::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPen pen;
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setBrush(Qt::NoBrush);

    painter.resetTransform();
    painter.translate((width() / 2), (height() / 2));
    painter.rotate(-90);

    drawAxis(painter, pen);

    if (!m_showElement)
        return;

    if (m_fakeFlag)
    {
        //! 虚轴空跑后采集的预处理轨迹坐标
        QPainterPath fake_path;

        if (!m_fakeVector.isEmpty())
            fake_path.moveTo(m_fakeVector[0].x() * m_scaleX - m_offsetPos.y(), m_fakeVector[0].y() * m_scaleZ + m_offsetPos.x());
        for (int i = 0; i < m_fakeVector.size(); ++ i)
            fake_path.lineTo(m_fakeVector[i].x() * m_scaleX - m_offsetPos.y(), m_fakeVector[i].y() * m_scaleZ + m_offsetPos.x());

        painter.setPen(QPen(QColor(Qt::green)));
        painter.drawPath(fake_path);
    }
    else
    {
        //! 解析G代码计算后获得的预处理轨迹坐标
        if (m_type == DRAW_BY_LENGTH)
            drawByLength(painter);
        else if (m_type == DRAW_BY_SIZE)
            drawBySize(painter);
        else if (m_type == DRAW_NO_ANIMATION)
            drawNoAnimation(painter);
    }

    if (m_pathVector.isEmpty())
        return;

    if (m_drawStatus == DRAW_ING)
    {
        //! 加工时，要使当前坐标位置在画布中显示
        if ((m_curPos.x() * m_scaleX - m_offsetPos.y()) > (height() / 2))
            m_offsetPos.ry() = (m_curPos.x() * m_scaleX) - (height() / 2 - 50);
        if ((m_curPos.x() * m_scaleX - m_offsetPos.y()) < (-height() / 2))
            m_offsetPos.ry() = (m_curPos.x() * m_scaleX) - (-height() / 2 + 50);
        if ((m_curPos.y() * m_scaleZ + m_offsetPos.x()) > (width() / 2))
            m_offsetPos.rx() = (width() / 2 - 50) - (m_curPos.y() * m_scaleZ);
        if ((m_curPos.y() * m_scaleZ + m_offsetPos.x()) < (-width() / 2))
            m_offsetPos.rx() = (-width() / 2 + 50) - (m_curPos.y() * m_scaleZ);
    }

    QPainterPath path;

    for (int i = 0; i < m_pathInfoVector.size(); ++ i)
    {

        path.clear();

        int start_pos = 0;
        if (i != 0)
            start_pos = std::max(m_pathInfoVector[i - 1].number - 1, 0);

        path.moveTo(m_pathVector[start_pos].x() * m_scaleX - m_offsetPos.y(), m_pathVector[start_pos].y() * m_scaleZ + m_offsetPos.x());

        for (int j = start_pos; j < m_pathInfoVector[i].number && m_pathVector.size() > j; ++ j)
            path.lineTo(m_pathVector[j].x() * m_scaleX - m_offsetPos.y(), m_pathVector[j].y() * m_scaleZ + m_offsetPos.x());

        painter.setPen(QPen(m_toolColorMap[m_pathInfoVector[i].id]));
        painter.drawPath(path);
    }

    if ((m_lastPLCStatus == 1) || (m_lastPLCStatus == 4) || (m_drawStatus == DRAW_ING))
        drawTool(painter);
}

void DrawArea::drawAxis(QPainter &painter, QPen &pen)
{
    pen.setColor(Qt::darkGray);
    pen.setStyle(Qt::SolidLine);
    pen.setCapStyle(Qt::SquareCap);
    pen.setJoinStyle(Qt::RoundJoin);
    pen.setWidth(0);    ///< 设置为0，画笔宽度始终为1像素，不会随画面缩放而变化
    painter.setPen(pen);

    painter.drawLine(QPointF(0, -width() / 2), QPointF(0, width() / 2));
    painter.drawLine(QPointF(-height() / 2, 0), QPointF(height() / 2, 0));
    painter.drawText(QPointF((height() / 2) - 10, 0), "X");
    painter.drawText(QPointF(0, width() / 2), "Z");
}

void DrawArea::drawTool(QPainter &painter)
{
    //! 设置填充色
    painter.setBrush(m_toolColorMap[m_curToolID]);
    painter.setPen(QPen(m_toolColorMap[m_curToolID]));

#if 0
    //! 横着显示刀具
    painter.drawRect((m_curPos.x() * m_scaleX - m_offsetPos.y()) - 10, (m_curPos.y() * m_scaleZ + m_offsetPos.x()) - 120, 20, 100);

    QPainterPath path;
    path.moveTo(m_curPos.x() * m_scaleX - m_offsetPos.y(), m_curPos.y() * m_scaleZ + m_offsetPos.x());
    path.lineTo(m_curPos.x() * m_scaleX - m_offsetPos.y() - 10, m_curPos.y() * m_scaleZ + m_offsetPos.x() - 20);
    path.lineTo(m_curPos.x() * m_scaleX - m_offsetPos.y() + 10, m_curPos.y() * m_scaleZ + m_offsetPos.x() - 20);
    path.lineTo(m_curPos.x() * m_scaleX - m_offsetPos.y(), m_curPos.y() * m_scaleZ + m_offsetPos.x());
#else
    //! 竖着显示刀具
    painter.drawRect((m_curPos.x() * m_scaleX - m_offsetPos.y()) + 4, (m_curPos.y() * m_scaleZ + m_offsetPos.x()) - 2, 20, 4);

    QPainterPath path;
    path.moveTo(m_curPos.x() * m_scaleX - m_offsetPos.y(), m_curPos.y() * m_scaleZ + m_offsetPos.x());
    path.lineTo(m_curPos.x() * m_scaleX - m_offsetPos.y() + 4, m_curPos.y() * m_scaleZ + m_offsetPos.x() - 2);
    path.lineTo(m_curPos.x() * m_scaleX - m_offsetPos.y() + 4, m_curPos.y() * m_scaleZ + m_offsetPos.x() + 2);
    path.lineTo(m_curPos.x() * m_scaleX - m_offsetPos.y(), m_curPos.y() * m_scaleZ + m_offsetPos.x());
#endif
    painter.drawPath(path);
}

void DrawArea::drawByLength(QPainter &painter)
{
    if (m_drawLength < 0)
        return;

    qint64 tmp_progress = 0;
    int count = 0;
    for (count = 0; count < m_vector.count() && tmp_progress <= m_drawLength; ++ count)
    {
        double len = m_drawLength - tmp_progress;
        AbstractElement *elem = m_vector.at(count);
        elem->setCanvasSize(width(), height());
        elem->setDrawStatus((m_drawEnd || m_drawStatus == DRAW_END) ? 0 : 1);
        ///< 坐标系逆时针旋转90°，需将x、y交换，且对y做取负值处理
        elem->setDrawOffset(-m_offsetPos.y(), m_offsetPos.x());
        elem->draw(painter, len > elem->length() ? 1 : len / elem->length(), m_scaleX, m_scaleZ);

        if (len < elem->length())
            break;
        tmp_progress += elem->length();
    }

    m_drawEnd = bool((count >= m_vector.count()) && (tmp_progress >= m_length));
}

void DrawArea::drawBySize(QPainter &painter)
{
    if (m_drawSize <= 0)
        return;

    int size = 0;
    int count = 0;
    for (count = 0; count < m_vector.size(); ++ count)
    {
        AbstractElement *elem = m_vector.at(count);
        elem->draw(painter, 1, m_scaleX, m_scaleZ);

        if (elem->type() == LINE_ELEMENT || elem->type() == ARC_ELEMENT)
            size += 1;
        if (size >= m_drawSize)
            break;
    }

    m_drawEnd = bool(size >= m_size);
}

void DrawArea::drawNoAnimation(QPainter &painter)
{
    for (int count = 0; count < m_vector.size(); ++ count)
    {
        AbstractElement *elem = m_vector.at(count);
        elem->setCanvasSize(width(), height());
        elem->setDrawStatus(0);
        ///< 坐标系逆时针旋转90°，需将x、y交换，且对y做取负值处理
        elem->setDrawOffset(-m_offsetPos.y(), m_offsetPos.x());
        elem->draw(painter, 1, m_scaleX, m_scaleZ);
    }
}

void DrawArea::receiveGCodePosList(QList<GCodePos> list)
{
    m_fakeFlag = false;

    m_length = 0;
    m_vector.clear();
    m_signedMinX = 0.0;
    m_signedMaxX = 0.0;
    m_signedMinZ = 0.0;
    m_signedMaxZ = 0.0;

    m_pathVector.clear();
    m_pathInfoVector.clear();
    m_showElement = true;
    m_scale = 1.0;
    m_testList.clear();
    m_curToolID = -1;

    ///< 轨迹图太小，放大K倍
    int k = 1;
    for (int i = 0; i < list.size(); ++ i)
    {
        GCodePos info = list.at(i);

        ///< 设置快速移动和直线加工使用的画笔颜色和样式
        if ((i == 0 && info.GFlag) || ((i != 0) && !(list.at(i - 1).GFlag) && list.at(i).GFlag))
        {
            penColor(Qt::red);
            penStyle(Qt::DashLine);
        }
        else if ((i == 0 && !info.GFlag) || ((i != 0) && list.at(i - 1).GFlag && !(list.at(i).GFlag)))
        {
            penColor(Qt::green);
            penStyle(Qt::SolidLine);
        }

        if (info.type == LINE_ELEMENT)
        {
            line(QLineF(info.m_Pos_Line.Pos_X_St*k, info.m_Pos_Line.Pos_Z_St*k,
                        info.m_Pos_Line.Pos_X_En*k, info.m_Pos_Line.Pos_Z_En*k));

            //! 快读移动直线和加工直线都需在画布显示
//            if (!info.GFlag) {
                m_signedMinX = std::min(info.m_Pos_Line.Pos_X_St, m_signedMinX);
                m_signedMinX = std::min(info.m_Pos_Line.Pos_X_En, m_signedMinX);
                m_signedMinZ = std::min(info.m_Pos_Line.Pos_Z_St, m_signedMinZ);
                m_signedMinZ = std::min(info.m_Pos_Line.Pos_Z_En, m_signedMinZ);

                m_signedMaxX = std::max(info.m_Pos_Line.Pos_X_St, m_signedMaxX);
                m_signedMaxX = std::max(info.m_Pos_Line.Pos_X_En, m_signedMaxX);
                m_signedMaxZ = std::max(info.m_Pos_Line.Pos_Z_St, m_signedMaxZ);
                m_signedMaxZ = std::max(info.m_Pos_Line.Pos_Z_En, m_signedMaxZ);
//            }
        }
        else if (info.type == ARC_ELEMENT)
        {
            //! 通过计算圆弧的外接矩形来计算圆弧的最大x、z值和最小x、z值
            QRectF rect = getBoundingRectangle(info.m_Pos_ARC.Ang_St, info.m_Pos_ARC.Ang_En,
                                               QPointF(info.m_Pos_ARC.Pos_X_St, info.m_Pos_ARC.Pos_Z_St),
                                               QPointF(info.m_Pos_ARC.Pos_X_En, info.m_Pos_ARC.Pos_Z_En),
                                               QPointF(info.m_Pos_ARC.Pos_X_Ce, info.m_Pos_ARC.Pos_Z_Ce),
                                               info.m_Pos_ARC.R);

            m_signedMinX = std::min(m_signedMinX, rect.left());
            m_signedMinZ = std::min(m_signedMinZ, rect.top());
            m_signedMaxX = std::max(m_signedMaxX, rect.right());
            m_signedMaxZ = std::max(m_signedMaxZ, rect.bottom());

            //! 传入弧度，需将弧度转为角度， 公式=arc*(180/Π)
            info.m_Pos_ARC.R *= k;
            arc(QPointF(info.m_Pos_ARC.Pos_X_Ce*k, info.m_Pos_ARC.Pos_Z_Ce*k), info.m_Pos_ARC.R,
                info.m_Pos_ARC.Ang_St * (180.0 / PI),
                (info.m_Pos_ARC.Ang_En - info.m_Pos_ARC.Ang_St) * (180.0 / PI));
        }
    }


    if ((m_signedMaxX - m_signedMinX == 0.0) || (m_signedMaxZ - m_signedMinZ == 0.0))
    {
        m_scaleX = m_scaleZ = 1;
    }
    else
    {
        m_scaleX = (height() * 0.8) / (m_signedMaxX - m_signedMinX);
        m_scaleZ = (width() * 0.8) / (m_signedMaxZ - m_signedMinZ);
        (m_scaleX < m_scaleZ) ? m_scaleZ = m_scaleX : m_scaleX = m_scaleZ;
    }

    m_offsetPos.ry() = (m_signedMaxX * m_scaleX) - (((m_signedMaxX - m_signedMinX) * m_scaleX) / 2);
    m_offsetPos.rx() = (((m_signedMinZ - m_signedMaxZ) * m_scaleZ ) / 2) - (m_signedMinZ * m_scaleZ);

    m_size = list.size();
}

int DrawArea::quadrant(double point_x, double point_z, double center_x, double center_z)
{
    if (point_x >= center_x && point_z > center_z) {
    //! 第一象限
        return 1;
    } else if (point_x> center_x && point_z <= center_z) {
    //! 第一象限
        return 2;
    } else if (point_x <= center_x && point_z < center_z) {
    //! 第三象限
        return 3;
    } else if (point_x < center_x && point_z >= center_z) {
    //! 第四象限
        return 4;
    }
}

void DrawArea::loadVector()
{
    startDraw();
}

void DrawArea::startTimer(int msec)
{
    m_timer->setInterval(msec);
    m_timer->start();
    m_scaleNum = 0;
    m_count = 0;
    m_drawStatus = DRAW_ING;

    m_pathVector.clear();
}

void DrawArea::timeoutSlot()
{
//    if (m_type == DRAW_BY_LENGTH)
//        m_drawLength += 1;
//    else if (m_type == DRAW_BY_SIZE)
//        m_drawSize += 1;

//    update();


//    if (m_drawEnd)
//        m_timer->stop();
    if (m_count < m_vector.size()) {
        AbstractElement *elem = m_vector.at(m_count);
        if (elem->type() == LINE_ELEMENT) {
            LineElement *ele=dynamic_cast<LineElement *>(elem);
            setPoint(ele->m_line.x2(), ele->m_line.y2());
        }
        m_count ++;
    } else {
        m_count = 0;
        m_timer->stop();
        m_drawStatus = DRAW_END;

        m_scale = 1.0;
        if ((m_signedMaxX - m_signedMinX == 0.0) || (m_signedMaxZ - m_signedMinZ == 0.0)) {
            m_scaleX = m_scaleZ = 1;
        } else {
            m_scaleX = (height() * 0.8) / (m_signedMaxX - m_signedMinX);
            m_scaleZ = (width() * 0.8) / (m_signedMaxZ - m_signedMinZ);
            (m_scaleX < m_scaleZ) ? m_scaleZ = m_scaleX : m_scaleX = m_scaleZ;
        }

        m_offsetPos.ry() = (m_signedMaxX * m_scaleX) - (((m_signedMaxX - m_signedMinX) * m_scaleX) / 2);
        m_offsetPos.rx() = (((m_signedMinZ - m_signedMaxZ) * m_scaleZ ) / 2) - (m_signedMinZ * m_scaleZ);
    }

    update();
}

void DrawArea::startDraw()
{
    m_drawSize = 0;
    m_drawLength = 0;
    m_drawEnd = false;
    m_showElement = true;

    m_count = 0;

    if (m_type == DRAW_BY_LENGTH || m_type == DRAW_BY_SIZE) {
        m_drawStatus = DRAW_ING;
        m_timer->start(m_interval);
    }

    //! 还原重新计算缩放大小和偏移位置
    if ((m_signedMaxX - m_signedMinX == 0.0) || (m_signedMaxZ - m_signedMinZ == 0.0)) {
        m_scaleX = m_scaleZ = 1;
    } else {
        m_scaleX = (height() * 0.8) / (m_signedMaxX - m_signedMinX);
        m_scaleZ = (width() * 0.8) / (m_signedMaxZ - m_signedMinZ);
        (m_scaleX < m_scaleZ) ? m_scaleZ = m_scaleX : m_scaleX = m_scaleZ;
    }

    m_offsetPos.ry() = (m_signedMaxX * m_scaleX) - (((m_signedMaxX - m_signedMinX) * m_scaleX) / 2);
    m_offsetPos.rx() = (((m_signedMinZ - m_signedMaxZ) * m_scaleZ ) / 2) - (m_signedMinZ * m_scaleZ);

    update();
}

void DrawArea::endDraw()
{

}

void DrawArea::penColor(const QColor &color)
{
    PenColorElement *elem = new PenColorElement(color);
    m_vector.push_back(elem);
}

void DrawArea::penWidth(int width)
{
    PenWidthElement *elem = new PenWidthElement(width);
    m_vector.push_back(elem);
}

void DrawArea::penStyle(Qt::PenStyle style)
{
    PenStyleElement *elem = new PenStyleElement(style);
    m_vector.push_back(elem);
}

void DrawArea::line(const QLineF &line)
{
    LineElement *elem = new LineElement(QLineF(QPointF(line.x1(), line.y1()),
                                               QPointF(line.x2(), line.y2())));
    m_vector.push_back(elem);
    m_length += elem->length();
}

void DrawArea::arc(const QPointF &center, double radius, double start_angle, double span_angle)
{
#if 0
    ///< 将y轴坐标沿x轴反转
    QRectF rect = QRectF((center.x() - radius), -(center.y() + radius),
                         radius * 2, radius * 2);
    ArcElement *elem = new ArcElement(rect, start_angle, span_angle);
#else
    ArcElement *elem = new ArcElement(center, radius, start_angle, span_angle);
#endif
    m_vector.push_back(elem);
    m_length += elem->length();
}

void DrawArea::clean()
{
    m_showElement = false;
//    m_scale = 1;
    m_offsetPos = QPointF(0, 0);
}

///< 重写鼠标滚轮事件，用于放大缩小加工轨迹
void DrawArea::wheelEvent(QWheelEvent *event)
{
    if (event->angleDelta().y() > 0) {
//        m_scale += 0.2;
        m_scaleX += 0.2;
        m_scaleZ += 0.2;
        update();
    } else {
//        if ((m_scale - 0.2) < 0.2)
//            return;

        if (m_scaleX < 0.4 || m_scaleZ < 0.4)
            return;

//        m_scale -= 0.2;
        m_scaleX -= 0.2;
        m_scaleZ -= 0.2;
        update();
    }

    //! 如果绘图中移动鼠标，则不再自动调整轨迹图大小
    //m_drawStatus = DRAW_END;
}

///< 重写鼠标按钮按下事件和鼠标移动事件，用于移动查看加工轨迹
void DrawArea::mousePressEvent(QMouseEvent *event)
{
    if (event->buttons() == Qt::LeftButton) {
        m_mousePos = event->pos() - m_offsetPos;
    } else if (event->buttons() == Qt::RightButton) {
        m_mousePos = QPointF(0, 0);
        m_offsetPos = QPointF(0, 0);

        m_scaleX = 1.0; 
        m_scaleZ = 1.0;
    }

    //m_drawStatus = DRAW_END;
    update();
}

void DrawArea::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() == Qt::LeftButton) {
        m_offsetPos = event->pos() - m_mousePos;
        update();
    }
}

void DrawArea::keyPressEvent(QKeyEvent *event)
{
    //qDebug()<<event->key();
}

void DrawArea::setPoint(double x, double z)
{
    m_curPos.setX(x);
    m_curPos.setY(z);

    if (m_curToolID != MainWindow::m_nCutterNumberNow)
    {
        m_isCropPoint = false;
        m_pathVector.append(m_curPos);
        m_curToolID = MainWindow::m_nCutterNumberNow;

        PathInfo info;
        info.id = m_curToolID;
        info.number = m_pathVector.size();

        repaint();

        return;
    }

    if (!m_isCropPoint)
    {
        m_isCropPoint = true;
    }
    else
    {
        if (m_pathVector.size() > 1)
        {
            int size = m_pathVector.size();
            QLineF line1(m_pathVector[size - 2], m_pathVector[size - 1]);
            QLineF line2(m_pathVector[size - 1], QPointF(x, z));

            if (line1.angle() == line2.angle())
            {
                m_pathVector.removeLast();
            }
        }
    }

    m_pathVector.append(m_curPos);

    if (m_pathInfoVector.size() == 0)
    {
        PathInfo info;
        info.id = m_curToolID;
        info.number = m_pathVector.size();
        m_pathInfoVector.append(info);
    }

    m_pathInfoVector.last().number = m_pathVector.size();

    repaint();

    //WriteTempFile(x,z);
}

double DrawArea::lineLength(double x1, double z1, double x2, double z2)
{
    double dx = x2 - x1;
    double dy = z2 - z1;
    return sqrt(dx*dx + dy*dy);
}

void DrawArea::setOffsetX(double x)
{
    m_offsetPos.ry() += x;
    update();
}

void DrawArea::setOffsetZ(double z)
{
    m_offsetPos.rx() += z;
    update();
}

void DrawArea::setScaleX(double x)
{
    if (m_scaleX + x < 0)
        return;

    m_scaleX += x;

//    m_offsetPos.ry() = /*(height() / 2) - */(m_signedMaxX * m_scaleX) - (height() / 2 - 50);
//    m_offsetPos.rx() = (-width() / 2 + 50) - (m_signedMinZ * m_scaleZ);

    update();
}

void DrawArea::setScaleZ(double z)
{
    if (m_scaleZ + z < 0)
        return;

    m_scaleZ += z;
    update();
}

void DrawArea::restore()
{
    m_showElement = true;

    m_scale = 1.0;
    if ((m_signedMaxX - m_signedMinX == 0.0) || (m_signedMaxZ - m_signedMinZ == 0.0)) {
        m_scaleX = m_scaleZ = 1;
    } else {
        m_scaleX = (height() * 0.8) / (m_signedMaxX - m_signedMinX);
        m_scaleZ = (width() * 0.8) / (m_signedMaxZ - m_signedMinZ);
        (m_scaleX < m_scaleZ) ? m_scaleZ = m_scaleX : m_scaleX = m_scaleZ;
    }

    m_offsetPos.ry() = (m_signedMaxX * m_scaleX) - (((m_signedMaxX - m_signedMinX) * m_scaleX) / 2);
    m_offsetPos.rx() = (((m_signedMinZ - m_signedMaxZ) * m_scaleZ ) / 2) - (m_signedMinZ * m_scaleZ);

    update();
}

void DrawArea::setPLCStatus(int status)
{
    if (status != m_lastPLCStatus) {
        m_lastPLCStatus = status;

        //! 重新下载，清除之前的轨迹
        if (status == 1) {

            m_curToolID = -1;
            m_pathVector.clear();
            m_pathInfoVector.clear();

            m_drawStatus = DRAW_ING;


        } else if (status == 4) {
            m_drawStatus = DRAW_ING;
        //! 下载结束，需要重新设置缩放比例和偏移大小
        } else if (status == 0) {
            m_drawStatus = DRAW_END;

//            for (int i = 0; i < m_pathVector.size(); ++ i) {
//                QPointF point = m_pathVector[i];
//                m_signedMinX = (point.x() < m_signedMinX) ? point.x() : m_signedMinX;
//                m_signedMinZ = (point.y() < m_signedMinZ) ? point.y() : m_signedMinZ;

//                m_signedMaxX = (point.x() > m_signedMaxX) ? point.x() : m_signedMaxX;
//                m_signedMaxZ = (point.y() > m_signedMaxZ) ? point.y() : m_signedMaxZ;
//            }

            m_scale = 1.0;
            if ((m_signedMaxX - m_signedMinX == 0.0) || (m_signedMaxZ - m_signedMinZ == 0.0)) {
                m_scaleX = m_scaleZ = 1;
            } else {
                m_scaleX = (height() * 0.8) / (m_signedMaxX - m_signedMinX);
                m_scaleZ = (width() * 0.8) / (m_signedMaxZ - m_signedMinZ);
                (m_scaleX < m_scaleZ) ? m_scaleZ = m_scaleX : m_scaleX = m_scaleZ;
            }

            m_offsetPos.ry() = (m_signedMaxX * m_scaleX) - (((m_signedMaxX - m_signedMinX) * m_scaleX) / 2);
            m_offsetPos.rx() = (((m_signedMinZ - m_signedMaxZ) * m_scaleZ ) / 2) - (m_signedMinZ * m_scaleZ);

        }

        update();
    }
}

void DrawArea::setScale(double scale)
{
    if ((m_scale + scale <= 0) || (m_scale + scale <= 5.55112e-17))
        return;

    m_scale += scale;

    m_scaleX = (m_scaleX / (m_scale - scale)) * m_scale;
    m_scaleZ = (m_scaleZ / (m_scale - scale)) * m_scale;

    m_offsetPos = (m_offsetPos / (m_scale - scale)) * m_scale;

    update();
}

//! 控件只有在显示后才能通过width()和height()获取真实的大小
//! 因此需要在控件大小变化时重新计算轨迹图的缩放系数
void DrawArea::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event);


    if ((WIDTH != width()) || (HEIGHT != height())) {
        WIDTH = width();
        HEIGHT = height();

        m_scale = 1.0;
        if ((m_signedMaxX - m_signedMinX == 0.0) || (m_signedMaxZ - m_signedMinZ == 0.0)) {
            m_scaleX = m_scaleZ = 1;
        } else {
            m_scaleX = (height() * 0.8) / (m_signedMaxX - m_signedMinX);
            m_scaleZ = (width() * 0.8) / (m_signedMaxZ - m_signedMinZ);
            (m_scaleX < m_scaleZ) ? m_scaleZ = m_scaleX : m_scaleX = m_scaleZ;
        }

        m_offsetPos.ry() = (m_signedMaxX * m_scaleX) - (((m_signedMaxX - m_signedMinX) * m_scaleX) / 2);
        m_offsetPos.rx() = (((m_signedMinZ - m_signedMaxZ) * m_scaleZ ) / 2) - (m_signedMinZ * m_scaleZ);
    }
}

QRectF DrawArea::getBoundingRectangle(double start_angle, double end_angle, QPointF start_pos, QPointF end_pos, QPointF center, double r)
{
#if 1
    //! 生成「正常值」列表lstResult和「例外值」列表lstExcept 上、左、下、右
    double result[4] = {std::max(start_pos.x(), end_pos.x()), std::min(start_pos.y(), end_pos.y()),
                        std::min(start_pos.x(), end_pos.x()), std::max(start_pos.y(), end_pos.y())};
    double except[4] = {center.x() + r, center.y() - r, center.x() - r, center.y() + r};

//    start_angle = start_angle * (180.0 / PI);
//    end_angle = end_angle * (180.0 / PI);
    double span_angle = end_angle - start_angle;

    //! 计算起始点、终止点分别在哪个象限
    int con_A = int(std::fmod(start_angle, 2 * PI) / (PI / 2)) + 1;
    int con_B = int(std::fmod(end_angle, 2 * PI) / (PI / 2)) + 1;

    if (span_angle < 0) {
        int tmp = con_A;
        con_A = con_B;
        con_B = tmp;
    }

    int diff = 0;
    for (int i = con_A; i != con_B;) {
        if (i >= 4)
            i = 1;
        else
            i += 1;
        diff += 1;
    }

    if (diff == 0 &&  span_angle > PI)
        diff = 4;

    for (int i = 0; i < diff; ++ i) {
        int index = ((con_A + i) % 4) - 1;
        if (index < 0)
            result[index + 4] = except[index + 4];
        else
            result[index] = except[index];
    }

    return QRectF(QPointF(result[2], result[1]), QPointF(result[0], result[3]));
#else
    double span_angle = end_angle - start_angle;
    if (span_angle > 0) {
        //情况一：StartAngle在第一象限时，分为4种情况分类讨论
         if (start_angle >= 0 && start_angle <= 90)
         {
             //1.结束角在第二象限，我们在添加起始点，结束点的基础上，再添加最上面的点即可
             if (end_angle < 180 && end_angle >= 90)
             {
                 //上
                 corners.Add(new PointF((float)Center.X, (float)(Center.Y + Radius)));
             }
             //2.结束角在第三象限，再添加上和左即可
             else if (end_angle < 270 && end_angle >= 180)
             {
                 //上,左
                 corners.Add(new PointF((float)Center.X, (float)(Center.Y + Radius)));
                 corners.Add(new PointF((float)(Center.X - Radius), (float)Center.Y));
             }
             //3.结束角在第四象限，再添加上，左，下即可
             else if (end_angle < 360 && end_angle >= 270)
             {
                 //上,左,下
                 corners.Add(new PointF((float)Center.X, (float)(Center.Y + Radius)));
                 corners.Add(new PointF((float)(Center.X - Radius), (float)Center.Y));
                 corners.Add(new PointF((float)Center.X, (float)(Center.Y - Radius)));
             }
             //4.结束角在第一象限，这时还得注意
            //如果起始角小于结束角，说明圆弧只存在于第一象限，那就不用再添加了，两个点就可以确定外接矩形大小了；
            //如果起始角大于结束角，说明这条弧跨越了1234象限，又回到了第一象限，已经快接近整圆了，这时就要将上下左右四个边界值全部添加进去
             if (start_angle > end_angle)
             {
                 if (end_angle > 0 && end_angle < 90)
                 {
                     //下，右，上，左
                     corners.Add(new PointF((float)Center.X, (float)(Center.Y - Radius)));
                     corners.Add(new PointF((float)(Center.X + Radius), (float)Center.Y));
                     corners.Add(new PointF((float)Center.X, (float)(Center.Y + Radius)));
                     corners.Add(new PointF((float)(Center.X - Radius), (float)Center.Y));
                 }
             }
         }
    }
#endif
}

double DrawArea::getSubscriptValue(double *vector, int size, int index)
{
    if (index < 0)
        return vector[index + size];

    return vector[index];
}

void DrawArea::WriteTempFile(double ptX, double ptZ)
{
    QString str_Path_EXE = QCoreApplication::applicationDirPath();

    str_Path_EXE = str_Path_EXE + "/NCFile";

    QDir dirNC;
    dirNC.setPath(str_Path_EXE);

    if(!dirNC.exists())
    {
        dirNC.mkdir(str_Path_EXE);
    }

    str_Path_EXE = str_Path_EXE + "/Temp";

    dirNC.setPath(str_Path_EXE);

    if(!dirNC.exists())
    {
        dirNC.mkdir(str_Path_EXE);
    }

    str_Path_EXE = str_Path_EXE + "/NCCodeRunTemp.temp";

    QFile fileNC;

    fileNC.setFileName(str_Path_EXE);

    if(fileNC.open(QIODevice::WriteOnly | QIODevice::Append))
    {
        QTextStream outNC(&fileNC);



        QString strBuf = QString("X = ") + QString::number(ptX,'f',3) +QString(" Z = ") + QString::number(ptZ,'f',3) +  "\n";

        outNC << strBuf;
    }

    fileNC.close();
}

void DrawArea::ClearTempFile()
{
    QString str_Path_EXE = QCoreApplication::applicationDirPath();

    str_Path_EXE = str_Path_EXE + "/NCFile";

    QDir dirNC;
    dirNC.setPath(str_Path_EXE);

    if(!dirNC.exists())
    {
        dirNC.mkdir(str_Path_EXE);
    }

    str_Path_EXE = str_Path_EXE + "/Temp";

    dirNC.setPath(str_Path_EXE);

    if(!dirNC.exists())
    {
        dirNC.mkdir(str_Path_EXE);
    }

    str_Path_EXE = str_Path_EXE + "/NCCodeRunTemp.temp";

    QFile fileNC;

    fileNC.setFileName(str_Path_EXE);

    if(fileNC.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {

    }

    fileNC.close();
}

void DrawArea::recvFakePathVector(QVector<QPointF> &vector)
{
    m_fakeFlag = true;

    m_length = 0;
    m_vector.clear();
    m_signedMinX = 0.0;
    m_signedMaxX = 0.0;
    m_signedMinZ = 0.0;
    m_signedMaxZ = 0.0;

    m_showElement = true;
    m_scale = 1.0;

    m_fakeVector.clear();
    m_pathVector.clear();
    m_testList.clear();
    m_pathInfoVector.clear();
    m_curToolID = -1;

    m_fakeVector = vector;

    calFakePathExtremum();
}

void DrawArea::calFakePathExtremum()
{
    for (int i = 0; i < m_fakeVector.size(); ++ i) {
        QPointF pos = m_fakeVector[i];
        m_signedMinX = std::min(m_signedMinX, pos.x());
        m_signedMinZ = std::min(m_signedMinZ, pos.y());
        m_signedMaxX = std::max(m_signedMaxX, pos.x());
        m_signedMaxZ = std::max(m_signedMaxZ, pos.y());
    }

    m_scale = 1.0;
    if ((m_signedMaxX - m_signedMinX == 0.0) || (m_signedMaxZ - m_signedMinZ == 0.0)) {
        m_scaleX = m_scaleZ = 1;
    } else {
        m_scaleX = (height() * 0.8) / (m_signedMaxX - m_signedMinX);
        m_scaleZ = (width() * 0.8) / (m_signedMaxZ - m_signedMinZ);
        (m_scaleX < m_scaleZ) ? m_scaleZ = m_scaleX : m_scaleX = m_scaleZ;
    }
    m_scaleX = m_scaleZ = 1.0;

    m_offsetPos.ry() = (m_signedMaxX * m_scaleX) - (((m_signedMaxX - m_signedMinX) * m_scaleX) / 2);
    m_offsetPos.rx() = (((m_signedMinZ - m_signedMaxZ) * m_scaleZ ) / 2) - (m_signedMinZ * m_scaleZ);

    if (!m_fakeVector.isEmpty()) {
        m_curPos.rx() = m_fakeVector[0].x();
        m_curPos.ry() = m_fakeVector[0].y();
    } else {
        m_curPos.rx() = 0.0;
        m_curPos.ry() = 0.0;
    }
}

void DrawArea::drawFakePath(QPainter &painter)
{

}
