#include "frm_sys_advanced_debug.h"
#include "ui_frm_sys_advanced_debug.h"

Frm_Sys_Advanced_Debug::Frm_Sys_Advanced_Debug(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Advanced_Debug)
{
    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    SetPageBackground();
}

Frm_Sys_Advanced_Debug::~Frm_Sys_Advanced_Debug()
{
    delete ui;
}

void Frm_Sys_Advanced_Debug::SelectButtonSlot(QString btnName)
{
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_bSysAdvancedDebuging = false;
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Sys_Advanced_Debug::StateRefresh()
{

}

void Frm_Sys_Advanced_Debug::TimeStart()
{
    timer->start(200);
    qDebug()<<"system_Advanced_Debug 触发线程开始";
}

void Frm_Sys_Advanced_Debug::TimeStop()
{
    timer->stop();
    qDebug()<<"system_Advanced_Debug 触发线程停止";
}

void Frm_Sys_Advanced_Debug::SetPageBackground()  //设置页面背景
{
    m_sysParameter->beginGroup("system");
    QString subPageGroundColor = m_sysParameter->value("subPageGroundColor").toString();
    QString titleBarGroundColor = m_sysParameter->value("titleBarGroundColor").toString();
    QString btnGroundColor = m_sysParameter->value("btnGroundColor").toString();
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

    QString textEditStyle = QString("background-color: %1;color: %2; font-family: %3; font-size: %4pt;")\
                                     .arg(btnGroundColor).arg(fontLargeColor).arg(fontName).arg(fontMedium);

    this->setStyleSheet(subPageStyle);
    ui->textEdit_Output->setStyleSheet(textEditStyle);
    ui->lineEdit_Input->setStyleSheet(mediumFontStyle);
    ui->groupBox->setStyleSheet(mediumFontStyle);
}

void Frm_Sys_Advanced_Debug::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key() == Qt::Key_Return)
    {
        qDebug()<<"触发回车";
        if(MainWindow::PMAC_IsConnect )
        {
//            while(MainWindow::m_bPMAC_InCommunication)
//            {
//                QApplication::processEvents();
//            }
//            MainWindow::m_bPMAC_InCommunication = true;
            QString temp = "CLOSE " + ui->lineEdit_Input->text();
            if(temp == NULL)
            {
                return;
            }
            m_strSendCmdCurrent = temp;
//            MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommSysAdvancedDebug;
            emit SendData(temp.toLatin1(),"PMAC_CommSysAdvancedDebug");
        }
    }
    return QWidget::keyPressEvent(event);
}

void Frm_Sys_Advanced_Debug::ReceiveData(QString strRecv)
{
    QString Write = strRecv;
    // 先保存当前的文字颜色
    auto cur_text_color = ui->textEdit_Output->textColor();

    // 设置输入行要使用的颜色红色
    ui->textEdit_Output->setTextColor(Qt::yellow);

    // 写入输入
    ui->textEdit_Output->append(m_strSendCmdCurrent);

    // 最后恢复原来的颜色
    ui->textEdit_Output->setTextColor(cur_text_color);

    qDebug()<<"PMAC_CommSysAdvancedDebug Write Recv = " << Write;
    ui->textEdit_Output->append(Write);
    return;
}


void Frm_Sys_Advanced_Debug::on_btn_Sign_Exclamation_clicked()  // !
{
    QString temp = ui->lineEdit_Input->text();
    temp += "!";
    ui->lineEdit_Input->setText(temp);
}

void Frm_Sys_Advanced_Debug::on_btn_Sign_At_clicked() // @
{
    QString temp = ui->lineEdit_Input->text();
    temp += "@";
    ui->lineEdit_Input->setText(temp);
}

void Frm_Sys_Advanced_Debug::on_btn_Sign_Hsah_clicked() // #
{
    QString temp = ui->lineEdit_Input->text();
    temp += "#";
    ui->lineEdit_Input->setText(temp);
}

void Frm_Sys_Advanced_Debug::on_btn_Sign_Dollar_clicked()  // $
{
    QString temp = ui->lineEdit_Input->text();
    temp += "$";
    ui->lineEdit_Input->setText(temp);
}

void Frm_Sys_Advanced_Debug::on_btn_Sign_Percent_clicked() // %
{
    QString temp = ui->lineEdit_Input->text();
    temp += "%";
    ui->lineEdit_Input->setText(temp);
}

void Frm_Sys_Advanced_Debug::on_btn_Sign_Caret_clicked() // ^
{
    QString temp = ui->lineEdit_Input->text();
    temp += "^";
    ui->lineEdit_Input->setText(temp);
}

void Frm_Sys_Advanced_Debug::on_btn_Sign_Ampersand_clicked() // &
{
    QString temp = ui->lineEdit_Input->text();
    temp += "&";
    ui->lineEdit_Input->setText(temp);
}

void Frm_Sys_Advanced_Debug::on_btn_Sign_Asterisk_clicked() // *
{
    QString temp = ui->lineEdit_Input->text();
    temp += "*";
    ui->lineEdit_Input->setText(temp);
}

void Frm_Sys_Advanced_Debug::on_btn_Sign_Open_Parenthesis_clicked() // (
{
    QString temp = ui->lineEdit_Input->text();
    temp += "(";
    ui->lineEdit_Input->setText(temp);
}

void Frm_Sys_Advanced_Debug::on_btn_Sign_Close_Parenthesis_clicked() // )
{
    QString temp = ui->lineEdit_Input->text();
    temp += ")";
    ui->lineEdit_Input->setText(temp);
}
