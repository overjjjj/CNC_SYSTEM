#ifndef ELEMENT_H
#define ELEMENT

#include <QWidget>
#include <QPainter>

enum Type {
    LINE_ELEMENT = 1,    //! 直线
    ARC_ELEMENT,         //! 弧
    PEN_COLOR,           //! 画笔颜色
    PEN_WIDTH,           //! 画笔宽度
    PEN_STYLE            //! 画笔风格
};

enum DrawStatus {
    DRAW_END,     //! 绘制结束
    DRAW_ING      //! 正在绘制
};

class AbstractElement
{
public:
    explicit AbstractElement(int type)
        :m_type(type) {  }

    /**
     * @brief 根据进度绘制图元
     * @param [in] painter 执行绘图操作对象
     * @param [in] progress 绘制进度[0, 1]
     * @param [in] scale 图元缩放系数
     */
    virtual void draw(QPainter &painter, float progress, double &scale_x, double &scale_z) = 0;
    /**
     * @brief 获取图元长度
     * @return 图元长度
     */
    virtual int length() const { return 0; }
    /**
     * @brief 获取图元类型
     * @return 图元类型，具体参见Type
     */
    int type() const { return m_type; }
    /**
     * @brief 绘制前先设置画布大小
     * @param [in] width 画布宽度
     * @param [in] height 画布长度
     */
    void setCanvasSize(int width, int height) { m_width = width; m_height = height; }
    /**
     * @brief 设置当前绘画状态，正在绘图中则自动调整轨迹图大小，使画布可以完整显示加工轨迹，否则不做处理
     * @param [in] status 0 绘图完毕 | 1 绘图中
     */
    void setDrawStatus(int status) { m_status = status; }
    /**
     * @brief 设置坐标在x、z轴的偏移量，用于鼠标移动查看加工轨迹
     * @param [in] xoff x轴偏移量
     * @param [in] yoff z轴偏移量
     */
    void setDrawOffset(double xoff, double yoff) { m_xoff = xoff; m_yoff = yoff; }

protected:
    int m_type;    ///< 元素类型
    int m_width;
    int m_height;
    static int m_status;
    static double m_xoff;
    static double m_yoff;
};

class PenColorElement : public AbstractElement
{
public:
    explicit PenColorElement(const QColor &color);
    void draw(QPainter &painter, float progress, double &scale_x, double &scale_z) override;

private:
    QColor m_color;
};

class PenStyleElement : public AbstractElement
{
public:
    explicit PenStyleElement(Qt::PenStyle style);
    void draw(QPainter &painter, float progress, double &scale_x, double &scale_z) override;

private:
    Qt::PenStyle m_style;
};

class PenWidthElement : public AbstractElement
{
public:
    explicit PenWidthElement(int width);
    void draw(QPainter &painter, float progress, double &scale_x, double &scale_z) override;

private:
    int m_width;
};

class LineElement : public AbstractElement
{
public:
    explicit LineElement(const QLineF &line);
    void draw(QPainter &painter, float progress, double &scale_x, double &scale_z) override;
    int length() const override;

public:
    QLineF m_line;
    double m_len = 0;
};

class ArcElement : public AbstractElement
{
public:
    explicit ArcElement(const QRectF &rect, double start_angle, double span_angle);
    explicit ArcElement(const QPointF &center, double radius, double start_angle, double span_angle);
    void draw(QPainter &painter, float progress, double &scale_x, double &scale_z) override;
    int length() const override;

private:
    QPointF m_center = QPointF(0, 0);    //! 圆心
    double m_radius = 0;                 //! 半径
    QRectF m_rect;                       //! 外切矩形
    double m_startAngle = 0;             //! 起始角度
    double m_spanAngle = 0;              //! 旋转角度
    int m_len = 0;                       //! 弧长
};

#endif
