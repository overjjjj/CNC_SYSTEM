#include "mypitchcaucle.h"
#include "myglobalvaldef.h"

MyPitchCaucle::MyPitchCaucle(QObject *parent) : QObject(parent)
{

}

void MyPitchCaucle::CauclePitch(const QString &Path_Pitch, int Axes)
{

    QFile file(Path_Pitch);

    double m_StartPos = 0.0;
    double m_EndPos = 0.0;
    double m_Distance = 0.0;

    double m_BackLash = 0.0;

    int m_PosNum = 0;

    QList<double> m_Pos;

    QList<double> m_Pitch;

    if(file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&file);

        int lineNum = 0;



        m_Pos.clear();

        m_Pitch.clear();

        while (!in.atEnd()) {


            QString m_Str_Line = in.readLine();

            if(m_Str_Line.size() > 0)
            {
                m_Str_Line = m_Str_Line.simplified();

                QStringList str_Buf;

                QString str_buf2;

                if(lineNum == 6)
                {
                    str_Buf = m_Str_Line.split(" ");
                    str_buf2 = str_Buf.at(1);

                    m_StartPos = str_buf2.toDouble();

                    MyGlobalValDef::g_StartPos_Pitch[Axes - 1] = m_StartPos;

                    MyGlobalValDef::g_StartPos_PreParam_Pitch[Axes - 1] = m_StartPos;

                }

                if(lineNum == 7)
                {
                    str_Buf = m_Str_Line.split(" ");
                    str_buf2 = str_Buf.at(1);

                    m_EndPos = str_buf2.toDouble();

                    MyGlobalValDef::g_EndPos_Pitch[Axes - 1] = m_EndPos;

                    MyGlobalValDef::g_EndPos_PreParam_Pitch[Axes - 1] = m_EndPos;

                }

                if(lineNum == 8)
                {
                    str_Buf = m_Str_Line.split(" ");
                    str_buf2 = str_Buf.at(1);

                    m_Distance = str_buf2.toDouble();

                    MyGlobalValDef::g_InterV_Pitch[Axes - 1] = m_Distance;

                    MyGlobalValDef::g_DistVal_PreParam_Pitch[Axes -1] = m_Distance;

                    m_PosNum = fabs(m_EndPos - m_StartPos)/m_Distance;

                    m_PosNum +=1;

                }

                if(lineNum == 9)
                {
                    str_Buf = m_Str_Line.split(" ");
                    str_buf2 = str_Buf.at(1);

                    m_BackLash = str_buf2.toDouble();

                    MyGlobalValDef::g_BackLash_Pitch[Axes - 1] = m_BackLash;
                }



                if((lineNum > 12) && (lineNum < 12+m_PosNum+1))
                {
                    str_Buf = m_Str_Line.split(" ");

                    QString str_Split = str_Buf.at(1);

                    m_Pos.append(str_Split.toDouble());

                    str_Split = str_Buf.at(2);

                    m_Pitch.append(str_Split.toDouble());
                }


                lineNum++;
            }


        }

        file.close();
    }

    if(!m_Pos.isEmpty())
    {
        MyGlobalValDef::g_PosOrig_Pitch[Axes -1] = m_Pos;

        MyGlobalValDef::g_PosBufOrig_Pitch[Axes - 1] = m_Pos;

    }
    if(!m_Pitch.isEmpty())
    {
        MyGlobalValDef::g_offsetOrig_Pitch[Axes -1] = m_Pitch;

        MyGlobalValDef::g_offsetBufOrig_Pitch[Axes - 1] = m_Pitch;


    }


}

