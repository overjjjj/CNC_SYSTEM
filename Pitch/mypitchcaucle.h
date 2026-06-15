#ifndef MYPITCHCAUCLE_H
#define MYPITCHCAUCLE_H

#include <QObject>
#include <QList>
#include <qmath.h>
#include <QFile>
#include <QIODevice>
#include <QTextStream>
#include <QDebug>
#include <QFileDialog>



class MyPitchCaucle : public QObject
{
    Q_OBJECT
public:
    explicit MyPitchCaucle(QObject *parent = nullptr);

    QList<double> AdjustPitch(QList<double> Pos_Org,QList<double> Pitch_Org);


public:
    //加载螺距补偿文件并计算
    void CauclePitch(const QString & Path_Pitch,int Axes);

    //获取螺补指令
    QList<QString> MakeUpCmd_Pitch();

    void SavePitchFile(const QString path_File, int AxesId);

signals:


private:

    QList<int> CaucleIndexByPos(QList<double> PosBuf);




    QList<int> m_Index;

};

#endif // MYPITCHCAUCLE_H
