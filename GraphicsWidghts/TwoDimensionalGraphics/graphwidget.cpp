#include "graphwidget.h"

#include <QScrollArea>
#include <QGridLayout>
#include <QDebug>

GraphWidget::GraphWidget(QWidget *parent)
    :QWidget(parent)
{
    init();
    createLayout();
}

void GraphWidget::init()
{
    m_scrollArea = new QScrollArea;
    m_drawArea = new DrawArea;
    m_drawArea->setAutoFillBackground(true);

    QPalette palette1=m_drawArea->palette();
    palette1.setColor(QPalette::Window, Qt::black);
    m_drawArea->setPalette(palette1);

    m_drawArea->resize(1000,1000);

    QPalette palette2=m_scrollArea->palette();
    palette2.setColor(QPalette::Window, Qt::darkGray);
    m_scrollArea->setPalette(palette2);

    m_scrollArea->setWidget(m_drawArea);
    m_scrollArea->setAlignment(Qt::AlignCenter);
    m_scrollArea->setWidgetResizable(true);
}

void GraphWidget::createLayout()
{
    QGridLayout *grid_layout = new QGridLayout;
    grid_layout->addWidget(m_scrollArea);
    grid_layout->setContentsMargins(0, 0, 0, 0);
    setLayout(grid_layout);
}

void GraphWidget::loadAndPainterSlot()
{
    m_drawArea->loadVector();
    m_drawArea->update();
}

void GraphWidget::setGCodePosList(QList<GCodePos> list)
{
    //cleanSlot();
    m_drawArea->receiveGCodePosList(list);
}

void GraphWidget::setFakePosVector(QVector<QPointF> &vector)
{
    m_drawArea->recvFakePathVector(vector);
    m_drawArea->update();
}

void GraphWidget::cleanSlot()
{
//    m_drawArea->clean();
    m_drawArea->startTimer(10);
    m_drawArea->update();
}

void GraphWidget::setPoint(double x, double z)
{
    m_drawArea->setPoint(x, z);
}

void GraphWidget::setOffsetX(double x)
{
    m_drawArea->setOffsetX(x);
}

void GraphWidget::setOffsetZ(double z)
{
    m_drawArea->setOffsetZ(z);
}

void GraphWidget::setScaleX(double x)
{
    m_drawArea->setScaleX(x);
}

void GraphWidget::setScaleZ(double z)
{
    m_drawArea->setScaleZ(z);
}

void GraphWidget::restore()
{
    m_drawArea->restore();
}

void GraphWidget::setPLCStatus(int status)
{
    m_drawArea->setPLCStatus(status);
}

void GraphWidget::setScale(double scale)
{
    m_drawArea->setScale(scale);
}
