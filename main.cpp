#include "mainwindow.h"

#include <QApplication>
//#include <qtranslator.h>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

//    QTranslator qttranslator(0);
//    qttranslator.load("qt_zh_CN",".");
//    a.installTranslator(&qttranslator);
    return a.exec();
}
