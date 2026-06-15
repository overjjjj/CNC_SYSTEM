#include "frm_sys_coordinate_diagnosis.h"
#include "ui_frm_sys_coordinate_diagnosis.h"

Frm_Sys_Coordinate_Diagnosis::Frm_Sys_Coordinate_Diagnosis(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Coordinate_Diagnosis)
{
    ui->setupUi(this);
    AddControlGroup();
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_sysDiagnosis =new QSettings("./system/SysDiagnosis.ini",QSettings::IniFormat);
    m_sysDiagnosis->setIniCodec("utf-8");
    model = new QStandardItemModel();
    SetPageBackground();
}

Frm_Sys_Coordinate_Diagnosis::~Frm_Sys_Coordinate_Diagnosis()
{
    delete ui;
}


void Frm_Sys_Coordinate_Diagnosis::SelectButtonSlot(QString btnName)
{
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_nWidghtIndexNow = 5;
    }
}

void Frm_Sys_Coordinate_Diagnosis::StateRefresh()
{

}

void Frm_Sys_Coordinate_Diagnosis::TimeStart()
{
    timer->start(200);
    qDebug()<<"System_Coordinate_Diagnosis触发线程开始";
}

void Frm_Sys_Coordinate_Diagnosis::TimeStop()
{
    timer->stop();
    qDebug()<<"System_Coordinate_Diagnosis触发线程停止";
}

void Frm_Sys_Coordinate_Diagnosis::AddControlGroup()
{
    group_1 = new QButtonGroup(this);
    group_2 = new QButtonGroup(this);
    group_3 = new QButtonGroup(this);
    group_1->setExclusive(false);  // 设置元素不互斥
    group_2->setExclusive(false);  // 设置元素不互斥
    group_3->setExclusive(false);  // 设置元素不互斥

    group_1->addButton(ui->rBtn_ch1_0,0);
    group_1->addButton(ui->rBtn_ch1_1,1);
    group_1->addButton(ui->rBtn_ch1_2,2);
    group_1->addButton(ui->rBtn_ch1_3,3);
    group_1->addButton(ui->rBtn_ch1_4,4);
    group_1->addButton(ui->rBtn_ch1_5,5);
    group_1->addButton(ui->rBtn_ch1_6,6);
    group_1->addButton(ui->rBtn_ch1_7,7);
    group_1->addButton(ui->rBtn_ch1_8,8);
    group_1->addButton(ui->rBtn_ch1_9,9);
    group_1->addButton(ui->rBtn_ch1_10,10);
    group_1->addButton(ui->rBtn_ch1_11,11);
    group_1->addButton(ui->rBtn_ch1_12,12);
    group_1->addButton(ui->rBtn_ch1_13,13);
    group_1->addButton(ui->rBtn_ch1_14,14);
    group_1->addButton(ui->rBtn_ch1_15,15);
    group_1->addButton(ui->rBtn_ch1_16,16);
    group_1->addButton(ui->rBtn_ch1_17,17);
    group_1->addButton(ui->rBtn_ch1_18,18);
    group_1->addButton(ui->rBtn_ch1_19,19);
    group_1->addButton(ui->rBtn_ch1_20,20);
    group_1->addButton(ui->rBtn_ch1_21,21);
    group_1->addButton(ui->rBtn_ch1_22,22);
    group_1->addButton(ui->rBtn_ch1_23,23);

    group_2->addButton(ui->rBtn_ch2_0,0);
    group_2->addButton(ui->rBtn_ch2_1,1);
    group_2->addButton(ui->rBtn_ch2_2,2);
    group_2->addButton(ui->rBtn_ch2_3,3);
    group_2->addButton(ui->rBtn_ch2_4,4);
    group_2->addButton(ui->rBtn_ch2_5,5);
    group_2->addButton(ui->rBtn_ch2_6,6);
    group_2->addButton(ui->rBtn_ch2_7,7);
    group_2->addButton(ui->rBtn_ch2_8,8);
    group_2->addButton(ui->rBtn_ch2_9,9);
    group_2->addButton(ui->rBtn_ch2_10,10);
    group_2->addButton(ui->rBtn_ch2_11,11);
    group_2->addButton(ui->rBtn_ch2_12,12);
    group_2->addButton(ui->rBtn_ch2_13,13);
    group_2->addButton(ui->rBtn_ch2_14,14);
    group_2->addButton(ui->rBtn_ch2_15,15);
    group_2->addButton(ui->rBtn_ch2_16,16);
    group_2->addButton(ui->rBtn_ch2_17,17);
    group_2->addButton(ui->rBtn_ch2_18,18);
    group_2->addButton(ui->rBtn_ch2_19,19);
    group_2->addButton(ui->rBtn_ch2_20,20);
    group_2->addButton(ui->rBtn_ch2_21,21);
    group_2->addButton(ui->rBtn_ch2_22,22);
    group_2->addButton(ui->rBtn_ch2_23,23);

    group_3->addButton(ui->rBtn_ch3_0,0);
    group_3->addButton(ui->rBtn_ch3_1,1);
    group_3->addButton(ui->rBtn_ch3_2,2);
    group_3->addButton(ui->rBtn_ch3_3,3);
    group_3->addButton(ui->rBtn_ch3_4,4);
    group_3->addButton(ui->rBtn_ch3_5,5);
    group_3->addButton(ui->rBtn_ch3_6,6);
    group_3->addButton(ui->rBtn_ch3_7,7);
    group_3->addButton(ui->rBtn_ch3_8,8);
    group_3->addButton(ui->rBtn_ch3_9,9);
    group_3->addButton(ui->rBtn_ch3_10,10);
    group_3->addButton(ui->rBtn_ch3_11,11);
    group_3->addButton(ui->rBtn_ch3_12,12);
    group_3->addButton(ui->rBtn_ch3_13,13);
    group_3->addButton(ui->rBtn_ch3_14,14);
    group_3->addButton(ui->rBtn_ch3_15,15);
    group_3->addButton(ui->rBtn_ch3_16,16);
    group_3->addButton(ui->rBtn_ch3_17,17);
    group_3->addButton(ui->rBtn_ch3_18,18);
    group_3->addButton(ui->rBtn_ch3_19,19);
    group_3->addButton(ui->rBtn_ch3_20,20);
    group_3->addButton(ui->rBtn_ch3_21,21);
    group_3->addButton(ui->rBtn_ch3_22,22);
    group_3->addButton(ui->rBtn_ch3_23,23);
}

