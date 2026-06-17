#include "frm_sys_mainaxisstatis_diag.h"
#include "ui_frm_sys_mainaxisstatis_diag.h"

Frm_Sys_MainAxisStatis_Diag::Frm_Sys_MainAxisStatis_Diag(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_MainAxisStatis_Diag)
{
    ui->setupUi(this);

    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});

    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);

    SetPageBackground();

    //ui->lab_ChuckClamp_ToolMain_1->setStyleSheet("border:2px;border-radius:10px;");
}

Frm_Sys_MainAxisStatis_Diag::~Frm_Sys_MainAxisStatis_Diag()
{
    delete ui;
}

void Frm_Sys_MainAxisStatis_Diag::SetPageBackground()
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


    ui->lab_WorkMAxis->setStyleSheet(titleBarStyle);
    ui->lab_ToolMAxis1->setStyleSheet(titleBarStyle);
    ui->lab_ToolMAxis2->setStyleSheet(titleBarStyle);
    ui->lab_GrdAxis->setStyleSheet(titleBarStyle);

    ui->groupBox->setStyleSheet(mediumFontStyle);
    ui->groupBox_2->setStyleSheet(mediumFontStyle);
    ui->groupBox_3->setStyleSheet(mediumFontStyle);
    ui->groupBox_10->setStyleSheet(mediumFontStyle);

    this->setStyleSheet(subPageStyle);

    int font_px = fontMedium*4/3;
    QString rBtnStyle = QString("QRadioButton::indicator:unchecked{background-color:white;}\
                                 QRadioButton::indicator:checked{background-color:green;}\
                                 QRadioButton::indicator {width:%1px;height:%2px;border-radius:7px}\
                                 QRadioButton{color: %3; font-family: %4; font-size: %5pt;}")\
                                 .arg(font_px).arg(font_px).arg(fontLargeColor).arg(fontName).arg(fontMedium);

   setwidgetStyle(mediumFontStyle);

}

void Frm_Sys_MainAxisStatis_Diag::setwidgetStyle(QString strStyle)
{
    //ui->label_2->setStatusTip(strStyle);

}

void Frm_Sys_MainAxisStatis_Diag::setStatus_Lab()
{
    if(1 == GET_BIT(MainWindow::m_nIO_OUT,0))
    {
        ui->lab_Forward_WrokMain->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_Forward_WrokMain->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,1))
    {
        ui->lab_Reverse_WrokMain->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_Reverse_WrokMain->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,2))
    {
        ui->lab_FluidStart_WrokMain->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_FluidStart_WrokMain->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,3))
    {
        ui->lab_ChuckClamp_WrokMain->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_ChuckClamp_WrokMain->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,4))
    {
        ui->lab_ChuckRelease_WrokMain->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_ChuckRelease_WrokMain->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }


    if(1 == GET_BIT(MainWindow::m_nIO_OUT,5))
    {
        ui->lab_Forward_ToolMain_1->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_Forward_ToolMain_1->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,6))
    {
        ui->lab_Reverse_ToolMain_1->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_Reverse_ToolMain_1->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,7))
    {
        ui->lab_FluidStart_ToolMain_1->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_FluidStart_ToolMain_1->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,8))
    {
        ui->lab_ChuckClamp_ToolMain_1->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_ChuckClamp_ToolMain_1->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,9))
    {
        ui->lab_ChuckRelease_ToolMain_1->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_ChuckRelease_ToolMain_1->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }


    if(1 == GET_BIT(MainWindow::m_nIO_OUT,10))
    {
        ui->lab_Forward_ToolMain_2->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_Forward_ToolMain_2->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,11))
    {
        ui->lab_Reverse_ToolMain_2->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_Reverse_ToolMain_2->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,12))
    {
        ui->lab_FluidStart_ToolMain_2->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_FluidStart_ToolMain_2->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,13))
    {
        ui->lab_ChuckClamp_ToolMain_2->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_ChuckClamp_ToolMain_2->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,14))
    {
        ui->lab_ChuckRelease_ToolMain_2->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_ChuckRelease_ToolMain_2->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,15))
    {
        ui->lab_Forward_ToolMain_4->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_Forward_ToolMain_4->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,16))
    {
        ui->lab_Reverse_ToolMain_4->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_Reverse_ToolMain_4->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

    if(1 == GET_BIT(MainWindow::m_nIO_OUT,17))
    {
        ui->lab_FluidStart_GrdAxis->setStyleSheet("QLabel{background-color:green;border-radius:10px;}");
    }
    else
    {
        ui->lab_FluidStart_GrdAxis->setStyleSheet("QLabel{background-color:gray;border-radius:10px;}");
    }

}

void Frm_Sys_MainAxisStatis_Diag::SelectButtonSlot(QString btnName)
{
    //qDebug() << "this is MainAxis btn " << btnName;

    btnName = btnName.remove(" ");

    if(btnName == "面板诊断")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "面板诊断";
        MainWindow::m_nWidghtIndexNow = 14;
    }

    if(btnName == "外设状态")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "外设状态";
        MainWindow::m_nWidghtIndexNow = 6;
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

void Frm_Sys_MainAxisStatis_Diag::StateRefresh()
{
    setStatus_Lab();
}

void Frm_Sys_MainAxisStatis_Diag::TimeStart()
{
    timer->start(200);
    qDebug()<<"System_MainAxis_Diagnosis触发线程开始";
}

void Frm_Sys_MainAxisStatis_Diag::TimeStop()
{
    timer->stop();
    qDebug()<<"System_MainAxis_Diagnosis触发线程停止";
}
