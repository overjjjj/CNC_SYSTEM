#ifndef MYNCTRANSLTHREAD_H
#define MYNCTRANSLTHREAD_H

#include <QObject>
#include <QThread>
#include "myglobalvaldef.h"

enum Step_AnalyGCode
{

    Step_Ready = 0,                 //等待中

    Step_ReadNCFile,                //读取NC文件内容

    Step_JudgeGCodeFormat,          //判断GCode格式及模态的识别

    Step_JudgeGCodeLCount,          //判断G代码总行数

    Step_AnalyGCodeLLoop,           //循环解析G代码行（3000行为一组）

    Step_FindLoopGCode,             //查找循环代码轨迹(G70~G73)

    Step_JudgeCurExcessNum,         //循环之后剩余的G代码行数

    Step_AnalyDone,                 //解析完成

    Step_ResetData,                 //报错清空坐标列表，下发G代码列表

    Step_WaitReset,                 //等待复位

    Step_Wait,                      //等到

    Step_Write,                     //将下发指令写入文件

};

enum ExecuteOperate
{
    Execute_Save = 0,
    Execute_Load,
};

class MyNCTranslTHread : public QThread
{
    Q_OBJECT

public:

    explicit MyNCTranslTHread(QObject *parent = nullptr);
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


    void setMachePos(double MachePosX, double MachePosY , double MachePosZ, double MachePosA, double MachePosC);

    //设置刀偏
    void SetToolOffsetParam(QList<PL_ToolOffset> tool_Offset);

    //设置工件坐标系偏置
    void SetWorkCoordOffset(QList<PL_WorkCoord> workCoordLst);

    //设置刀具补偿参数  3
    void setToolParam(QList<Tool_Param> iToolParam);


    QList<QString> getErrInfo();

    QList<QString> getNewNCodeLst();

    QVector<PL_GCode_5Axes> getGcodePos();

    QList<QStringList> getGCodeModeHigh();

    QList<QString> getGCodeMode();

    void setStartFlag();

    void setResetFlag();




protected:

    void run();

signals:

    void sendSignal_3000();

    void sendSignal_Done();

private:

    int  m_StepAnaly = Step_Ready;

    QString m_Path;

    int m_ExecuteType;

    bool m_ErrorFlag;

    QString strErr;

    int m_AnalyDone;

    int m_StartLineNo,m_CurLineNo;


    int m_FirstFlag = 0;

};

#endif // MYNCTRANSLTHREAD_H
