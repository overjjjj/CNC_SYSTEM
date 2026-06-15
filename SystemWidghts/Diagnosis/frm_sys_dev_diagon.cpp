#include "frm_sys_dev_diagon.h"
#include "ui_frm_sys_dev_diagon.h"

Frm_Sys_Dev_Diagon::Frm_Sys_Dev_Diagon(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Dev_Diagon)
{
    ui->setupUi(this);

    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});

    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);

    SetPageBackground();
}

Frm_Sys_Dev_Diagon::~Frm_Sys_Dev_Diagon()
{
    delete ui;
}

void Frm_Sys_Dev_Diagon::SetPageBackground()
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
    ui->label_8->setStyleSheet(titleBarStyle);

    ui->groupBox_3->setStyleSheet(mediumFontStyle);
    ui->groupBox_4->setStyleSheet(mediumFontStyle);

    this->setStyleSheet(subPageStyle);
}

void Frm_Sys_Dev_Diagon::setwidgetStyle(QString strStyle)
{

}

void Frm_Sys_Dev_Diagon::setStatus_Lab()
{
    if(1 == GET_BIT(MainWindow::m_nIO_OUT,18))
    {
        ui->Lab_ProbeHead->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_ProbeHead->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,19))
    {
        ui->Lab_OutInstru->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_OutInstru->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,20))
    {
        ui->Lab_SoundInstru->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_SoundInstru->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,21))
    {
        ui->Lab_LubStart->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_LubStart->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    //qDebug() << "MainWindow::m_nIO_IN = " << MainWindow::m_nIO_IN;
    //润滑油位过低
    if(1 == GET_BIT(MainWindow::m_nIO_IN,0))
    {
        ui->Lab_LubLevelLow->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_LubLevelLow->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }


    if(1 == GET_BIT(MainWindow::m_nIO_OUT,22))
    {
        ui->Lab_SafeDoorStart->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->Lab_SafeDoorStart->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

}

void Frm_Sys_Dev_Diagon::SelectButtonSlot(QString btnName)
{

    btnName = btnName.remove(" ");

    if(btnName == "辅轴状态")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "辅轴状态";
        MainWindow::m_nWidghtIndexNow = 5;
    }

    if(btnName == "电机状态")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "电机状态";
        MainWindow::m_nWidghtIndexNow = 8;
    }
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Sys_Dev_Diagon::StateRefresh()
{
    setStatus_Lab();
}

void Frm_Sys_Dev_Diagon::TimeStart()
{
    timer->start(200);
    qDebug()<<"System_Dev_Diagnosis触发线程开始";
}

void Frm_Sys_Dev_Diagon::TimeStop()
{
    timer->stop();
    qDebug()<<"System_Dev_Diagnosis触发线程停止";
}
