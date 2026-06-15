#include "myncjudgethread.h"

MyNCJudgeThread::MyNCJudgeThread(QObject *parent)
    : QThread(parent)
{
    this->start();
}

void MyNCJudgeThread::setNCFilePath(QString ncFilePath, QString childPath, QString Name_Pro, int ToolNum, int ToolEdgeNum, bool Mode_Opera, int type, int GCodeProgType, bool JumpToFlag, int nLine_JumpTo, int type_JumpTo, int NumPeilSub_JumpTo, int NoSameSub_JumpTo, int nLineSub_JumpTo, bool queryGcodeOfnLine, bool PitchLoad)
{
    m_ncFilePath = ncFilePath;
    m_childPath = childPath;
    m_Name_Pro = Name_Pro;
    m_ToolNum = ToolNum;
    m_ToolEdgeNum = ToolEdgeNum;
    m_Mode_Opera = Mode_Opera;
    m_type = type;
    m_GCodeProgType =  GCodeProgType;
    m_JumpToFlag = JumpToFlag;
    m_nLine_JumpTo = nLine_JumpTo;
    m_type_JumpTo = type_JumpTo;
    m_NumPeilSub_JumpTo = NumPeilSub_JumpTo;
    m_NumPeilSub_JumpTo = NoSameSub_JumpTo;
    m_nLineSub_JumpTo = nLineSub_JumpTo;
    m_queryGcodeOfnLine = queryGcodeOfnLine;
    m_PitchLoad = PitchLoad;

}

QList<QString> MyNCJudgeThread::getErrInfo()
{
    return MyGlobalValDef::m_NCTraslate2->GetErrorInfo();
}

QList<QStringList> MyNCJudgeThread::getGCodeModeHigh()
{
    return  MyGlobalValDef::m_NCTraslate2->getGCodeModeHigh();
}

QList<QString> MyNCJudgeThread::getGCodeMode()
{
    return MyGlobalValDef::m_NCTraslate2->getGCodeMode();
}

QList<QString> MyNCJudgeThread::getGMLst()
{
    return MyGlobalValDef::m_NCTraslate2->getGMLst();
}
void MyNCJudgeThread::SetMachineType(int imachineType)
{
    MyGlobalValDef::m_NCTraslate2->SetMachineType(imachineType);
}

void MyNCJudgeThread::setMachePos(double MachePosX, double MachePosY, double MachePosZ, double MachePosA, double MachePosC)
{
    MyGlobalValDef::m_NCTraslate2->SetCurMechanPosParam(MachePosX, MachePosY, MachePosZ, MachePosA, MachePosC);
}

void MyNCJudgeThread::SetToolOffsetParam(QList<PL_ToolOffset> tool_Offset)
{
    MyGlobalValDef::m_NCTraslate2->SetToolOffsetParam(tool_Offset);
}

void MyNCJudgeThread::SetWorkCoordOffset(QList<PL_WorkCoord> workCoordLst)
{
    MyGlobalValDef::m_NCTraslate2->SetWorkCoordOffset(workCoordLst);
}

void MyNCJudgeThread::setToolParam(QList<Tool_Param> iToolParam)
{
    MyGlobalValDef::m_NCTraslate2->setToolParam(iToolParam);
}

void MyNCJudgeThread::startFlag()
{
    m_ErrorFlag = false;

    m_FirstFlag = 0;

    MyGlobalValDef::g_Flag_Judge_4000 = false;

    MyGlobalValDef::g_JudgeDone = false;

    MyGlobalValDef::g_ErrFlag = false;

    m_StepAnaly = Step_ReadNCFile2;
}