QList<QString> MyPitchCaucle::MakeUpCmd_Pitch()
{
    QList<QString> str_MackCmd;
    str_MackCmd.clear();
    QString str_LineCmd;

    str_MackCmd.clear();

    if((MyGlobalValDef::g_offsetSort_Pitch[0].isEmpty()) &&
            (MyGlobalValDef::g_offsetSort_Pitch[1].isEmpty())&&
            (MyGlobalValDef::g_offsetSort_Pitch[2].isEmpty())&&
            (MyGlobalValDef::g_offsetSort_Pitch[3].isEmpty())&&
            (MyGlobalValDef::g_offsetSort_Pitch[4].isEmpty())&&
            (MyGlobalValDef::g_offsetSort_Pitch[5].isEmpty()))
    {
        return str_MackCmd;
    }

    str_LineCmd = "I51=0";
    str_MackCmd.append(str_LineCmd);

    str_LineCmd = "&1 DEL LOOK";
    str_MackCmd.append(str_LineCmd);
    str_LineCmd = "&1 DEL CCBUF";
    str_MackCmd.append(str_LineCmd);
    str_LineCmd = "&1 DEL ROT";
    str_MackCmd.append(str_LineCmd);
    str_LineCmd = "&1 DEL TBUF";
    str_MackCmd.append(str_LineCmd);

    bool exit_X(false),exit_Y(false),exit_Z(false),exit_A(false),exit_B(false),exit_C(false);

    if(!MyGlobalValDef::g_offsetSort_Pitch[0].isEmpty())
    {
        str_LineCmd = "#1 DEL COMP";
        str_MackCmd.append(str_LineCmd);

        exit_X = true;
    }

    if(!MyGlobalValDef::g_offsetSort_Pitch[1].isEmpty())
    {
        str_LineCmd = "#2 DEL COMP";
        str_MackCmd.append(str_LineCmd);
        exit_Y = true;
    }

    if(!MyGlobalValDef::g_offsetSort_Pitch[2].isEmpty())
    {
        str_LineCmd = "#3 DEL COMP";
        str_MackCmd.append(str_LineCmd);
        exit_Z = true;
    }

    if(!MyGlobalValDef::g_offsetSort_Pitch[3].isEmpty())
    {
        str_LineCmd = "#4 DEL COMP";
        str_MackCmd.append(str_LineCmd);
        exit_A = true;
    }

    if(!MyGlobalValDef::g_offsetSort_Pitch[4].isEmpty())
    {
        str_LineCmd = "#5 DEL COMP";
        str_MackCmd.append(str_LineCmd);
        exit_B = true;
    }

    if(!MyGlobalValDef::g_offsetSort_Pitch[5].isEmpty())
    {
        str_LineCmd = "#6 DEL COMP";
        str_MackCmd.append(str_LineCmd);
        exit_C = true;
    }

    if(exit_C)
    {
        str_LineCmd = "#6 DEF COMP "+ QString::number(MyGlobalValDef::g_offsetSort_Pitch[5].size()) + "," +QString::number(MyGlobalValDef::g_offsetSort_Pitch[5].size()*MyGlobalValDef::g_InterV_Pitch[5]*MyGlobalValDef::g_Pulse_Equilva[5],'f',0);
        str_MackCmd.append(str_LineCmd);
        for(int i = 0; i < MyGlobalValDef::g_offsetSort_Pitch[5].size();i++)
        {
            if(MyGlobalValDef::g_LaserType_PreParam_Pitch[5] == 1)
            {
                str_LineCmd = QString::number((-1)*(MyGlobalValDef::g_Pulse_Equilva[5]*MyGlobalValDef::g_offsetSort_Pitch[5].at(i) - MyGlobalValDef::g_ZeroPosOffSet[5])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }
            else {
                str_LineCmd = QString::number((1)*(MyGlobalValDef::g_Pulse_Equilva[5]*MyGlobalValDef::g_offsetSort_Pitch[5].at(i) - MyGlobalValDef::g_ZeroPosOffSet[5])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }

            str_MackCmd.append(str_LineCmd);
        }

    }

    if(exit_B)
    {
        str_LineCmd = "#5 DEF COMP "+ QString::number(MyGlobalValDef::g_offsetSort_Pitch[4].size()) + "," +QString::number(MyGlobalValDef::g_offsetSort_Pitch[4].size()*MyGlobalValDef::g_InterV_Pitch[4]*MyGlobalValDef::g_Pulse_Equilva[4],'f',0);
        str_MackCmd.append(str_LineCmd);
        for(int i = 0; i < MyGlobalValDef::g_offsetSort_Pitch[4].size();i++)
        {
            if(MyGlobalValDef::g_LaserType_PreParam_Pitch[4] == 1)
            {
                str_LineCmd = QString::number((-1)*MyGlobalValDef::g_Pulse_Equilva[4]*(MyGlobalValDef::g_offsetSort_Pitch[4].at(i) - MyGlobalValDef::g_ZeroPosOffSet[4])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }
            else {
                str_LineCmd = QString::number((1)*MyGlobalValDef::g_Pulse_Equilva[4]*(MyGlobalValDef::g_offsetSort_Pitch[4].at(i) - MyGlobalValDef::g_ZeroPosOffSet[4])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }

            str_MackCmd.append(str_LineCmd);
        }

    }

    if(exit_A)
    {
        str_LineCmd = "#4 DEF COMP "+ QString::number(MyGlobalValDef::g_offsetSort_Pitch[3].size()) + "," +QString::number(MyGlobalValDef::g_offsetSort_Pitch[3].size()*MyGlobalValDef::g_InterV_Pitch[3]*MyGlobalValDef::g_Pulse_Equilva[3],'f',0);
        str_MackCmd.append(str_LineCmd);
        for(int i = 0; i < MyGlobalValDef::g_offsetSort_Pitch[3].size();i++)
        {
            if(MyGlobalValDef::g_LaserType_PreParam_Pitch[3] == 1)
            {
                str_LineCmd = QString::number((-1)*MyGlobalValDef::g_Pulse_Equilva[3]*(MyGlobalValDef::g_offsetSort_Pitch[3].at(i) - MyGlobalValDef::g_ZeroPosOffSet[3])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }
            else {
                str_LineCmd = QString::number((1)*MyGlobalValDef::g_Pulse_Equilva[3]*(MyGlobalValDef::g_offsetSort_Pitch[3].at(i) - MyGlobalValDef::g_ZeroPosOffSet[3])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }

            str_MackCmd.append(str_LineCmd);
        }

    }

    if(exit_Z)
    {
        str_LineCmd = "#3 DEF COMP "+ QString::number(MyGlobalValDef::g_offsetSort_Pitch[2].size()) + "," +QString::number((MyGlobalValDef::g_offsetSort_Pitch[2].size())*MyGlobalValDef::g_InterV_Pitch[2]*MyGlobalValDef::g_Pulse_Equilva[2],'f',0);
        str_MackCmd.append(str_LineCmd);
        for(int i = 0; i < MyGlobalValDef::g_offsetSort_Pitch[2].size();i++)
        {
            if(MyGlobalValDef::g_LaserType_PreParam_Pitch[2] == 1)
            {
                str_LineCmd = QString::number((-1)*MyGlobalValDef::g_Pulse_Equilva[2]*(MyGlobalValDef::g_offsetSort_Pitch[2].at(i) -  MyGlobalValDef::g_ZeroPosOffSet[2])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }
            else {
                str_LineCmd = QString::number((1)*MyGlobalValDef::g_Pulse_Equilva[2]*(MyGlobalValDef::g_offsetSort_Pitch[2].at(i) -  MyGlobalValDef::g_ZeroPosOffSet[2])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }

            str_MackCmd.append(str_LineCmd);
        }

        str_LineCmd = QString("0");

        str_MackCmd.append(str_LineCmd);

    }

    if(exit_Y)
    {
        str_LineCmd = "#2 DEF COMP "+ QString::number(MyGlobalValDef::g_offsetSort_Pitch[1].size()) + "," +QString::number(MyGlobalValDef::g_offsetSort_Pitch[1].size()*MyGlobalValDef::g_InterV_Pitch[1]*MyGlobalValDef::g_Pulse_Equilva[1],'f',0);
        str_MackCmd.append(str_LineCmd);
        for(int i = 0; i < MyGlobalValDef::g_offsetSort_Pitch[1].size();i++)
        {
            if(MyGlobalValDef::g_LaserType_PreParam_Pitch[1] == 1)
            {
                str_LineCmd = QString::number((-1)*MyGlobalValDef::g_Pulse_Equilva[1]*(MyGlobalValDef::g_offsetSort_Pitch[1].at(i) - MyGlobalValDef::g_ZeroPosOffSet[1])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }
            else {
                str_LineCmd = QString::number((1)*MyGlobalValDef::g_Pulse_Equilva[1]*(MyGlobalValDef::g_offsetSort_Pitch[1].at(i) -  MyGlobalValDef::g_ZeroPosOffSet[1])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }

            str_MackCmd.append(str_LineCmd);
        }

    }


    if(exit_X)
    {
        str_LineCmd = "#1 DEF COMP "+ QString::number(MyGlobalValDef::g_offsetSort_Pitch[0].size()) + "," +QString::number(MyGlobalValDef::g_offsetSort_Pitch[0].size()*MyGlobalValDef::g_InterV_Pitch[0]*MyGlobalValDef::g_Pulse_Equilva[0],'f',0);
        str_MackCmd.append(str_LineCmd);
        for(int i = 0; i < MyGlobalValDef::g_offsetSort_Pitch[0].size();i++)
        {
            if(MyGlobalValDef::g_LaserType_PreParam_Pitch[0] == 1)
            {
                str_LineCmd = QString::number((-1)*MyGlobalValDef::g_Pulse_Equilva[0]*(MyGlobalValDef::g_offsetSort_Pitch[0].at(i) - MyGlobalValDef::g_ZeroPosOffSet[0])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }
            else {
                str_LineCmd = QString::number((1)*MyGlobalValDef::g_Pulse_Equilva[0]*(MyGlobalValDef::g_offsetSort_Pitch[0].at(i) - MyGlobalValDef::g_ZeroPosOffSet[0])/(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0),'f',0);
            }

            str_MackCmd.append(str_LineCmd);
        }
    }
    str_LineCmd = "I51=1";
    str_MackCmd.append(str_LineCmd);

    if(exit_X)
    {
        double val_I186 = MyGlobalValDef::g_BackLash_Pitch[0] * MyGlobalValDef::g_Pulse_Equilva[0] /(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0);

        str_LineCmd = "I186=" + QString::number(val_I186,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I185 = fabs(val_I186 * 10000.0);

        str_LineCmd = "I185=" + QString::number(val_I185,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I187 = MyGlobalValDef::g_BackLash_x87 * MyGlobalValDef::g_Pulse_Equilva[0]/MyGlobalValDef::g_Ctr_Card_Pitch;

        str_LineCmd = "I187=" + QString::number(val_I187,'f',0);

        str_MackCmd.append(str_LineCmd);
    }

    if(exit_Y)
    {
        double val_I286 = MyGlobalValDef::g_BackLash_Pitch[1] * MyGlobalValDef::g_Pulse_Equilva[1] /(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0);

        str_LineCmd = "I286=" + QString::number(val_I286,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I285 = fabs(val_I286 * 10000.0);

        str_LineCmd = "I285=" + QString::number(val_I285,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I287 = MyGlobalValDef::g_BackLash_x87 * MyGlobalValDef::g_Pulse_Equilva[1]/MyGlobalValDef::g_Ctr_Card_Pitch;

        str_LineCmd = "I287=" + QString::number(val_I287,'f',0);

        str_MackCmd.append(str_LineCmd);
    }

    if(exit_Z)
    {
        double val_I386 = MyGlobalValDef::g_BackLash_Pitch[2] * MyGlobalValDef::g_Pulse_Equilva[2] /(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0);

        str_LineCmd = "I386=" + QString::number(val_I386,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I385 = fabs(val_I386 * 10000.0);

        str_LineCmd = "I385=" + QString::number(val_I385,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I387 = MyGlobalValDef::g_BackLash_x87 * MyGlobalValDef::g_Pulse_Equilva[2]/MyGlobalValDef::g_Ctr_Card_Pitch;

        str_LineCmd = "I387=" + QString::number(val_I387,'f',0);

        str_MackCmd.append(str_LineCmd);
    }

    if(exit_A)
    {
        double val_I486 = MyGlobalValDef::g_BackLash_Pitch[3] * MyGlobalValDef::g_Pulse_Equilva[3] /(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0);

        str_LineCmd = "I486=" + QString::number(val_I486,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I485 = fabs(val_I486 * 10000.0);

        str_LineCmd = "I485=" + QString::number(val_I485,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I487 = MyGlobalValDef::g_BackLash_x87 * MyGlobalValDef::g_Pulse_Equilva[3]/MyGlobalValDef::g_Ctr_Card_Pitch;

        str_LineCmd = "I487=" + QString::number(val_I487,'f',0);

        str_MackCmd.append(str_LineCmd);
    }

    if(exit_B)
    {
        double val_I586 = MyGlobalValDef::g_BackLash_Pitch[4] * MyGlobalValDef::g_Pulse_Equilva[4] /(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0);

        str_LineCmd = "I586=" + QString::number(val_I586,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I585 = fabs(val_I586 * 10000.0);

        str_LineCmd = "I585=" + QString::number(val_I585,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I587 = MyGlobalValDef::g_BackLash_x87 * MyGlobalValDef::g_Pulse_Equilva[4]/MyGlobalValDef::g_Ctr_Card_Pitch;

        str_LineCmd = "I587=" + QString::number(val_I587,'f',0);

        str_MackCmd.append(str_LineCmd);
    }

    if(exit_C)
    {
        double val_I686 = MyGlobalValDef::g_BackLash_Pitch[5] * MyGlobalValDef::g_Pulse_Equilva[5] /(MyGlobalValDef::g_Ctr_Card_Pitch*1000.0);

        str_LineCmd = "I686=" + QString::number(val_I686,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I685 = fabs(val_I686 * 10000.0);

        str_LineCmd = "I685=" + QString::number(val_I685,'f',0);

        str_MackCmd.append(str_LineCmd);

        double val_I687 = MyGlobalValDef::g_BackLash_x87 * MyGlobalValDef::g_Pulse_Equilva[5]/MyGlobalValDef::g_Ctr_Card_Pitch;

        str_LineCmd = "I687=" + QString::number(val_I687,'f',0);

        str_MackCmd.append(str_LineCmd);
    }

    str_LineCmd = "DEF TBUF 1";
    str_MackCmd.append(str_LineCmd);

    str_LineCmd = "ENABLE PLC 1";
    str_MackCmd.append(str_LineCmd);
    qDebug() << "str_MackCmd = " << str_MackCmd;
    return str_MackCmd;
}

void MyPitchCaucle::SavePitchFile(const QString path_File, int AxesId)
{

    if(!path_File.isEmpty())
    {
        QFile file_Pitch;


        file_Pitch.setFileName(path_File);

        if(file_Pitch.open(QIODevice::ReadWrite))
        {
            QTextStream outPitch(&file_Pitch);

            QString str_buf;

            QList<double> m_Pos = MyGlobalValDef::g_PosOrig_Pitch[AxesId-1];
            QList<double> m_Offset = MyGlobalValDef::g_offsetOrig_Pitch[AxesId-1];

            for(int lineNum = 0; lineNum < m_Pos.size() + 18;lineNum++)
            {
                if(lineNum == 6)
                {
                    str_buf = tr("补偿起点 ") + QString::number(MyGlobalValDef::g_StartPos_Pitch[AxesId - 1],'f',3) + "\n";

                    outPitch << str_buf;



                }
                else if(lineNum == 7)
                {
                    str_buf = tr("补偿终点 ") + QString::number(MyGlobalValDef::g_EndPos_Pitch[AxesId - 1],'f',3) + "\n";

                    outPitch << str_buf;
                }

                else if(lineNum == 8)
                {
                    str_buf = tr("补偿间隔 ") + QString::number(MyGlobalValDef::g_InterV_Pitch[AxesId - 1], 'f',3) + "\n";

                    outPitch << str_buf;
                }
                else if (lineNum == 9) {
                    str_buf = tr("反向间隙 ") + QString::number(MyGlobalValDef::g_InterV_Pitch[AxesId - 1], 'f',3) + "\n";

                    outPitch << str_buf;
                }

                else if((lineNum > 12) && (lineNum < 12+m_Pos.size()+1))
                {

                    str_buf = QString::number(lineNum - 12)+" " + QString::number(m_Pos[lineNum - 13], 'f',3) + " " + QString::number(m_Offset[lineNum - 13], 'f' ,3) + "\n";

                    outPitch << str_buf;
                }
                else
                {
                    str_buf = "\n";
                    outPitch << str_buf;
                }
            }

            file_Pitch.close();
        }
    }
}

QList<int> MyPitchCaucle::CaucleIndexByPos(QList<double> PosBuf)
{
    QList<int> m_Index;

    m_Index.clear();


    //先根据位置找出正向(>0)的索引id
    for(int i = 0; i < PosBuf.size(); i++)
    {
        if((PosBuf[i] - 0) > 0.1)
        {
            m_Index.append(i);
        }
    }

    //其次根据位置找出负向（<0）的索引id
    for (int j = 0; j < PosBuf.size(); ++j) {

        if((0 - PosBuf[j]) > 0.1)
        {
            m_Index.append(j);
        }
    }

    //最后找出0点的位置的索引
    for (int a = 0; a < PosBuf.size(); ++a) {

        if(fabs(0 - PosBuf[a]) < 0.1)
        {
            m_Index.append(a);
        }
    }

    return m_Index;
}

QList<double> MyPitchCaucle::AdjustPitch(QList<double> Pos_Org,QList<double> Pitch_Org)
{
    QList<double> retPitch_list;

    retPitch_list.clear();

    m_Index = CaucleIndexByPos(Pos_Org);


    if(!m_Index.isEmpty())
    {
        for (int i = 0; i < m_Index.size(); ++i) {

            if(m_Index[i] < Pitch_Org.size())
            {
                retPitch_list.append(Pitch_Org[m_Index[i]]);
            }
        }
    }


    return retPitch_list;
}
