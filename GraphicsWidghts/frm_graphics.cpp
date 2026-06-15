#include "frm_graphics.h"
#include "ui_frm_graphics.h"
#include "mainwindow.h"

#include <QKeyEvent>

Frm_Graphics::Frm_Graphics(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Graphics)
{
    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    AddControlList();
    SetPageBackground();
    //this->installEventFilter(this);
}

Frm_Graphics::~Frm_Graphics()
{
    delete ui;
}

void Frm_Graphics::SelectButtonSlot(QString btnName)
{
    if(btnName == "清除")
    {
        ui->widget_2->cleanSlot();

    }
    if(btnName == "还原")
    {
        ui->widget_2->restore();
    }
    if (btnName == "操作") {
        if(!MainWindow::m_bGraphicsOptBtnUnfold)
        {
            MainWindow::m_bGraphicsOptBtnUnfold = true;
        }
        setFocus();
    }
    if(btnName == "关闭")
    {
        if(!MainWindow::m_bGraphicsOptBtnUnfold)
        {
            MainWindow::m_bGraphicsOptBtnUnfold = true;
        }
    }
    if(btnName == "放大")
    {
        ui->widget_2->setScale(0.2);
    }
    if(btnName == "缩小")
    {
        ui->widget_2->setScale(-0.2);
    }
    if(btnName == "上移")
    {
        ui->widget_2->setOffsetX(-5);
    }
    if(btnName == "下移")
    {
        ui->widget_2->setOffsetX(5);
    }
    if(btnName == "左移")
    {
        ui->widget_2->setOffsetZ(-5);
    }
    if(btnName == "右移")
    {
        ui->widget_2->setOffsetZ(5);
    }
}

void Frm_Graphics::StateRefresh()
{

}

void Frm_Graphics::TimeStart()
{
    timer->start(200);
    qDebug()<<"Frm_Graphics触发线程开始";
    setFocus();
}

void Frm_Graphics::TimeStop()
{
    timer->stop();
    qDebug()<<"Frm_Graphics触发线程停止";
}

void Frm_Graphics::AddControlList()
{
//    lab_SelectList  << ui->label << ui->label_2 << ui->label_3 << ui->label_4
//                    << ui->label_5 << ui->label_6 << ui->label_7
//                    << ui->label_8 << ui->label_9 << ui->label_10
//                    << ui->label_11 << ui->label_12;
}
void Frm_Graphics::SetPageBackground()  //设置页面背景
{
    m_sysParameter->beginGroup("system");
    QString subPageGroundColor = m_sysParameter->value("subPageGroundColor").toString();
    QString titleBarGroundColor = m_sysParameter->value("titleBarGroundColor").toString();
    QString fontColor = m_sysParameter->value("fontColor").toString();
    QString fontName = m_sysParameter->value("fontName").toString();
    QString fontLargeColor = m_sysParameter->value("fontLargeColor").toString();
    int fontMedium = m_sysParameter->value("fontMedium").toInt();
    int fontLarge = m_sysParameter->value("fontLarge").toInt();
    QString spliteColor = m_sysParameter->value("spliteColor").toString();
    m_sysParameter->endGroup();

    QString subPageStyle = QString("background-color: %1;").arg(subPageGroundColor);
    QString spliteStyle =  QString("background-color: %1;").arg(spliteColor);
    QString titleBarStyle = QString("color: %1; font-family: %2; font-size: %3pt; background-color:%4;")\
                                    .arg(fontColor).arg(fontName).arg(fontMedium).arg(titleBarGroundColor);
    QString largeFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                     .arg(fontLargeColor).arg(fontName).arg(fontLarge);
    QString mediumFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                      .arg(fontLargeColor).arg(fontName).arg(fontMedium);

//    for(int i = 0; i < 12; i++)     //下方十个操作按钮
//    {
//        lab_SelectList[i]->setStyleSheet(mediumFontStyle);
//    }
    ui->widget_2->setStyleSheet(subPageStyle);
    this->setStyleSheet(subPageStyle);

}

void Frm_Graphics::ReadGCodeList(QList<GCodePos> list, int type)
{
    if (type  == 0)
        ui->widget_2->setGCodePosList(list);
    else if (type == 1)
        //parseFakePos(MainWindow::m_strGraphics);
        ui->widget_2->setGCodePosList(list);
}

void Frm_Graphics::setPathPointSlot(double x, double z)
{
    ui->widget_2->setPoint(x, z);
}

void Frm_Graphics::setPLCStatusSlot(int status)
{
    ui->widget_2->setPLCStatus(status);
}

bool Frm_Graphics::eventFilter(QObject *object, QEvent *event)
{
    if((object->objectName() == this->objectName()) && (event->type() == QEvent::KeyPress))
    {
        QKeyEvent * m_key = static_cast<QKeyEvent*>(event);

        qDebug() << "m_key->key() = " << m_key->key();
        if (m_key->key() == Qt::Key_Plus) {
            ui->widget_2->setScaleX(1);
            ui->widget_2->setScaleZ(1);
            return true;
        } else if (m_key->key() == Qt::Key_Minus) {
            ui->widget_2->setScaleX(-1);
            ui->widget_2->setScaleZ(-1);
            return true;
        } else if (m_key->key() == Qt::Key_Up) {
            ui->widget_2->setOffsetX(1);
            return true;
        } else if (m_key->key() == Qt::Key_Down) {
            ui->widget_2->setOffsetX(-1);
            return true;
        } else if (m_key->key() == Qt::Key_Left) {
            ui->widget_2->setOffsetZ(1);
            return true;
        } else if (m_key->key() == Qt::Key_Right) {
            ui->widget_2->setOffsetZ(-1);
            return true;
        } else if (m_key->key() == Qt::Key_Q) {
            ui->widget_2->restore();
            return true;
        }
    }

    return QWidget::eventFilter(object, event);
}

