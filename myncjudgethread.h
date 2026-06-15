#ifndef MYNCJUDGETHREAD_H
#define MYNCJUDGETHREAD_H

#include <QObject>
#include <QThread>
#include "myglobalvaldef.h"

enum Step_AnalyGCode2
{

    Step_Ready2 = 0,                 //等待中

    Step_ReadNCFile2,                //读取NC文件内容

    Step_JudgeGCodeInit2,            //初始化

    Step_JudgeGCodeFormat2,          //判断GCode格式及模态的识别

    Step_JudgeGCodeLCount2,          //判断G代码总行数（4000行为一组）


    Step_JudgeDone2,                 //解析完成

    Step_WaitReset2,                 //等待复位

    Step_Wait2,

};

enum ExecuteOperate2
{
    Execute_Save2 = 0,
    Execute_Load2,
};

class MyNCJudgeThread : public QThread
{
    Q_OBJECT
public:
    explicit MyNCJudgeThread(QObject *parent = nullptr);

    /*
     * 参数：*ncFilePath            -- 主程序文件路径
     * 参数：*childPath             -- 子程序加载目录路径
     * 参数：Name_Pro               -- 主程序为宏程序则传入程序名, 不是则为空
     * 参数：type                   -- 当前主程序是否是宏程序（非1：非宏程序；1：宏程序）
     * 参数：GCodeProgType          -- 半径、直径编程（1：半径，2直径 ）
     * 参数：JumpToFlag             -- 跳段标识（false:不开启跳段功能，true:开启跳段功能）
     * 参数：nLine_JumpTo           -- 跳段的行号（JumpToFlag=false,此行号无用，从1行开始）
     * 参数：type_JumpTo            -- 跳转的程序类型（1：主程序；2：宏程序；3：子程序； 默认为主程序（1））
     * 参数：NumPeil_JumpTo         -- 跳转的子程序层数（从1起始；默认为0，（当type_JumpTo= 3时需要设置））
     * 参数：NoSameSub_JumpTo       -- 同层的子程序序号（从1开始，（当type_JumpTo= 3时需要设置））
     * 参数：nLineSub_JumpTo        -- 跳转的子程序行号（从1开始，（当type_JumpTo= 3时需要设置））
     * 参数：queryGcodeOfnLine      -- 是否启用查找每行高亮的模态GCode
     * 参数: PitchLoad              -- 是否为螺补文件（false:不是；true:是）
    */
    void setNCFilePath(QString ncFilePath, QString childPath, QString Name_Pro, int ToolNum, int ToolEdgeNum, bool Mode_Opera = false, int type = 0, int GCodeProgType = 2, bool JumpToFlag = false, int nLine_JumpTo = 0, int type_JumpTo = 1, int NumPeilSub_JumpTo = 0, int NoSameSub_JumpTo = 0, int nLineSub_JumpTo = 0, bool queryGcodeOfnLine = true, bool PitchLoad = false);


    QList<QString> getErrInfo();

    QVector<PL_GCode_5Axes> getGcodePos();

    QList<QStringList> getGCodeModeHigh();

    QList<QString> getGCodeMode();

    QList<QString> getGMLst();

    void startFlag();

    //设置机床模型（2：两轴模型；3:三轴模型 4：四轴模型 5：五轴模型） 4
    void SetMachineType(int imachineType);


    void setMachePos(double MachePosX, double MachePosY , double MachePosZ, double MachePosA, double MachePosC);

    //设置刀偏
    void SetToolOffsetParam(QList<PL_ToolOffset> tool_Offset);

    //设置工件坐标系偏置
    void SetWorkCoordOffset(QList<PL_WorkCoord> workCoordLst);

    //设置刀具补偿参数  3
    void setToolParam(QList<Tool_Param> iToolParam);

protected:

    void run();



signals:


private:

    int  m_StepAnaly = Step_Ready2;

    QString m_Path;

    int m_ExecuteType;

    bool m_ErrorFlag;

    QString strErr;

    int m_AnalyDone;

    int m_StartLineNo,m_CurLineNo;


    int m_FirstFlag = 0;

    QString m_ncFilePath;
    QString m_childPath;
    QString m_Name_Pro;
    int m_ToolNum = 0;
    int m_ToolEdgeNum = 0;
    bool m_Mode_Opera = false;
    int m_type = 0;
    int m_GCodeProgType = 0;
    bool m_JumpToFlag = false;
    int m_nLine_JumpTo = 0;
    int m_type_JumpTo = 0;
    int m_NumPeilSub_JumpTo = 0;
    int m_NoSameSub_JumpTo = 0;
    int m_nLineSub_JumpTo = 0;
    bool m_queryGcodeOfnLine = false;
    bool m_PitchLoad = false;

    bool m_JudgeDoneFlag = false;

};

#endif // MYNCJUDGETHREAD_H
