#include "frm_offset_grind_manual.h"
#include "ui_frm_offset_grind_manual.h"

Frm_Offset_Grind_Manual::Frm_Offset_Grind_Manual(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Offset_Grind_Manual)
{
    ui->setupUi(this);
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);

    AddControlList();
    SetPageBackground();

    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
}

Frm_Offset_Grind_Manual::~Frm_Offset_Grind_Manual()
{
    delete ui;
}

void Frm_Offset_Grind_Manual::SelectButtonSlot(QString btnName)
{
    if(btnName == "手动修磨")
    {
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

void Frm_Offset_Grind_Manual::StateRefresh()
{

}

void Frm_Offset_Grind_Manual::TimeStart()
{
    timer->start(200);
    qDebug()<<"Offset_Grind_Manual 触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Offset_Grind_Manual::TimeStop()
{
    timer->stop();
    qDebug()<<"Offset_Grind_Manual 触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Offset_Grind_Manual::AddControlList()
{

    lab_ManualGrindAndPolish << ui->label_34 << ui->label_35 << ui->label_36 << ui->label_37 << ui->label_38 << ui->label_39 << ui->label_40 << ui->label_41 << ui->label_42
                             << ui->label_43 << ui->label_44 << ui->label_45 << ui->label_46 << ui->label_47 << ui->label_48 << ui->label_49 << ui->label_50 << ui->label_51
                             << ui->label_52 << ui->label_53 << ui->label_54 << ui->label_55 << ui->label_56 << ui->label_57 << ui->label_58 << ui->label_59 << ui->label_60
                             << ui->label_61 << ui->label_62 << ui->label_63 << ui->label_64 << ui->label_65 << ui->label_66 << ui->label_67 << ui->label_68 << ui->label_69;

    lineEdit_ManualGrindAndPolish << ui->lineEdit_34 << ui->lineEdit_35 << ui->lineEdit_36 << ui->lineEdit_37 << ui->lineEdit_38 << ui->lineEdit_39 << ui->lineEdit_40
                                  << ui->lineEdit_41 << ui->lineEdit_42 << ui->lineEdit_43 << ui->lineEdit_44 << ui->lineEdit_45 << ui->lineEdit_46 << ui->lineEdit_47
                                  << ui->lineEdit_48 << ui->lineEdit_49 << ui->lineEdit_50 << ui->lineEdit_51 << ui->lineEdit_52 << ui->lineEdit_53 << ui->lineEdit_54
                                  << ui->lineEdit_55 << ui->lineEdit_56 << ui->lineEdit_57 << ui->lineEdit_58 << ui->lineEdit_59 << ui->lineEdit_60 << ui->lineEdit_61
                                  << ui->lineEdit_62 << ui->lineEdit_63 << ui->lineEdit_64 << ui->lineEdit_65 << ui->lineEdit_66 << ui->lineEdit_67 << ui->lineEdit_68
                                  << ui->lineEdit_69;
}

void Frm_Offset_Grind_Manual::SetPageBackground()  //设置页面背景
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


    for (int i = 0; i < lab_ManualGrindAndPolish.size(); i ++)
    {
        lab_ManualGrindAndPolish.at(i)->setStyleSheet(minorFontStyle);
        lab_ManualGrindAndPolish.at(i)->setEnabled(false);
    }

    for (int i = 0; i < lineEdit_ManualGrindAndPolish.size(); i ++)
    {
        lineEdit_ManualGrindAndPolish.at(i)->setStyleSheet(minorFontStyle);
        lineEdit_ManualGrindAndPolish.at(i)->setAlignment(Qt::AlignCenter);
        lineEdit_ManualGrindAndPolish.at(i)->setEnabled(false);
    }

    ui->groupBox_3->setStyleSheet(minorFontStyle);
    ui->groupBox_4->setStyleSheet(minorFontStyle);
    ui->groupBox_5->setStyleSheet(minorFontStyle);
    ui->groupBox_6->setStyleSheet(minorFontStyle);
    ui->groupBox_7->setStyleSheet(minorFontStyle);
    ui->groupBox_8->setStyleSheet(minorFontStyle);
    ui->groupBox_9->setStyleSheet(minorFontStyle);


}
