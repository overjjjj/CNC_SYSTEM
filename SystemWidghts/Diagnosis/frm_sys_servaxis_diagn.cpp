#include "frm_sys_servaxis_diagn.h"
#include "ui_frm_sys_servaxis_diagn.h"

Frm_Sys_ServAxis_Diagn::Frm_Sys_ServAxis_Diagn(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_ServAxis_Diagn)
{
    ui->setupUi(this);

    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});

    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);

    SetPageBackground();
}

Frm_Sys_ServAxis_Diagn::~Frm_Sys_ServAxis_Diagn()
{
    delete ui;
}

void Frm_Sys_ServAxis_Diagn::SetPageBackground()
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

    //设置背景
    QString subPageStyle = QString("background-color: %1;").arg(subPageGroundColor);
    QString spliteStyle =  QString("background-color: %1;").arg(spliteColor);
    QString titleBarStyle = QString("color: %1; font-family: %2; font-size: %3pt; background-color:%4;")\
                                    .arg(fontColor).arg(fontName).arg(fontMedium).arg(titleBarGroundColor);
    QString largeFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                     .arg(fontLargeColor).arg(fontName).arg(fontLarge);
    QString mediumFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                      .arg(fontLargeColor).arg(fontName).arg(fontMedium);

    ui->label->setStyleSheet(titleBarStyle);
    ui->label_10->setStyleSheet(titleBarStyle);
    ui->label_20->setStyleSheet(titleBarStyle);
    ui->label_25->setStyleSheet(titleBarStyle);

    ui->groupBox_2->setStyleSheet(mediumFontStyle);
    ui->groupBox_4->setStyleSheet(mediumFontStyle);
    ui->groupBox_7->setStyleSheet(mediumFontStyle);
    ui->groupBox_9->setStyleSheet(mediumFontStyle);

    this->setStyleSheet(subPageStyle);
}

void Frm_Sys_ServAxis_Diagn::setwidgetStyle(QString strStyle)
{

}

void Frm_Sys_ServAxis_Diagn::setStatus_Lab()
{
    if(1 == GET_BIT(MainWindow::m_nIO_IN,1))
    {
        ui->Lab_ForwLimit_X->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_ForwLimit_X->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_IN,2))
    {
        ui->Lab_NegLimit_X->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_NegLimit_X->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_IN,3))
    {
        ui->Lab_ForwLimit_Z->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_ForwLimit_Z->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_IN,4))
    {
        ui->Lab_NegLimit_Z->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_NegLimit_Z->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_IN,5))
    {
        ui->Lab_ForwLimit_B1->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_ForwLimit_B1->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_IN,6))
    {
        ui->Lab_NegLimit_B1->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_NegLimit_B1->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_IN,7))
    {
        ui->Lab_ForwLimit_B2->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_ForwLimit_B2->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_IN,8))
    {
        ui->Lab_NegLimit_B2->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_NegLimit_B2->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }
}

void Frm_Sys_ServAxis_Diagn::SelectButtonSlot(QString btnName)
{
    btnName = btnName.remove(" ");

    if(btnName == "辅轴状态")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "辅轴状态";
        MainWindow::m_nWidghtIndexNow = 5;
    }

    if(btnName == "外设状态")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "外设状态";
        MainWindow::m_nWidghtIndexNow = 6;
    }
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Sys_ServAxis_Diagn::StateRefresh()
{
    setStatus_Lab();
}

void Frm_Sys_ServAxis_Diagn::TimeStart()
{
    timer->start(200);
    qDebug()<<"System_ServAxis_Diagnosis触发线程开始";
}

void Frm_Sys_ServAxis_Diagn::TimeStop()
{
    timer->stop();
    qDebug()<<"System_ServAxis_Diagnosis触发线程停止";
}
