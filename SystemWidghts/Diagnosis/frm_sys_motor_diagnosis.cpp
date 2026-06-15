#include "frm_sys_motor_diagnosis.h"
#include "ui_frm_sys_motor_diagnosis.h"

QString Frm_Sys_Motor_Diagnosis::m_strStatusQueryback = "";

Frm_Sys_Motor_Diagnosis::Frm_Sys_Motor_Diagnosis(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Motor_Diagnosis)
{
    ui->setupUi(this);
    AddControlGroup();
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_sysDiagnosis =new QSettings("./system/SysDiagnosis.ini",QSettings::IniFormat);
    m_sysDiagnosis->setIniCodec("utf-8");
    model = new QStandardItemModel(this);
    SetPageBackground();
}

Frm_Sys_Motor_Diagnosis::~Frm_Sys_Motor_Diagnosis()
{
    delete ui;
}

void Frm_Sys_Motor_Diagnosis::SelectButtonSlot(QString btnName)
{
    if(btnName == "轴+")
    {
        if(m_nMotorNumber < 8)
        {
            m_nMotorNumber++;
            ui->lab_Motor_ID->setText(QString("%1").arg(m_nMotorNumber));
        }
    }
    if(btnName == "轴-")
    {
        if(m_nMotorNumber > 1)
        {
            m_nMotorNumber--;
            ui->lab_Motor_ID->setText(QString("%1").arg(m_nMotorNumber));
        }
    }
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_nWidghtIndexNow = 5;
    }
}

void Frm_Sys_Motor_Diagnosis::StateRefresh()
{
    PageRefresh(m_nMotorNumber);
}

void Frm_Sys_Motor_Diagnosis::TimeStart()
{
    timer->start(200);
    qDebug()<<"System_Motor_Diagnosis触发线程开始";
}

void Frm_Sys_Motor_Diagnosis::TimeStop()
{
    timer->stop();
    qDebug()<<"System_Motor_Diagnosis触发线程停止";
}

void Frm_Sys_Motor_Diagnosis::AddControlGroup()
{
    group_1 = new QButtonGroup(this);
    group_2 = new QButtonGroup(this);
    group_1->setExclusive(false);  // 设置元素不互斥
    group_2->setExclusive(false);  // 设置元素不互斥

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
}

void Frm_Sys_Motor_Diagnosis::SetPageBackground()  //设置页面背景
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
    ui->lab_Motor_ID->setStyleSheet(mediumFontStyle);
    ui->lab_Motor_Name->setStyleSheet(mediumFontStyle);


    fontMedium = fontMedium/2;
    int font_px = fontMedium*4/3;
    QString rBtnStyle = QString("QRadioButton::indicator:unchecked{background-color:white;}\
                                 QRadioButton::indicator:checked{background-color:green;}\
                                 QRadioButton::indicator {width:%1px;height:%2px;border-radius:7px}\
                                 QRadioButton{color: %3; font-family: %4; font-size: %5pt;}")\
                                 .arg(font_px).arg(font_px).arg(fontLargeColor).arg(fontName).arg(fontMedium);

    for (int i = 0; i < 48; i++)
    {
        if(i < 24)
        {
            m_sysDiagnosis->beginGroup("Motor");
            QString bit_name = m_sysDiagnosis->value(QString("rBtn_ch1_%1").arg(i)).toString();
            group_1->button(i)->setText(bit_name);
            group_1->button(i)->setEnabled(false);
            group_1->button(i)->setStyleSheet(rBtnStyle);
            m_sysDiagnosis->endGroup();
        }
        else
        {
            m_sysDiagnosis->beginGroup("Motor");
            QString bit_name = m_sysDiagnosis->value(QString("rBtn_ch2_%1").arg(i-24)).toString();
            group_2->button(i-24)->setText(bit_name);
            group_2->button(i-24)->setEnabled(false);
            group_2->button(i-24)->setStyleSheet(rBtnStyle);
            m_sysDiagnosis->endGroup();
        }
    }
}


void Frm_Sys_Motor_Diagnosis::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    return QWidget::keyPressEvent(event);
}

void Frm_Sys_Motor_Diagnosis::PageRefresh(int nMotorNum) //页面刷新
{
    qint32 temp_1 = 0;  //用于获取当前电机号的电机状态
    qint32 temp_2 = 0;  //用于获取当前电机号的电机状态

    if(MainWindow::PMAC_IsConnect)
    {
        if(nMotorNum == 1)
        {
            temp_1 = MainWindow::m_nMotorStatus1_1;
            temp_2 = MainWindow::m_nMotorStatus1_2;
        }
        else if(nMotorNum == 2)
        {
            temp_1 = MainWindow::m_nMotorStatus2_1;
            temp_2 = MainWindow::m_nMotorStatus2_2;
        }
        else if(nMotorNum == 3)
        {
            temp_1 = MainWindow::m_nMotorStatus3_1;
            temp_2 = MainWindow::m_nMotorStatus3_2;
        }
        else if(nMotorNum == 4)
        {
            temp_1 = MainWindow::m_nMotorStatus4_1;
            temp_2 = MainWindow::m_nMotorStatus4_2;
        }
        else if(nMotorNum == 5)
        {
            temp_1 = MainWindow::m_nMotorStatus5_1;
            temp_2 = MainWindow::m_nMotorStatus5_2;
        }
        else if(nMotorNum == 6)
        {
            temp_1 = MainWindow::m_nMotorStatus6_1;
            temp_2 = MainWindow::m_nMotorStatus6_2;
        }
        else if(nMotorNum == 7)
        {
            temp_1 = MainWindow::m_nMotorStatus7_1;
            temp_2 = MainWindow::m_nMotorStatus7_2;
        }
        else if(nMotorNum == 8)
        {
            temp_1 = MainWindow::m_nMotorStatus8_1;
            temp_2 = MainWindow::m_nMotorStatus8_2;
        }

        for (int i = 0; i < 24; i++)
        { 
            if(GET_BIT(temp_1,i))
            {
                group_1->button(i)->setChecked(true);
            }
            else
            {
                group_1->button(i)->setChecked(false);
            }

            if(GET_BIT(temp_2,i))
            {
                group_2->button(i)->setChecked(true);
            }
            else
            {
                group_2->button(i)->setChecked(false);
            }

        }
    }
}
