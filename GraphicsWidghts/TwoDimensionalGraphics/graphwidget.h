#ifndef GRAPHWIDGET_H
#define GRAPHWIDGET_H

#include <QWidget>
#include "drawarea.h"
QT_BEGIN_NAMESPACE
class QScrollArea;
QT_END_NAMESPACE

/**
 * @brief 显示绘制加工轨迹的控件类
 */
class GraphWidget : public QWidget
{
    Q_OBJECT

public:
    explicit GraphWidget(QWidget *parent = nullptr);
    void setPoint(double x, double z);
    void setOffsetX(double x);
    void setOffsetZ(double z);
    void setScaleX(double x);
    void setScaleZ(double z);
    void restore();
    void setPLCStatus(int status);
    void setScale(double scale);

private:
    void init();
    void createLayout();

public slots:
    /**
     * @brief 设置加工轨迹坐标信息列表，用于绘制二维加工轨迹
     * @param [in] list 坐标信息列表
     */
    void setGCodePosList(QList<GCodePos> list);
    void setFakePosVector(QVector<QPointF> & vector);
    /**
     * @brief 开始绘制加工轨迹
     */
    void loadAndPainterSlot();
    void cleanSlot();

private:
    QScrollArea *m_scrollArea;
    DrawArea *m_drawArea;
};

#endif
