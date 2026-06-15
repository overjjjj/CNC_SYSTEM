#include "frm_offset_grind_and_polish.h"
#include "ui_frm_offset_grind_and_polish.h"

Frm_Offset_Grind_And_Polish::Frm_Offset_Grind_And_Polish(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Offset_Grind_And_Polish)
{
    ui->setupUi(this);
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);


    AddControlList();
    SetPageBackground();

    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
}

Frm_Offset_Grind_And_Polish::~Frm_Offset_Grind_And_Polish()
{
    delete ui;
}

void Frm_Offset_Grind_And_Polish::SelectButtonSlot(QString btnName)
{
    if(btnName == "自动修磨")
    {
        for (int i = 0; i < lab_AutoGrindAndPolish.size(); i ++)
        {
            lab_AutoGrindAndPolish.at(i)->setEnabled(true);
        }
        for (int i = 0; i < lineEdit_AutoGrindAndPolish.size(); i ++)
        {
            lineEdit_AutoGrindAndPolish.at(i)->setEnabled(true);
        }

        for (int i = 0; i < lab_ManualGrindAndPolish.size(); i ++)
        {
            lab_ManualGrindAndPolish.at(i)->setEnabled(false);
        }
        for (int i = 0; i < lineEdit_ManualGrindAndPolish.size(); i ++)
        {
            lineEdit_ManualGrindAndPolish.at(i)->setEnabled(false);
        }
        if (!lineEdit_AutoGrindAndPolish.isEmpty())
        {
            lineEdit_AutoGrindAndPolish.at(0)->setFocus();
        }
        m_nModelGrindAndPolish = 0;
    }
    if(btnName == "手动修磨")
    {
        for (int i = 0; i < lab_AutoGrindAndPolish.size(); i ++)
        {
            lab_AutoGrindAndPolish.at(i)->setEnabled(false);
        }
        for (int i = 0; i < lineEdit_AutoGrindAndPolish.size(); i ++)
        {
            lineEdit_AutoGrindAndPolish.at(i)->setEnabled(false);
        }

        for (int i = 0; i < lab_ManualGrindAndPolish.size(); i ++)
        {
            lab_ManualGrindAndPolish.at(i)->setEnabled(true);
        }
        for (int i = 0; i < lineEdit_ManualGrindAndPolish.size(); i ++)
        {
            lineEdit_ManualGrindAndPolish.at(i)->setEnabled(true);
        }
        if (!lineEdit_ManualGrindAndPolish.isEmpty())
        {
            lineEdit_ManualGrindAndPolish.at(0)->setFocus();
        }
        m_nModelGrindAndPolish = 1;
    }
    if(btnName == "参数下载")
    {
        if(m_nModelGrindAndPolish == -1)
        {
            emit SendPromptInfo("请先选择修磨方式");
        }
        if(m_nModelGrindAndPolish == 0)
        {
            QString strDownload = "";
            QStringList listTemp;
            listTemp << "P2001" << "P2002" << "P2003" << "P2004" << "P2005" << "P1001" << "P1002" << "P212" << "P215" << "P216"
                     << "P217" << "P218" << "P219" << "P220" << "P221" << "P222" << "P240" << "P241" << "P100" << "P201"
                     << "P202" << "P203" << "P204" << "P205" << "P206" << "P207" << "P208" << "P209" << "P210" << "P211"
                     << "P213" << "P214";

            if(lineEdit_AutoGrindAndPolish.length() == listTemp.length())
            {
                for (int i =0; i < lineEdit_AutoGrindAndPolish.length(); i++)
                {
                    QString temp = lineEdit_AutoGrindAndPolish.at(i)->text().trimmed();
                    strDownload = QString("%1 = %2").arg(temp).arg(listTemp[i]);
                    emit SendData(strDownload.toLatin1(),"PMAC_CommOffsetGrindAndPolish");
                }
            }
            else
            {
                emit SendPromptInfo("修磨参数内部错误，请联系软件工程师修改");
            }
        }
        if(m_nModelGrindAndPolish == 1)
        {
            QString strDownload = "";
            QStringList listTemp;
            listTemp << "P2001" << "P2002" << "P2003" << "P2004" << "P2005" << "P100" << "P101" << "P102" << "P103" << "P104"
                     << "P105" << "P106" << "P107" << "P108" << "P109" << "P110" << "P111" << "P112" << "P113" << "P114"
                     << "P115" << "P116" << "P117" << "P118" << "P119" << "P120" << "P121" << "P122" << "P123" << "P124"
                     << "P125" << "P126" << "P127" << "P128" << "P129" << "P130";

            if(lineEdit_ManualGrindAndPolish.length() == listTemp.length())
            {
                for (int i =0; i < lineEdit_ManualGrindAndPolish.length(); i++)
                {
                    QString temp = lineEdit_ManualGrindAndPolish.at(i)->text().trimmed();
                    strDownload = QString("%1 = %2").arg(temp).arg(listTemp[i]);
                    emit SendData(strDownload.toLatin1(),"PMAC_CommOffsetGrindAndPolish");
                }
            }
            else
            {
                emit SendPromptInfo("修磨参数内部错误，请联系软件工程师修改");
            }
        }
    }
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "刀偏";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Offset_Grind_And_Polish::StateRefresh()
{

}


void Frm_Offset_Grind_And_Polish::TimeStart()
{
    timer->start(200);
    qDebug()<<"Offset_Grind_And_Polish 触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Offset_Grind_And_Polish::TimeStop()
{
    timer->stop();
    qDebug()<<"Offset_Grind_And_Polish 触发线程停止";
    emit SendPromptInfo("");
}
void Frm_Offset_Grind_And_Polish::AddControlList()
{
    lab_AutoGrindAndPolish  << ui->label_1 << ui->label_2 << ui->label_3 << ui->label_4 << ui->label_5 << ui->label_6 << ui->label_7 << ui->label_8 << ui->label_9 << ui->label_10
                            << ui->label_11 << ui->label_12 << ui->label_13 << ui->label_14 << ui->label_15 << ui->label_16 << ui->label_17 << ui->label_18 << ui->label_19
                            << ui->label_20 << ui->label_21 << ui->label_22 << ui->label_23 << ui->label_24 << ui->label_25 << ui->label_26 << ui->label_27 << ui->label_28
                            << ui->label_29 << ui->label_30 << ui->label_31 << ui->label_32;

    lineEdit_AutoGrindAndPolish  << ui->lineEdit_1 << ui->lineEdit_2 << ui->lineEdit_3 << ui->lineEdit_4 << ui->lineEdit_5 << ui->lineEdit_6 << ui->lineEdit_7 << ui->lineEdit_8
                                 << ui->lineEdit_9 << ui->lineEdit_10 << ui->lineEdit_11 << ui->lineEdit_12 << ui->lineEdit_13 << ui->lineEdit_14 << ui->lineEdit_15
                                 << ui->lineEdit_16 << ui->lineEdit_17 << ui->lineEdit_18 << ui->lineEdit_19 << ui->lineEdit_20 << ui->lineEdit_21 << ui->lineEdit_22
                                 << ui->lineEdit_23 << ui->lineEdit_24 << ui->lineEdit_25 << ui->lineEdit_26 << ui->lineEdit_27 << ui->lineEdit_28 << ui->lineEdit_29
                                 << ui->lineEdit_30 << ui->lineEdit_31 << ui->lineEdit_32;
}

void Frm_Offset_Grind_And_Polish::SetPageBackground()  //设置页面背景
{
    m_sysParameter->beginGroup("system");
    QString subPageGroundColor = m_sysParameter->value("subPageGroundColor").toString();
    QString titleBarGroundColor = m_sysParameter->value("titleBarGroundColor").toString();
    QString fontColor = m_sysParameter->value("fontColor").toString();
    QString fontName = m_sysParameter->value("fontName").toString();
    QString fontLargeColor = m_sysParameter->value("fontLargeColor").toString();
    int fontMinor = m_sysParameter->value("fontMinor").toInt();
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

    QString minorFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                    .arg(fontLargeColor).arg(fontName).arg(fontMinor);

    this->setStyleSheet(subPageStyle);

    for (int i = 0; i < lab_AutoGrindAndPolish.size(); i ++)
    {
        lab_AutoGrindAndPolish.at(i)->setStyleSheet(minorFontStyle);
        lab_AutoGrindAndPolish.at(i)->setEnabled(false);
    }

    for (int i = 0; i < lab_ManualGrindAndPolish.size(); i ++)
    {
        lab_ManualGrindAndPolish.at(i)->setStyleSheet(minorFontStyle);
        lab_ManualGrindAndPolish.at(i)->setEnabled(false);
    }

    for (int i = 0; i < lineEdit_AutoGrindAndPolish.size(); i ++)
    {
        lineEdit_AutoGrindAndPolish.at(i)->setStyleSheet(minorFontStyle);
        lineEdit_AutoGrindAndPolish.at(i)->setAlignment(Qt::AlignCenter);
        lineEdit_AutoGrindAndPolish.at(i)->setEnabled(false);
    }

    for (int i = 0; i < lineEdit_ManualGrindAndPolish.size(); i ++)
    {
        lineEdit_ManualGrindAndPolish.at(i)->setStyleSheet(minorFontStyle);
        lineEdit_ManualGrindAndPolish.at(i)->setAlignment(Qt::AlignCenter);
        lineEdit_ManualGrindAndPolish.at(i)->setEnabled(false);
    }

    ui->groupBox_1->setStyleSheet(minorFontStyle);
    ui->groupBox_2->setStyleSheet(minorFontStyle);
    ui->groupBox_10->setStyleSheet(minorFontStyle);


}

