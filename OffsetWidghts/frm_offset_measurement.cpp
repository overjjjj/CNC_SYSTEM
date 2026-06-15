#include "frm_offset_measurement.h"
#include "ui_frm_offset_measurement.h"

Frm_Offset_Measurement::Frm_Offset_Measurement(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Offset_Measurement)
{
    ui->setupUi(this);
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    SetPageBackground();
}

Frm_Offset_Measurement::~Frm_Offset_Measurement()
{
    delete ui;
}
void Frm_Offset_Measurement::SelectButtonSlot(QString btnName)
{
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "刀偏";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Offset_Measurement::StateRefresh()
{

}


void Frm_Offset_Measurement::TimeStart()
{
    timer->start(200);
    qDebug()<<"Offset_Measurement 触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Offset_Measurement::TimeStop()
{
    timer->stop();
    qDebug()<<"Offset_Measurement 触发线程停止";
    emit SendPromptInfo("");
}
void Frm_Offset_Measurement::SetPageBackground()  //设置页面背景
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

    QString mediumFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;text-align: center;")\
                                    .arg(fontLargeColor).arg(fontName).arg(fontMedium);

    this->setStyleSheet(subPageStyle);

    QString picture = "background-image: url(./images/1920/%1.png);\
                       background-repeat: no-repeat;\
                       background-position: center;";

    ui->label_17->setStyleSheet(picture.arg("offset_grind_boll"));

}
