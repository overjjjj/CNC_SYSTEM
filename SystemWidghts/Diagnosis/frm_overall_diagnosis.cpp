#include "frm_overall_diagnosis.h"
#include "ui_frm_overall_diagnosis.h"

Frm_Overall_Diagnosis::Frm_Overall_Diagnosis(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Overall_Diagnosis)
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

Frm_Overall_Diagnosis::~Frm_Overall_Diagnosis()
{
    delete ui;
}

void Frm_Overall_Diagnosis::SelectButtonSlot(QString btnName)
{
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_nWidghtIndexNow = 5;
    }
}

void Frm_Overall_Diagnosis::StateRefresh()
{
    if(MainWindow::PMAC_IsConnect)
    {
        QString strSendData = "M7101 M7100 M7102 M7519 M7518 M7007 M7008 M7110 M7001 M7111 M7000 M7102 M7002 \
                               M7622 M7622 M7005 M7620 M7621 M7617 M7616 M7003 M7004 M121 M122 M321 M322 M7112" ;   // 由于PLC未规划变量顺序 当前排序与下方名称需完全对应
        //主轴正转 主轴反转 液压站开启状态 刀塔正转 刀塔反转 刀塔缩回到位信号 刀塔推出到位信号 润滑泵开启状态  润滑泵油位过低 冷却泵开启状态 冷却电机过载 液压电机开启状态 液压电机过载
        //卡盘夹紧 卡盘松开 脚踏开关信号（斜车）尾座前进 尾座后退 排屑电机正转 排屑电机反转 排屑电机过载 急停信号 X轴正向超程 X轴负向超程 Z轴正向超程 Z轴负向超程 安全门开启状态
        emit SendData(strSendData.toLatin1(),"PMAC_CommOverall_Diagnosis");
    }

//    for (int i = 0; i < 48; i++)
//    {
//        if(i < 24)
//        {
//            if(GET_BIT(MainWindow::m_nOverallStatus,i))
//            {
//                group_1->button(i)->setChecked(true);
//            }
//            else
//            {
//                group_1->button(i)->setChecked(false);
//            }
//        }
//        else
//        {
//            if(GET_BIT(MainWindow::m_nOverallStatus,i))
//            {
//                group_2->button(i)->setChecked(true);
//            }
//            else
//            {
//                group_2->button(i)->setChecked(false);
//            }
//        }
//    }
}