void MyNCJudgeThread::run()
{
    while (true)
    {
        switch (m_StepAnaly) {

        case Step_Ready2:

            m_ErrorFlag = false;

            m_FirstFlag = 0;

            MyGlobalValDef::g_Flag_Judge_4000 = false;

            MyGlobalValDef::g_Flag_Judge_4000_2 = false;

            MyGlobalValDef::g_CaucleDone2 = false;


            MyGlobalValDef::g_JudgeDone = false;

            MyGlobalValDef::g_ErrFlag = false;

            //多线程处理完成3000条指令的标识
            MyGlobalValDef::g_Flag_3000 = false;


            //多线程处理完成计算GCode
            MyGlobalValDef::g_CaucleDone = false;

            //多线程处理完成判断GCode格式
            MyGlobalValDef::g_JudgeDone = false;

//            MyGlobalValDef::g_ResetDone = false;

            MyGlobalValDef::g_ErrStrLst.clear();

            MyGlobalValDef::g_NewGCodeLst.clear();

            MyGlobalValDef::g_GCodeLst.clear();

            MyGlobalValDef::g_GCodeModeHighLst.clear();

            MyGlobalValDef::g_GMLst.clear();

            MyGlobalValDef::m_GCodeLst.clear();

            break;

        case Step_ReadNCFile2:

            if(MyGlobalValDef::m_NCTraslate2->ReadNCFile(m_ncFilePath, m_childPath, m_Name_Pro, m_ToolNum, m_ToolEdgeNum, m_Mode_Opera, m_type, m_GCodeProgType, m_JumpToFlag, m_nLine_JumpTo, m_type_JumpTo, m_NumPeilSub_JumpTo, m_NoSameSub_JumpTo, m_nLineSub_JumpTo, m_queryGcodeOfnLine, m_PitchLoad))
            {
                m_ErrorFlag = true;

                m_StepAnaly = Step_WaitReset2;
            }
            else
            {
                m_StepAnaly = Step_JudgeGCodeInit2;

                m_StartLineNo = 0;
                m_CurLineNo = 0;
            }

            break;

        case Step_JudgeGCodeInit2:

            MyGlobalValDef::m_NCTraslate2->InitGCode();

            MyGlobalValDef::m_NCTraslate2->setStartParam();

            m_StepAnaly = Step_JudgeGCodeFormat2;

            break;

        case Step_JudgeGCodeFormat2:

            if(MyGlobalValDef::m_NCTraslate2->JudgeFormatGCode(m_StartLineNo,m_CurLineNo,m_JudgeDoneFlag))
            {
                m_ErrorFlag = true;

                m_StepAnaly = Step_WaitReset2;
            }
            else {
                //m_FirstFlag++;
                m_StepAnaly = Step_JudgeGCodeLCount2;


            }

            break;

        case Step_JudgeGCodeLCount2:

            if(m_JudgeDoneFlag)
            {
                MyGlobalValDef::g_Flag_Judge_4000 = true;
                MyGlobalValDef::g_Flag_Judge_4000_2 = true;
                m_StepAnaly = Step_JudgeDone2;
            }
            else
            {
                if(m_FirstFlag == 0)
                {
                    MyGlobalValDef::g_Flag_Judge_4000 = true;

                    MyGlobalValDef::g_Flag_Judge_4000_2 = true;
                }
                MyGlobalValDef::g_GMLst = MyGlobalValDef::m_NCTraslate2->getGMLst();
                MyGlobalValDef::g_GCodeModeHighLst = MyGlobalValDef::m_NCTraslate2->getGCodeModeHigh();
                MyGlobalValDef::m_GCodeLst = MyGlobalValDef::m_NCTraslate2->getGCodeMode();
                MyGlobalValDef::m_SubStrLst = MyGlobalValDef::m_NCTraslate2->getSubLst();
                m_StartLineNo = m_CurLineNo;
                m_StepAnaly = Step_JudgeGCodeFormat2;
            }



            break;


        case Step_JudgeDone2:

            MyGlobalValDef::g_Flag_Judge_4000 = true;

            MyGlobalValDef::g_JudgeDone = true;

            //MyGlobalValDef::g_Flag_Judge_4000_2 = false;

            MyGlobalValDef::g_GCodeModeHighLst = MyGlobalValDef::m_NCTraslate2->getGCodeModeHigh();
            MyGlobalValDef::g_GMLst = MyGlobalValDef::m_NCTraslate2->getGMLst();

            MyGlobalValDef::m_GCodeLst = MyGlobalValDef::m_NCTraslate2->getGCodeMode();

            MyGlobalValDef::m_SubStrLst = MyGlobalValDef::m_NCTraslate2->getSubLst();

            m_StepAnaly = Step_Wait2;

            break;


        case Step_WaitReset2:

            if(m_ErrorFlag)
            {
                MyGlobalValDef::g_ErrStrLst = MyGlobalValDef::m_NCTraslate2->GetErrorInfo();

                MyGlobalValDef::g_ErrFlag = true;

                qDebug() << "MyGlobalValDef::g_ErrFlag = " << MyGlobalValDef::g_ErrFlag;

                if(MyGlobalValDef::g_ErrStrLst.size() > 0)
                {
                    qDebug() << "MyGlobalValDef::g_ErrStrLst = " << MyGlobalValDef::g_ErrStrLst;
                }


                m_StepAnaly = Step_Wait2;
            }


            break;

        case Step_Wait2:

            break;

        }


        msleep(10);
    }

}
