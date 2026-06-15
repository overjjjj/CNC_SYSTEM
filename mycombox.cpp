#include "MyCombox.h"
#include <QStyleFactory>
#include <QDebug>


MyCombox::MyCombox(QObject *parent)
{
    this->setStyle(QStyleFactory::create("Windows"));
//    this->installEventFilter(this);
}


void MyCombox::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if (event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return) {
        showPopup();
        return QComboBox::keyPressEvent(event);
    }
    return QWidget::keyPressEvent(event);
}

//void MyCombox::hidePopup() //键盘按下事件
//{
//    qDebug()<< "ComBox触发隐藏";
//    QComboBox::hidePopup();
//    return ;
//}

//void MyCombox::showPopup()
//{
//    QString current_text = this->currentText();
//    QStringList namelist;
//    namelist.clear();
//    QComboBox::clear();
//    namelist.append("1111");
//    QComboBox::addItems(namelist);
//    setCurrentText(current_text);
//    QComboBox::showPopup();

//}

bool MyCombox::eventFilter(QObject *obj, QEvent *event)
{

//    if(obj->objectName() == this->objectName())
//    {
        QKeyEvent *m_Key = static_cast<QKeyEvent*>(event);

        if(m_Key->key() == Qt::Key_Return)
        {
            qDebug()<<"ComBox触发事件过滤";
            this->showPopup();
            return  true;
        }
//    }

    return QWidget::eventFilter(obj,event);
}
