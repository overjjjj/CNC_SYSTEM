#include "frm_sys_position_diagnosis.h"
#include "ui_frm_sys_position_diagnosis.h"

Frm_Sys_Position_Diagnosis::Frm_Sys_Position_Diagnosis(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Position_Diagnosis)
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

Frm_Sys_Position_Diagnosis::~Frm_Sys_Position_Diagnosis()
{
    delete ui;
}

void Frm_Sys_Position_Diagnosis::SelectButtonSlot(QString btnName)
{
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_nWidghtIndexNow = 5;
    }
}

void Frm_Sys_Position_Diagnosis::StateRefresh()
{

}

void Frm_Sys_Position_Diagnosis::TimeStart()
{
    timer->start(200);
    qDebug()<<"System_Position_Diagnosis触发线程开始";
}

void Frm_Sys_Position_Diagnosis::TimeStop()
{
    timer->stop();
    qDebug()<<"System_Position_Diagnosis触发线程停止";
}

void Frm_Sys_Position_Diagnosis::AddControlGroup()
{
    //添加控件组
    ButtonGroup = new QButtonGroup(this);
    ButtonGroup->setExclusive(false);  // 设置元素不互斥

    ButtonGroup->addButton(ui->rBtn_Pt_00,0);
    ButtonGroup->addButton(ui->rBtn_Pt_01,1);
    ButtonGroup->addButton(ui->rBtn_Pt_02,2);
    ButtonGroup->addButton(ui->rBtn_Pt_03,3);
    ButtonGroup->addButton(ui->rBtn_Pt_04,4);
    ButtonGroup->addButton(ui->rBtn_Pt_05,5);
    ButtonGroup->addButton(ui->rBtn_Pt_06,6);
    ButtonGroup->addButton(ui->rBtn_Pt_07,7);
    ButtonGroup->addButton(ui->rBtn_Pt_08,8);
    ButtonGroup->addButton(ui->rBtn_Pt_09,9);
    ButtonGroup->addButton(ui->rBtn_Pt_10,10);
    ButtonGroup->addButton(ui->rBtn_Pt_11,11);
    ButtonGroup->addButton(ui->rBtn_Pt_12,12);
    ButtonGroup->addButton(ui->rBtn_Pt_13,13);
    ButtonGroup->addButton(ui->rBtn_Pt_14,14);
    ButtonGroup->addButton(ui->rBtn_Pt_15,15);
    ButtonGroup->addButton(ui->rBtn_Pt_16,16);
    ButtonGroup->addButton(ui->rBtn_Pt_17,17);
    ButtonGroup->addButton(ui->rBtn_Pt_18,18);
    ButtonGroup->addButton(ui->rBtn_Pt_19,19);
    ButtonGroup->addButton(ui->rBtn_Pt_20,20);
    ButtonGroup->addButton(ui->rBtn_Pt_21,21);
    ButtonGroup->addButton(ui->rBtn_Pt_22,22);
    ButtonGroup->addButton(ui->rBtn_Pt_23,23);
}

void Frm_Sys_Position_Diagnosis::SetPageBackground()  //设置页面背景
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

    int font_px = fontMedium*4/3;
    QString rBtnStyle = QString("QRadioButton::indicator:unchecked{background-color:white;}\
                                 QRadioButton::indicator:checked{background-color:green;}\
                                 QRadioButton::indicator {width:%1px;height:%2px;border-radius:7px}\
                                 QRadioButton{color: %3; font-family: %4; font-size: %5pt;}")\
                                 .arg(font_px).arg(font_px).arg(fontLargeColor).arg(fontName).arg(fontMedium);
    for (int i = 0; i < 24; i++)
    {
        m_sysDiagnosis->beginGroup("position");
        QString _name = m_sysDiagnosis->value(QString("POSN%1_name").arg(i)).toString();
        m_sysDiagnosis->endGroup();
        ButtonGroup->button(i)->setStyleSheet(rBtnStyle);
        ButtonGroup->button(i)->setEnabled(false);
        ButtonGroup->button(i)->setText(_name);
    }
}

void Frm_Sys_Position_Diagnosis::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    return QWidget::keyPressEvent(event);
}
