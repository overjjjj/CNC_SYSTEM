#ifndef DRAWAREA_H
#define DRAWAREA_H

#include <QWidget>
#include <QTime>
#include <QLabel>

#include "GCodeCmd.h"
class AbstractElement;

enum {
  DRAW_BY_LENGTH,      //! 每根线段按进度绘制
  DRAW_BY_SIZE,        //! 按图形序号绘制
  DRAW_NO_ANIMATION    //! 直接绘制完整图形
};

typedef struct PointSet_t {
    double left;
    double right;
    double top;
    double bottom;

    PointSet_t(double _left, double _right, double _top, double _bottom) : left(_left), right(_right), top(_top), bottom(_bottom) {}
}PointSet;

//! 保存每个线段对应的颜色编号
typedef struct PathInfo_t {
    int id;
    int number;
}PathInfo;

class DrawArea : public QWidget
{
    Q_OBJECT

public:
    explicit DrawArea(QWidget *parent = nullptr);
    ~DrawArea();
    /**
     * @brief 接收加工轨迹坐标信息列表，用于绘制二维加工轨迹
     * @param [in] list 坐标信息列表
     */
    void receiveGCodePosList(QList<GCodePos> list);
    void loadVector();
    void startDraw();
    void endDraw();
    void clean();
    void startTimer(int msec);

    /**
     * @brief 接收刀具实时坐标点
     */
    void setPoint(double x, double z);
    /**
     * @brief 平移
     */
    void setOffsetX(double x);
    void setOffsetZ(double z);
    /**
     * @brief 缩放
     */
    void setScaleX(double z);
    void setScaleZ(double z);
    void setScale(double scale);
    /**
     * @brief 还原
     */
    void restore();
    void setPLCStatus(int status);

    /**
     * @brief 获取虚轴空跑预处理轨迹
     */
    void recvFakePathVector(QVector<QPointF> &vector);
    /**
     * @brief 获取虚轴空跑坐标的最大最小x、z值
     */
    void calFakePathExtremum();

public slots:
    void timeoutSlot();

private:
    virtual void paintEvent(QPaintEvent *event) override;
    virtual void mouseMoveEvent(QMouseEvent *event) override;
    virtual void mousePressEvent(QMouseEvent *event) override;
    virtual void wheelEvent(QWheelEvent *event) override;
    virtual void keyPressEvent(QKeyEvent *event) override;
    virtual void resizeEvent(QResizeEvent *event) override;

    void drawAxis(QPainter &painter, QPen &pen);
    void drawTool(QPainter &painter);
    void drawByPoint(QPainter &painter);

    void drawFakePath(QPainter &painter);
    /**
     * @brief 通过图元长度实现加工轨迹动画
     */
    void drawByLength(QPainter &painter);
    /**
     * @brief 通过图元数量实现加工轨迹动画
     */
    void drawBySize(QPainter &painter);
    /**
     * @brief 直接显示加工轨迹，无动画
     */
    void drawNoAnimation(QPainter &painter);
    /**
     * @brief 设置画笔颜色
     * @param [in] color 颜色(RGB、SHV、CMYK)
     */
    void penColor(const QColor &color);
    /**
     * @brief 设置画笔宽度
     * @param [in] width 宽度
     */
    void penWidth(int width);
    /**
     * @brief 设置画笔样式
     * @param [in] style 具体画笔样式参见Qt::PenStyle
     */
    void penStyle(Qt::PenStyle style);
    /**
     * @brief 画直线，新建直线对象并存储到列表中
     * @param [in] line 直线信息
     */
    void line(const QLineF &line);
    /**
     * @brief 画弧，新建弧对象并存储到列表中
     * @param [in] center 原点坐标
     * @param [in] radius 半径
     * @param [in] start_angle 起始角度
     * @param [in] span_angle 旋转角度
     */
    void arc(const QPointF &center, double radius, double start_angle, double span_angle);
    double lineLength(double x1, double z1, double x2, double z2);

    int quadrant(double point_x, double point_z, double center_x, double center_z);
    /**
     * @brief 获取弧形的外接矩形
     * @param [in] start_angle 起始角度
     * @param [in] end_angle 终止角度
     * @param [in] center 圆心
     * @param [in] r 半径
     * @return 外接矩形
     */
    QRectF getBoundingRectangle(double start_angle, double end_angle, QPointF start_pos, QPointF end_pos, QPointF center, double r);
    /**
     * @brief 获取数组指定下标值，主要是用于负数下标
     * @param [in] vector
     * @param [in] size
     * @param [in] index
     * @return
     */
    double getSubscriptValue(double *vector, int size, int index);


    void WriteTempFile(double ptX,double ptZ);

    void ClearTempFile();

public:
    static int WIDTH;     // = 1776;
    static int HEIGHT;    // = 850;

private:
    QTimer *m_timer;                       //! 实现动画绘制
    int m_interval = 5;                    //! 绘制速度
    qint64 m_drawLength = 0;               //! 记录绘制进度
    bool m_drawEnd = false;                //! 判断是否绘制完毕
    qint64 m_length = 0;                   //! 图元总长度
    QVector<AbstractElement*> m_vector;    //! 存储图元到动态数组
    double m_scale = 1;                    //! 缩放比例系数
    QPointF m_mousePos = QPointF(0, 0);    //! 记录鼠标按下位置坐标
    QPointF m_offsetPos = QPoint(0, 0);    //! 坐标偏移坐标
    qint64 m_drawSize = 0;                 //! 当前绘制图元数量
    qint64 m_size = 0;                     //! 图元总数量

    int m_drawStatus = 0;                  //! 加工轨迹绘制状态
    bool m_showElement = true;             //! 是否显示加工轨迹
    int m_type = DRAW_NO_ANIMATION;

    QVector<QPointF> m_pathVector;    //! 实际加工轨迹

    int m_count = 0;
    double m_scaleX = 1.0;
    double m_scaleZ = 1.0;

    //! 记录预处理轨迹的最大x、z值，用于计算使图像居中
    double m_signedMinX = 0.0;
    double m_signedMinZ = 0.0;
    double m_signedMaxX = 0.0;
    double m_signedMaxZ = 0.0;
    QPointF m_curPos = QPointF(0, 0);     //! 刀具当前位置

    QVector<PointSet> m_testVector;
    int m_scaleNum = 0;                   //! 记录上次放大的序号
    int m_lastPLCStatus = -1;

    bool m_track = false;                 //! 是否有预处理轨迹显示
    QList<QRectF> m_testList;

    bool m_fakeFlag = false;              //! true 显示空跑轨迹 | false 显示预处理轨迹
    QVector<QPointF> m_fakeVector;        //! 空跑轨迹

    QMap<int, QColor> m_toolColorMap;     //! 刀具颜色
    int m_curToolID = -1;                 //! 默认刀具编号
    QVector<PathInfo> m_pathInfoVector;


    bool m_isCropPoint = false;           //! 是否裁剪斜率相同直线中间的点
};


#endif