void Frm_Sys_Coordinate_Diagnosis::SetPageBackground()  //设置页面背景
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


    this->setStyleSheet(subPageStyle);

    fontMedium = fontMedium/2;
    int font_px = fontMedium*4/3;
    QString rBtnStyle = QString("QRadioButton::indicator:unchecked{background-color:white;}\
                                 QRadioButton::indicator:checked{background-color:green;}\
                                 QRadioButton::indicator {width:%1px;height:%2px;border-radius:7px}\
                                 QRadioButton{color: %3; font-family: %4; font-size: %5pt;}")\
                                 .arg(font_px).arg(font_px).arg(fontLargeColor).arg(fontName).arg(fontMedium);
    for (int i = 0; i < 72; i++)
    {
        if(i < 24)
        {
            m_sysDiagnosis->beginGroup("Coordinate");
            QString bit_name = m_sysDiagnosis->value(QString("rBtn_ch1_%1").arg(i)).toString();
            group_1->button(i)->setText(bit_name);
            group_1->button(i)->setEnabled(false);
            group_1->button(i)->setStyleSheet(rBtnStyle);
            m_sysDiagnosis->endGroup();
        }
        else if(i < 48)
        {
            m_sysDiagnosis->beginGroup("Coordinate");
            QString bit_name = m_sysDiagnosis->value(QString("rBtn_ch2_%1").arg(i-24)).toString();
            group_2->button(i-24)->setText(bit_name);
            group_2->button(i-24)->setEnabled(false);
            group_2->button(i-24)->setStyleSheet(rBtnStyle);
            m_sysDiagnosis->endGroup();
        }
        else
        {
            m_sysDiagnosis->beginGroup("Coordinate");
            QString bit_name = m_sysDiagnosis->value(QString("rBtn_ch3_%1").arg(i-48)).toString();
            group_3->button(i-48)->setText(bit_name);
            group_3->button(i-48)->setEnabled(false);
            group_3->button(i-48)->setStyleSheet(rBtnStyle);
            m_sysDiagnosis->endGroup();
        }
    }
}

void Frm_Sys_Coordinate_Diagnosis::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    return QWidget::keyPressEvent(event);
}