void Frm_Overall_Diagnosis::RecvStatusData(QString strRecv)
{

    QStringList m_StatusData = strRecv.split("\r");

    if(m_StatusData.length() < 28)
    {
        return ;
    }

    if(m_StatusData[0] == 1)   // 主轴正转 M7101
    {
        group_1->button(0)->setChecked(true);
    }
    else
    {
        group_1->button(0)->setChecked(false);
    }

    if(m_StatusData[1] == 1)   // 主轴反转 M7100
    {
        group_1->button(1)->setChecked(true);
    }
    else
    {
        group_1->button(1)->setChecked(false);
    }

    if(m_StatusData[2] == 1)   // 液压站开启状态 M7102
    {
        group_1->button(2)->setChecked(true);
    }
    else
    {
        group_1->button(2)->setChecked(false);
    }

    if(m_StatusData[3] == 1)   // 刀塔正转 M7519
    {
        group_1->button(3)->setChecked(true);
    }
    else
    {
        group_1->button(3)->setChecked(false);
    }

    if(m_StatusData[4] == 1)   // 刀塔反转 M7518
    {
        group_1->button(4)->setChecked(true);
    }
    else
    {
        group_1->button(4)->setChecked(false);
    }


    if(m_StatusData[5] == 1)   // 刀塔缩回到位信号  M7007
    {
        group_1->button(5)->setChecked(true);
    }
    else
    {
        group_1->button(5)->setChecked(false);
    }

    if(m_StatusData[6] == 1)   // 刀塔推出到位信号 M7008
    {
        group_1->button(6)->setChecked(true);
    }
    else
    {
        group_1->button(6)->setChecked(false);
    }

    if(m_StatusData[7] == 1)   // 润滑泵开启状态 M7110
    {
        group_1->button(7)->setChecked(true);
    }
    else
    {
        group_1->button(7)->setChecked(false);
    }

    if(m_StatusData[8] == 0)   // 润滑泵油位过低 M7001（0：报警）
    {
        group_1->button(8)->setChecked(true);
    }
    else
    {
        group_1->button(8)->setChecked(false);
    }

    if(m_StatusData[9] == 1)   // 冷却泵开启状态 M7111
    {
        group_1->button(9)->setChecked(true);
    }
    else
    {
        group_1->button(9)->setChecked(false);
    }

    if(m_StatusData[10] == 0)   // 冷却电机过载 M7000（0：过载）
    {
        group_1->button(10)->setChecked(true);
    }
    else
    {
        group_1->button(10)->setChecked(false);
    }

    if(m_StatusData[11] == 1)   // 液压电机开启状态 M7102
    {
        group_1->button(11)->setChecked(true);
    }
    else
    {
        group_1->button(11)->setChecked(false);
    }

    if(m_StatusData[12] == 1)   // 液压电机过载 M7002
    {
        group_1->button(12)->setChecked(true);
    }
    else
    {
        group_1->button(12)->setChecked(false);
    }

    if(m_StatusData[13] == 1)   // 卡盘夹紧 M7622=1
    {
        group_1->button(13)->setChecked(true);
    }
    else
    {
        group_1->button(13)->setChecked(false);
    }

    if(m_StatusData[14] == 0)   // 卡盘松开 M7622=0
    {
        group_1->button(14)->setChecked(true);
    }
    else
    {
        group_1->button(14)->setChecked(false);
    }

    if(m_StatusData[15] == 0)   // 脚踏开关信号（斜车）M7005（0：踩下；1：松开）
    {
        group_1->button(15)->setChecked(true);
    }
    else
    {
        group_1->button(15)->setChecked(false);
    }

    if(m_StatusData[16] == 1)   // 尾座前进 M7620
    {
        group_1->button(16)->setChecked(true);
    }
    else
    {
        group_1->button(16)->setChecked(false);
    }

    if(m_StatusData[17] == 1)   // 尾座后退 M7621
    {
        group_1->button(17)->setChecked(true);
    }
    else
    {
        group_1->button(17)->setChecked(false);
    }

    if(m_StatusData[18] == 1)   // 排屑电机正转 M7617
    {
        group_1->button(18)->setChecked(true);
    }
    else
    {
        group_1->button(18)->setChecked(false);
    }

    if(m_StatusData[19] == 1)   // 排屑电机反转 M7616
    {
        group_1->button(19)->setChecked(true);
    }
    else
    {
        group_1->button(19)->setChecked(false);
    }


    if(m_StatusData[20] == 1)   // 排屑电机过载 M7003
    {
        group_1->button(20)->setChecked(true);
    }
    else
    {
        group_1->button(20)->setChecked(false);
    }


    if(m_StatusData[21] == 1)   // 急停信号 M7004
    {
        group_1->button(21)->setChecked(true);
    }
    else
    {
        group_1->button(21)->setChecked(false);
    }

    if(m_StatusData[22] == 1)   // X轴正向超程 M121
    {
        group_1->button(22)->setChecked(true);
    }
    else
    {
        group_1->button(22)->setChecked(false);
    }

    if(m_StatusData[23] == 1)   // X轴负向超程 M122
    {
        group_1->button(23)->setChecked(true);
    }
    else
    {
        group_1->button(23)->setChecked(false);
    }

    if(m_StatusData[24] == 1)   // Z轴正向超程 M321
    {
        group_2->button(0)->setChecked(true);
    }
    else
    {
        group_2->button(0)->setChecked(false);
    }

    if(m_StatusData[25] == 1)   // Z轴负向超程 M322
    {
        group_2->button(1)->setChecked(true);
    }
    else
    {
        group_2->button(1)->setChecked(false);
    }

    if(m_StatusData[26] == 1)   // 安全门开启状态 M7112
    {
        group_2->button(1)->setChecked(true);
    }
    else
    {
        group_2->button(1)->setChecked(false);
    }




}

void Frm_Overall_Diagnosis::TimeStart()
{
    timer->start(200);
    qDebug()<<"System_Overall_Diagnosis 触发线程开始";
}

void Frm_Overall_Diagnosis::TimeStop()
{
    timer->stop();
    qDebug()<<"System_Overall_Diagnosis触发线程停止";
}

void Frm_Overall_Diagnosis::AddControlGroup()
{
    group_1 = new QButtonGroup(this);
    group_2 = new QButtonGroup(this);
    group_1->setExclusive(false);    // 设置元素不互斥
    group_2->setExclusive(false);    // 设置元素不互斥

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

void Frm_Overall_Diagnosis::SetPageBackground()  //设置页面背景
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
    for (int i = 0; i < 48; i++)
    {
        if(i < 24)
        {
            m_sysDiagnosis->beginGroup("Overall");
            QString bit_name = m_sysDiagnosis->value(QString("rBtn_ch1_%1").arg(i)).toString();
            group_1->button(i)->setText(bit_name);
            group_1->button(i)->setEnabled(false);
            group_1->button(i)->setStyleSheet(rBtnStyle);
            m_sysDiagnosis->endGroup();
        }
        else
        {
            m_sysDiagnosis->beginGroup("Overall");
            QString bit_name = m_sysDiagnosis->value(QString("rBtn_ch2_%1").arg(i-24)).toString();
            group_2->button(i-24)->setText(bit_name);
            group_2->button(i-24)->setEnabled(false);
            group_2->button(i-24)->setStyleSheet(rBtnStyle);
            m_sysDiagnosis->endGroup();
        }
    }
}

void Frm_Overall_Diagnosis::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    return QWidget::keyPressEvent(event);
}
