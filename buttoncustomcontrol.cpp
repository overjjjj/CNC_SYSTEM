#include "buttoncustomcontrol.h"
#include "ui_buttoncustomcontrol.h"
#include <QBoxLayout>
#include <QPixmap>

ButtonCustomControl::ButtonCustomControl(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ButtonCustomControl)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);
    ui->horizontalLayout->setDirection(QBoxLayout::TopToBottom);
    ui->horizontalLayout->setSpacing(1);
    ui->horizontalLayout->setContentsMargins(4, 4, 4, 4);

    ui->lab_Picture->setAlignment(Qt::AlignCenter);
    ui->lab_Picture->setMinimumHeight(26);
    ui->lab_Picture->setMaximumHeight(32);
    ui->lab_Picture->setStyleSheet("background-color: transparent; border: none;");

    ui->lab_Name->setAlignment(Qt::AlignCenter);
    ui->lab_Name->setWordWrap(true);
    ui->lab_Name->setMinimumHeight(20);
    ui->lab_Name->setStyleSheet("background-color: transparent; border: none;");
}

ButtonCustomControl::~ButtonCustomControl()
{
    delete ui;
}

void ButtonCustomControl::mousePressEvent(QMouseEvent *event)//鼠标按下事件
{
    if(event->button() == Qt::LeftButton)
    {
        QString lab_name = ui->lab_Name->text();
        if(lab_name == "00-left-arrow" )
        {
            emit LeftArrowSignal();
        }
        else if(lab_name == "00-right-arrow")
        {
            emit RightArrowSignal();
        }
        else if(lab_name == "帮助" || lab_name == "位置" || lab_name == "程序"
             || lab_name == "偏置" || lab_name == "系统" || lab_name == "报警"
             || lab_name == "图形")
        {
            emit RightButtonSignal();
        }
        else
        {
            emit CustomControlSignal(lab_name);
        }
    }
    else
    {
        qDebug()<<"right button pressed";
    }
    return ;
}

void ButtonCustomControl::SetCustomControl(QString labPicture, QString labName)
{
   m_labPicture = labPicture;
   ui->lab_Picture->setStyleSheet("background-color: transparent; border: none;");

   if(labPicture == "00-left-arrow" || labPicture == "00-right-arrow")
   {
       ui->lab_Name->setText(labPicture);
       ui->lab_Name->setFixedSize(0,0);
       ui->lab_Picture->setMinimumHeight(44);
       ui->lab_Picture->setMaximumHeight(60);
   }
   else
   {
       ui->lab_Name->setMinimumSize(0, 0);
       ui->lab_Name->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
       ui->lab_Name->setAlignment(Qt::AlignCenter);
       QString style;
       if(labName.length() >= 5)
       {
           style = QString("background-color: transparent; border: none; font-size: 9pt; font-weight: 600;");
       }
       else if(labName.length() >= 3)
       {
           style = QString("background-color: transparent; border: none; font-size: 10pt; font-weight: 600;");
       }
       else
       {
           style = QString("background-color: transparent; border: none; font-size: 11pt; font-weight: 600;");
       }
       ui->lab_Name->setStyleSheet(style);
       ui->lab_Name->setWordWrap(true);
       ui->lab_Name->setText(labName);
       if(height() >= 72)
       {
           ui->lab_Picture->setMinimumHeight(30);
           ui->lab_Picture->setMaximumHeight(34);
       }
       else
       {
           ui->lab_Picture->setMinimumHeight(20);
           ui->lab_Picture->setMaximumHeight(24);
       }
//       ui->lab_Name->setAlignment(Qt::AlignCenter);
   }
   UpdatePicture();
}

/**********************
 * 功能：用于触发点击事件（替换鼠标点击事件）
**********************/
void ButtonCustomControl::SetEmitEven()
{
    QString lab_name = ui->lab_Name->text();
    if(lab_name == "00-left-arrow" )
    {
        emit LeftArrowSignal();
    }
    else if(lab_name == "00-right-arrow")
    {
        emit RightArrowSignal();
    }
    else if(lab_name == "帮助" || lab_name == "位置" || lab_name == "程序"
         || lab_name == "偏置" || lab_name == "系统" || lab_name == "报警"
         || lab_name == "图形")
    {
        emit RightButtonSignal();
    }
    else
    {
        emit CustomControlSignal(lab_name);
    }
}

void ButtonCustomControl::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    UpdatePicture();
}

void ButtonCustomControl::UpdatePicture()
{
    QString pictureName = m_labPicture.trimmed().isEmpty() ? "00-blank" : m_labPicture;
    QPixmap pixmap(QString("./images/1920/%1.png").arg(pictureName));
    if(pixmap.isNull())
    {
        ui->lab_Picture->clear();
        return;
    }

    int targetWidth = qMax(16, ui->lab_Picture->width() - 4);
    int targetHeight = qMax(16, ui->lab_Picture->height() - 2);
    ui->lab_Picture->setPixmap(pixmap.scaled(targetWidth, targetHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