void Frm_Graphics::keyPressEvent(QKeyEvent *event)
{
#if 0
    if (event->key() == Qt::Key_Plus) {
        ui->widget_2->setScaleX(1);
        ui->widget_2->setScaleZ(1);
    } else if (event->key() == Qt::Key_Minus) {
        ui->widget_2->setScaleX(-1);
        ui->widget_2->setScaleZ(-1);
    } else if (event->key() == Qt::Key_Up) {
        ui->widget_2->setOffsetX(1);
    } else if (event->key() == Qt::Key_Down) {
        ui->widget_2->setOffsetX(-1);
    } else if (event->key() == Qt::Key_Left) {
        ui->widget_2->setOffsetZ(1);
    } else if (event->key() == Qt::Key_Right) {
        ui->widget_2->setOffsetZ(-1);
    } else if (event->key() == Qt::Key_Q) {
        ui->widget_2->restore();
    }
#endif
    return QWidget::keyPressEvent(event);
}

long int Frm_Graphics::hexstrtoNeg12(QString strNumber)//将字符串转换为有符号整数
{
    long int iNegate = 0;
    long long int iNumber = strNumber.toLongLong(0,16);//toLong函数只针对32位，这里要使用ToLongLong，否则会返回0

    if (iNumber > 0x7fffffffffff) {
#if 0
        QString tp;
        QString bin = (tp.setNum((long)iNumber, 2)).rightJustified(64,'1');

        long int tt = bin.toLong(0,2);
        long int iNegateTP = (~(tt - 1));
        /*  UInt64 bbb =(UInt64) ~(iNumber - 1);
            string bin = Convert.ToString((Int64)bbb, 2).PadLeft(64, '0');
            iNegate = -Convert.ToInt64(bin, 16);*/
        iNegate = -iNegateTP;
#else
        QString bin = QString::number(iNumber, 2).right(47);
        iNegate = bin.toLongLong(0, 2) - QString("7fffffffffff").toLongLong(0, 16) - 1;
#endif
    } else {
        iNegate = iNumber;
    }

    return iNegate;
}

long int Frm_Graphics::hexstrtoNeg6(QString strNumber)
{
    long int iNegate = 0;
    long int iNumber = strNumber.toLong(0,16);
    if (iNumber > 0x7fffff)
    {
        QString tp;
        QString bin = (tp.setNum((long)iNumber, 2)).rightJustified(64,'1');
        long int tt = bin.toLong(0,2);
        long int iNegateTP = (~(tt - 1));
        /*  UInt64 bbb =(UInt64) ~(iNumber - 1);
            string bin = Convert.ToString((Int64)bbb, 2).PadLeft(64, '0');
            iNegate = -Convert.ToInt64(bin, 16);*/
        iNegate = -iNegateTP;
    }
    else
    {
        iNegate = iNumber;
    }
    return iNegate;
}

void Frm_Graphics::parseFakePos(QString &pos)
{
    //! 分割字符串
    QStringList str_list = pos.split("\r");
    QStringList list= {};
    for (int i = 0; i < str_list.size() - 1; i++)
         list.append(str_list[i].split(" "));

    int m_nI5049 = 50;
    long m_nI10 = 214748365;
//    long  m_nI10 = qPow(2, 31)/10;

    double interval = m_nI10/qPow(2,31);
    interval=m_nI5049*interval;

    QVector<QPointF> vector;

    for (int j = 0; (j + 4) < list.size(); j += 4) {
#if 1

        QPointF point;

//        if (list[j+ 1].length() >= 12) {
//            point.setX((double)(hexstrtoNeg12(list[j+1].mid(0, 12))/3072.0 ) / 5000.0);
//        }
//        if (list[j+3].length() >= 12) {
//            point.setY((double)(hexstrtoNeg12(list[j+3].mid(0, 12))/3072.0 ) / 5000.0);
//        }
#ifdef Debug_INCLINE
        if (list[j].length() >= 12) {
            point.setX((double)(hexstrtoNeg12(list[j].mid(0, 12))/3072.0 ) / 5000.0);
        }
        if (list[j+2].length() >= 12) {
            point.setY((double)(hexstrtoNeg12(list[j+2].mid(0, 12))/3072.0 ) / 5000.0);
        }
#else
        if (list[j].length() >= 12) {
            point.setX((double)(hexstrtoNeg12(list[j].mid(0, 12))/3072.0 ) / 4000.0);
        }
        if (list[j+2].length() >= 12) {
            point.setY((double)(hexstrtoNeg12(list[j+2].mid(0, 12))/3072.0 ) / 1250.0);
        }
#endif
        vector.append(point);
#else
        int pixcount = 0;
        if (list[j].length() >= 12) {
            list[j] = list[j].mid(0, 12);

            if (j % 2 == 0) {    //! 理论值
                //! 曲线模式
                QPointF point;
                point.setX(double(pixcount * interval) / 5000.0);
                point.setY((double)(hexstrtoNeg12(list[j].mid(0, 12))/3072.0 ) / 5000.0);
                vector.append(point);
                pixcount++;
                qDebug()<<point;
            } else {             //! 实际值
//                Y2.append((double)(hexstrtoNeg12(list[j].mid(0, 12))/3072.0 ));
            }
        }
#endif
    }

    ui->widget_2->setFakePosVector(vector);
}
