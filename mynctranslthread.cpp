#include "mynctranslthread.h"

MyNCTranslTHread::MyNCTranslTHread(QObject *parent)
    : QThread(parent)
{
    this->start();
}

void MyNCTranslTHread::setMachePos(double MachePosX, double MachePosY, double MachePosZ, double MachePosA, double MachePosC)
{
    if(!MyGlobalValDef::g_Flag_3000_2)
    {
        MyGlobalValDef::m_NCTraslate2->SetCurMechanPosParam(MachePosX,MachePosY,MachePosZ,MachePosA,MachePosC);
    }

}

void MyNCTranslTHread::SetToolOffsetParam(QList<PL_ToolOffset> tool_Offset)
{
    if(!MyGlobalValDef::g_Flag_3000_2)
    {
        MyGlobalValDef::m_NCTraslate2->SetToolOffsetParam(tool_Offset);
    }
}

void MyNCTranslTHread::SetWorkCoordOffset(QList<PL_WorkCoord> workCoordLst)
{
    if(!MyGlobalValDef::g_Flag_3000_2)
    {
        MyGlobalValDef::m_NCTraslate2->SetWorkCoordOffset(workCoordLst);
    }
}

void MyNCTranslTHread::setToolParam(QList<Tool_Param> iToolParam)
{
    if(!MyGlobalValDef::g_Flag_3000_2)
    {
        MyGlobalValDef::m_NCTraslate2->setToolParam(iToolParam);
    }
}

QList<QString> MyNCTranslTHread::getErrInfo()
{
    return  MyGlobalValDef::m_NCTraslate2->GetErrorInfo();

}

QList<QString> MyNCTranslTHread::getNewNCodeLst()
{
    return MyGlobalValDef::m_NCTraslate2->GetNewGCodeString();
}

QVector<PL_GCode_5Axes> MyNCTranslTHread::getGcodePos()
{

}

void MyNCTranslTHread::setStartFlag()
{

    if(!MyGlobalValDef::g_Flag_3000_2)
    {
        MyGlobalValDef::g_Flag_Judge_4000_2 = true;
        m_StepAnaly = Step_Ready;
    }

}

void MyNCTranslTHread::setResetFlag()
{
    m_StepAnaly = Step_WaitReset;

}


void MyNCTranslTHread::run()
{
    while (true)
    {
        switch (m_StepAnaly) {

        case Step_Ready:

            if(MyGlobalValDef::g_Flag_Judge_4000_2)
            {


                MyGlobalValDef::g_Flag_3000_2 = true;

                MyGlobalValDef::g_CaucleDone2 = false;

                MyGlobalValDef::g_Flag_Judge_4000_2 = false;

                MyGlobalValDef::m_NCTraslate2->setStartParam();

                if(MyGlobalValDef::g_ErrFlag == false)
                {
                    m_StepAnaly = Step_FindLoopGCode;
                }
                else
                {
                    m_StepAnaly = Step_ResetData;
                }

                m_ErrorFlag = false;

                m_FirstFlag = 0;

                MyGlobalValDef::g_Flag_3000 = false;

                m_StartLineNo = 0;

                m_CurLineNo = 0;

                MyGlobalValDef::g_CaucleDone = false;

            }



            break;



        case Step_FindLoopGCode:

            if(MyGlobalValDef::m_NCTraslate2->getG71_73CodeLst())
            {
                m_ErrorFlag = true;

                m_StepAnaly = Step_ResetData;
            }
            else
            {
                m_StepAnaly = Step_AnalyGCodeLLoop;
            }

            break;


        case Step_AnalyGCodeLLoop:

            m_AnalyDone = MyGlobalValDef::m_NCTraslate2->AnalyNCCodeBy3000(m_StartLineNo,m_CurLineNo,m_ErrorFlag);

            if(m_ErrorFlag)
            {
                m_StepAnaly = Step_ResetData;
            }
            else
            {
                MyGlobalValDef::g_NewGCodeLst = MyGlobalValDef::m_NCTraslate2->GetNewGCodeString();

                MyGlobalValDef::g_GCodeLst = MyGlobalValDef::m_NCTraslate2->GetNewGcodePos();
            }

            if(m_AnalyDone)
            {
                m_StepAnaly = Step_AnalyDone;
            }

            if(m_FirstFlag == 0)
            {
                //emit sendSignal_3000();

                MyGlobalValDef::g_Flag_3000 = true;
            }

            m_FirstFlag++;


            m_StartLineNo = m_CurLineNo;

            break;


        case Step_AnalyDone:

            //emit sendSignal_Done();

            MyGlobalValDef::g_CaucleDone = true;

            MyGlobalValDef::g_Flag_3000_2 = false;

            MyGlobalValDef::g_CaucleDone2 = true;

            MyGlobalValDef::g_NewGCodeLst = MyGlobalValDef::m_NCTraslate2->GetNewGCodeString();

            MyGlobalValDef::g_GCodeLst = MyGlobalValDef::m_NCTraslate2->GetNewGcodePos();

            m_StepAnaly = Step_Write;

            break;

        case Step_ResetData:

            if(m_ErrorFlag)
            {
                MyGlobalValDef::g_ErrStrLst = MyGlobalValDef::m_NCTraslate2->GetErrorInfo();

                MyGlobalValDef::m_NCTraslate2->ResetData();

                MyGlobalValDef::g_NewGCodeLst.clear();

                MyGlobalValDef::g_GCodeLst.clear();

                MyGlobalValDef::g_Flag_3000_2 = false;

                MyGlobalValDef::g_ErrFlag = true;

                qDebug() << "MyGlobalValDef::g_ErrFlag = " << MyGlobalValDef::g_ErrFlag;

                if(MyGlobalValDef::g_ErrStrLst.size() > 0)
                {
                    qDebug() << "MyGlobalValDef::g_ErrStrLst = " << MyGlobalValDef::g_ErrStrLst;
                }

                m_StepAnaly = Step_Wait;
            }

            break;

        case Step_Wait:

            MyGlobalValDef::g_Flag_Judge_4000_2 = false;

            m_StepAnaly = Step_Ready;

            break;


        case Step_WaitReset:

            MyGlobalValDef::g_ResetDone = false;

            MyGlobalValDef::m_NCTraslate2->ResetData();

            MyGlobalValDef::g_NewGCodeLst.clear();

            MyGlobalValDef::g_GCodeLst.clear();

            //MyGlobalValDef::g_Flag_Judge_4000_2 = false;

            MyGlobalValDef::g_ResetDone = true;

            m_StepAnaly = Step_Wait;


            break;

        case Step_Write:

            MyGlobalValDef::m_NCTraslate2->WriteStrPreproNC();

            MyGlobalValDef::m_NCTraslate2->WriteGCodePosToTxt();

            m_StepAnaly = Step_Wait;

            break;

        }


        msleep(20);
    }

}
