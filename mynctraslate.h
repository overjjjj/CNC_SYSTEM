#ifndef MYNCTRASLATE_H
#define MYNCTRASLATE_H

#include <QObject>
#include <QCoreApplication>
#include <QTextStream>
#include <QRegularExpression>
#include <QRegularExpressionMatchIterator>
#include <QRegularExpressionMatch>
#include <QVector3D>
#include <QMap>
#include <QDebug>
#include "GCodeCmd.h"
#include <qmath.h>
#include <QtGlobal>
#include <QTextCodec>
#include <QFileInfo>
#include <QtMath>

#include <QDateTime>



class MyNCTraslate
{
public:
    MyNCTraslate();

public:

    //读取NC文件，进行G代码预处理
    //返回值：0：无报错；1：G代码预处理报错  5
    short NCCodeCheck2(const QString* sourPath, int maxGCode);


    /*
     * 修改时间：2023-12-12
     * 修改功能：适配车削加工G70~G73（修改程序框架）
     * 修改内容：将以前单独读取直接处理改为先读取文件信息，优先处理G70~G73，记录起始/终止行号
     * 将起始/终止行号N->E，再用以前的程序处理每行G代码
     * GCodeProgType -- GCode编程类型（1：半径；2：直径）
     * 修改人员：张军委
    */

    short NCCodeCheck(const QString *sourPath, int maxGCode, QList<QString*> ListPath_Sub,int Num_Sub = 0, int GCodeProgType = 2);

    /*
     * 修改时间：2024-4-20
     * 修改原因：需要嵌套子程序，宏程序功能,修改逻辑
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
     * 返回： short                 -- 0:无错误：1：保错
     *
    */
    short NCCodeCheck_Final(const QString *ncFilePath, const QString *childPath, QString Name_Pro,int ToolNum, int ToolEdgeNum, bool Mode_Opera = false, int type = 0, int GCodeProgType = 2, bool JumpToFlag = false, int nLine_JumpTo = 0, int type_JumpTo = 1,int NumPeilSub_JumpTo = 0,int NoSameSub_JumpTo = 0, int nLineSub_JumpTo = 0,bool queryGcodeOfnLine = true,bool PitchLoad = false);



    //获取报错信息  5-1
    QList<QString> GetErrorInfo();

    //获取预处理之后的G代码字符串  5-2
    ///(M300:主程序的原始行号，M301:解析之后的实际行号，M303:程序类型的判断（1：主程序，2：宏程序，3：子程序），M304:子程序层数，M305:子程序同级个数，M306:子程序原始行号,M307:每行跳段需要下发模态索引)
    QList<QString> GetNewGCodeString();

    //设置XYZ位置限制，用于判断位置      1
    void setXYZLimit(double iMinVal_X, double iMaxVal_X, double iMinVal_Z, double iMaxVal_Z, double iMinVal_F, double iMaxVal_F,double iMinVal_Y = 0.0, double iMaxVal_Y = 0.0,double iMinVal_A = 0.0,double iMaxVal_A = 0.0,double iMinVal_B = 0.0,double iMaxVal_B = 0.0);

    //设置圆弧弧长的最小值  2
    void setARCParamLimit(double iMinVal_ARCLength);

    //获取坐标信息  5-2-1
    QList<GCodePos> GetNewGcodePos();

    void WriteGCodePosToTxt();

    //设置刀具补偿参数  3
    void setToolParam(QList<Tool_Param> iToolParam);

    //写入预处理之后的字符串到NCFile/Temp/PreproFile.temp   5-2-3
    void WriteStrPreproNC();

    //设置机床模型（2：两轴模型；3:三轴模型 4：四轴模型 5：五轴模型） 4
    void SetMachineType(int imachineType);

    //获取模态G代码信息  5-2-2
    QList<QString> getGCodeMode();

    //初始化G预处理操作 0
    void InitGCode();

    //设置刀偏
    void SetToolOffsetParam(QList<PL_ToolOffset> tool_Offset);

    //设置当前机械位置
    void SetCurMechanPosParam(double mechinalPos_X, double mechinalPos_Y,double mechinalPos_Z, double mechinalPos_A, double mechinalPos_C);

    //设置工件坐标系偏置
    void SetWorkCoordOffset(QList<PL_WorkCoord> workCoordLst);


    //加载主程序
    short LoadMainProgram(QString path_Main, QString str_MainName);


    /*
     * 功能：设置宏程序列表
     * 参数：*path_Mar             -- 宏程序路径
     * 参数：No_Prog               -- 宏程序号（0000-9999）
     * 参数：Name_Prog             -- 宏程序名称
     * 参数：&str_Err              -- 报错信息
     * 返回：报错信号               -- 0：无报错；1：报错
    */

    short SetMarProgLst(const QString *path_Mar, QString No_Prog, QString Name_Prog, QString &str_Err);


    //获取主程序使用的宏程序

    QList<PL_Prog_Mar> getProgMar();

    //获取程序名
    QString getProgName();

    //获取主程序中调用的子程序
    QList<PL_Prog_Sub> getSubLst();

    void SetProgStartPos(double AxesPos_X = 0.0, double AxesPos_Y = 0.0, double AxesPos_Z = 0.0, double AxesPos_A = 0.0, double AxesPos_B = 0.0, double AxesPos_C = 0.0);


    QList<QStringList> getGCodeModeHigh();

    //获取NC文件原始行号最大值
    int getOldLineMax();

    QList<QString> getGMLst();

    //读取当前的G代码文件
    /// NC文件路径          strPath
    /// 读取的NCCode列表     NCCodeLst
    /// 返回值     0：读取成功，1：文件不存在，读取失败

    int   ReadNCFile(QString ncFilePath, QString childPath, QString Name_Pro,int ToolNum, int ToolEdgeNum, bool Mode_Opera = false, int type = 0, int GCodeProgType = 2, bool JumpToFlag = false, int nLine_JumpTo = 0, int type_JumpTo = 1,int NumPeilSub_JumpTo = 0,int NoSameSub_JumpTo = 0, int nLineSub_JumpTo = 0,bool queryGcodeOfnLine = true,bool PitchLoad = false);


    //判断G代码的格式(4000一次)

    bool JudgeFormatGCode(int startLineNo, int &curLineNo, bool& doneFlag);

    //获取车削循环代码G71~G73

    bool getG71_73CodeLst();

    //判断

    //解析G代码（以3000行为一组处理）
    bool AnalyNCCodeBy3000(int startLineNo, int& curLineNo, bool &errFlag);

    int AnalyNCCodeBy30002(int startLineNo, int& curLineNo, bool &errFlag);

    //初始化参数
    void setStartParam();


    void ResetData();


private:


    short GetRadiusAndCenterFromIJ(double xSt, double  ySt, double xEnd, double yEnd, double i, double j, int IsG02, double& xCen, double& yCen, double& Radius);
    short CalculateCenter(double sx, double sy, double ex, double ey, double xInc, double yInc, int Dir, double* re, double* im);
    short CalCulateCenter(double sx, double sy, double ex, double ey, double& r, int CircleDirection, double* re, double* im);
    int ReadNum(QString& str1, int n, double& num, char ch);
    int ReadNum(QString& str1, int n, int& num);
    int ReadNum(QString& str1, int n, unsigned char& num);
    //此函数用于G功能的识别
    int ReadNum(QString& str1, int n, GCodeType& num);

    int ReadNum(QString& str1, int n, QString& num);

    int MatchGCodeWrdAlias(GCodeType& num);

    short SaveMFuncWordToLineBuffer(int MFuncCount, int MFuncWordNum[]);

#if 0
    short ReportCoordLimitErr(char chAxisName, MyLineBuf buf);
    short SaveFuncValueToLineBuffer(char chFunc, int nFuncVal, MyLineBuf& buffer);
    short SaveFuncValueToLineBuffer(char chFunc, double fFuncVal, MyLineBuf& buffer);
    short CheckGFuncSynaxErr(MyLineBuf& buffer);
#endif // 0


    short SaveGFuncWordToLineBuffer(int GFuncCount, int GFuncWordNum[]);
    short CheckGFuncWordIsReportGrp(int GFuncCount, QList<GCodeType> GFuncWordNum);
    short CheckCharacterAfterSpace(QString strLine);
    short CheckGFuncIsInSameGroup(int GFuncCount, int nGFuncNum[]);
    short CheckGMFuncIsRepeat(char chFunc, int nCount, int nFuncNum[], int& ReptFuncNum);
    int GetInfoOfFuncWord(QString str, char chFuncWord, unsigned short& nCountOfFunc, int nFuncNum[], int nPos[]);
    int GetInfoOfGFuncWord(QString str, char chFuncWord, unsigned short& nCountOfFunc, QList<GCodeType>& nFuncNum, int nPos[]);
    int GetInfoOfFuncWord(QString str, char chFuncWord, unsigned short& nCountOfFunc, QString& strNum, int nPos[]);
    short GetInfoOfFuncWord(QString& str, char chFuncWord, double& fFuncNum, int& nPos);
    short GetFuncWordScope(const char Func, int& nMin, int& nMax);
    short SetFuncWordScope(const char FuncWord, const int nMin, const int nMax);
    short ReportFuncValueFormatError(int LineNo, QString strLine, const char FuncWord, int ErrCode);
    short ReportFuncValueScopeError(int LineNo, const char FuncWord, int FuncNum);
    short ReportFuncValueScopeError(int LineNo, const char FuncWord, GCodeType FuncNum);
    short GetFuncWordFromLib(const char FuncWord, QList<uint>& FuncArray);
    short GetFuncWordFromLib(const char FuncWord, QList<GCodeStandInfo>& FuncArray);
    void AddNCFuncWordToLib(const char Func, uint FuncWord);
    void AddNCFuncWordToLib(const char Func, QList<QString> FuncWord, int Num);
    short CheckRepeatFunc(QString strLine, char chFunc, unsigned char& ReptFuncNum);
    int GetInfoOfFuncWord(QString str, char chFuncWord, int& nFuncNum, int& nPos);
    short CheckRepeatWord(QString str, const char ch, int& RepeatCount);
    short FirstLineCheck(QString* FirstLine);

    short CheckGFuncStrIsOk(QString strLine, GCodeType chFuncWord, int& G_Num, int &Loop_Num);

    short CheckGFuncAndComplete(QString& strLine);

    void CheckGFuncAndSave(char chFunc, QString chFuncWord);

    short CheckGFuncPosValLimit(char chFunc, double PosVal, bool LineFlag);

    short CalcauARCInfo(GCodePos_ARC &iGCPos_ARC,int Coor_Type);

    double CalculateDistance(SAxisInfo firstPoint, SAxisInfo secondPoint);
    double Z_Coordinates(double x, double y, double k, double x0);

    double Z_Coordinates2(double x, double y_mid, double k, double x_mid);

    void getPos_SEByGPos(GCodePos_ARC GPosBuf_ARC,int GCode_Type,SAxisInfo& startPoint,SAxisInfo& endPoint);

    void Pos_TO_GPos(SAxisInfo centerPos, GCodePos_ARC& GPosBuf_ARC,int GCode_Type);

    short CalculateCenterPointFromR(SAxisInfo startPoint, SAxisInfo endPoint, SAxisInfo& circleCen, double radius, int direction);

    int getDirByPoint(SAxisInfo startPoint, SAxisInfo endPoint, SAxisInfo circleCent);

    void CheckQuarByPoint(GCodePos_ARC& gcPos_ARC, int& quar_St, int& quar_En);

    short CheckExitFormList(QString toolBorad, int toolCount, Tool_Param& toolParam);

    short CalculateToolParam(Tool_Param toolParam, double& x_Val, double& z_Val,double& R);

    short CalculateARCMaxAndMin(GCodePos_ARC gcPos_ARC, double& iX_Min, double& iX_Max, double& iZ_Min, double& iZ_Max);

    void CWTOCCW(GCodePos_ARC &Pos_ARC);

    void CheckG02_G03_Dir(GCodePos_ARC &Pos_ARC,int flatFlag);

    double getAngle(QVector3D start, QVector3D end);

    double getAngle2(GCodePos_ARC &Pos_ARC,int S_E_Type,int Coor_Type);

    /****修改框架定义函数******/
    //0：不报错 非0：报错
    //检测每行是否重复指令
    short CheckRepeatWord2(QString str, const QChar ch, int& RepeatCount);
    //检测每行是否有不符合的指令
    short CheckURuleWord2(QChar ch, QString str_Rule);

    //将字符转换为G代码标识结构体
    //返回值: 0:转换成功 1:不为数字，无法转换
    short GetInfoOfGFuncWord2(QString str, char chFuncWord, GCodeType& nFuncNum);

    //将当前指令值与指令库进行对比（G指令）
    short ReportFuncValueScopeError2(const char FuncWord, GCodeType FuncNum);

    //检测M指令
    short GetInfoOfMFuncWord2(QString str, char chFuncWord, int &nFuncNum);

    //将当前指令值与指令库进行对比（M指令）
    short ReportMFuncValueScopeError2(const char FuncWord, int MNum);

    //检测坐标位置指令（X,Y,Z,A,B,C,S,F）
    short GetInOfDFuncWord2(QString str, char chFuncWord, double &nFuncNum);

    short CheckGFuncAndComplete2(QString& strLine);


    short GetInOfIFuncWord(QString str,char chFuncWord, uint&nFuncNum);

    /* 功能：根据起点位置对轨迹进行排序
     * 参数：GrpList   -- 需要排序的轨迹列表
     * 返回值：排序之后的新数据
    */
    PL_Data_Loop SortFinish_PathList(PL_Finish_Data_Group GrpList);


    /*
     * 功能：用来调整坐标起始，终止位置
     * 参数:oldList           -- 调整之前的坐标信息
     * 返回值：调整之后的信息
    */

    PL_Finish_Data_Group AdjustRoughData(PL_Finish_Data_Group oldList);


    /*
     * 功能：根据进刀量对粗加工进刀轨迹进行计算，并且保存轨迹位置（从起始点向下计算）
     * 参数：GrpList           -- 原始数据
     * 参数：type              -- 轨迹类型 1：直线；2：圆弧
     * 参数：GCodeBuf          -- 轨迹位置
     * 返回值：计算之后的G代码
    */

    QList<QString>  CaucleFeedPathDFromData(PL_Finish_Data_Group GrpList,PL_Finish_Data_Group GrpList_Old, int type);

    /*
     * 功能：根据进刀量对粗加工进刀轨迹进行计算，并且保存轨迹位置(从粗加工路径位置向上计算)
     * 参数：GrpList           -- 原始数据
     * 参数：type              -- 轨迹类型 1：直线；2：圆弧
     * 参数：GCodeBuf          -- 轨迹位置
     * 返回值：计算之后的G代码
    */

    QList<QString>  CaucleFeedPathDFromData2(PL_Finish_Data_Group GrpList, PL_Finish_Data_Group GrpList_Old, int type, QList<QString>& Str_Finish, QList<QString>& drawList);


    bool PosIsOkByArc(double pos_Un, double pos_S, double pos_E);

    bool posIsOkByArc2(double posZ_U, double posX_U, double posX_C, double posZ_C, double Ang_St, double Ang_En);

    //计算线段的最大最小坐标位置
    void CaucleLineMax_MinPos(PL_GCodePos_Line &dataLine);


    //查找路径的最大最小值
    void FindPathMaxMinPosByG71_72(PL_Finish_Data_Group &GrpList);

    //根据当前的进刀位置及下一刀的进刀位置，查找其轨迹（G71,G72Ⅱ型使用）

    QList<QString> FindPathByPos_G71_Two(PL_Finish_Data_Group GrpList,double posStart,double posEnd);


    //规划规划段
    QList<PL_Str_Seg_G71_2> FindPathSegG71_2(PL_Finish_Data_Group& GrpList, int dirZ);

    PL_Finish_Data_G70 CaucleDataSegG71_2(PL_Finish_Data_G70 &dataBuf, double SegVal);

    //规划规划段
    QList<PL_Str_Seg_G71_2> FindPathSegG72_2(PL_Finish_Data_Group& GrpList,int dir_Z, double &EndPosX_Start);

    QList<PL_Str_Seg_G71_2> SegPath_G72_2_Type2(PL_Str_Seg_G71_2& str_seg_G72_2);

    //分割guij
    PL_Str_Seg_G71_2 SegPath(QList<PL_Finish_Data_G70>&pathG70, int index, double SegVal);

    //分割guij
    PL_Str_Seg_G71_2 SegPath2(QList<PL_Finish_Data_G70>&pathG70, int index, double SegVal);

    PL_Finish_Data_G70 SegPath_G72_2(PL_Finish_Data_G70 &pathG70, double SegVal, int type, int LAType);


    //计算G70路径
    QList<QString> CaucleDataG70(QList<PL_Finish_Data_G70> path_G70, bool bSpeed_IsExit, double Speed_F, double startPos_X, double startPos_Z);


    /*
     * 功能：将计算后的粗加工位置替换到相应的G指令中
     * 参数：PL_Finish_Data_G70 Data   -- 粗加工位置数据
     * 参数：pos                       -- 使用的位置（1：起始位置；2：终点位置）
     * 返回值：转换之后的G指令字符串
    */

    QString Pos_To_Str(PL_Finish_Data_G70 Data,int pos);

    QString Pos_To_Str_G73(PL_Finish_Data_G70 Data,int pos, double FSpeed);


    //计算轨迹路径G71二型
    QList<QString> CauclePathG71_2(double FirstPos, double SecondPos, double RectVal, double StartPos_X, double stratPos_Z, PL_Str_Seg_G71_2 data, bool lastFlag, bool lastFlag2, int type, int dir, bool adjustFlag, int firstFlag, QString strF, int dir_Z, double ENdPosZ_G71Start, QList<QString> &drawLst);

    //计算轨迹路径G71二型
    QList<QString> CauclePathG71_2_2(double FirstPos, double SecondPos, double RectVal, double StartPos_X, double stratPos_Z, PL_Str_Seg_G71_2 data, bool lastFlag, bool lastFlag2, int type, int dir, bool adjustFlag, int firstFlag, QString strF, int dir_Z, QList<QString>& drawLst);


    //计算轨迹路径G71二型
    QList<QString> CauclePathG72_2(double FirstPos, double SecondPos, double RectVal, double startPos_X, double startPos_Z, PL_Str_Seg_G71_2 data, bool lastFlag, bool lastFlag2, int type, int dir, bool adjustFlag, int firstFlag, QString strF, double ENdPosX_G72Start, int dirZ_G72, QList<QString> &drawLst);

    //计算轨迹路径G71二型
    QList<QString> CauclePathG72_2_2(double FirstPos, double SecondPos, double RectVal, double startPos_X, double startPos_Z, PL_Str_Seg_G71_2 data, bool lastFlag, bool lastFlag2, int type, int dir, bool adjustFlag, int firstFlag, QString strF, double ENdPosX_G72Start, int dirZ_G72, QList<QString> &drawLst);


    //检查精加工轨迹Z方向是否单调（用于判断G71,G72一型 二型是否能够加工）
    ///返回值 1：单调；2：非单调

    short JudgePath_ZIsMono(QList<PL_Finish_Data_G70> data_FinishData);


    //检查精加工轨迹X方向是否单调（用于判断G71 一型 二型）
    ///返回值： 1：单调，2：非单调

    short JudgePath_XIsMono(QList<PL_Finish_Data_G70> data_FinishData);

    /*
     * 功能：根据G代码指令解析坐标
     * 参数：str_G             --需要解析的G代码
     * 参数： 解析之后的坐标位置
    */

    void Str_GCodePos(QString str_G, QList<GCodePos> &GcodeList, int GCodeProgType, PL_ToolOffset &curToolOffset, PL_WorkCoord& curWordCoord);


    /*
     * 功能：找出进刀方向的最低点
     * 参数：GrpList           --需要解析的路径轨迹
     * 参数：dir               --进刀方向 (1:X进刀方向；2：Z进刀方向)
     * 返回值：无
    */

    void FindLowestPosForList(PL_Finish_Data_Group &GrpList,int dir);

    /*
     *功能：根据进刀最大点最小点生成列表
     * 参数：pos_Max           -- 进刀方向最大值
     * 参数：pos_Min           -- 进刀方向最小值
     * 参数：cutDtp            -- 进刀方向切深量
     * 返回值：中间位置列表
    */
    QList<double> FindListByHighOrLow(double StartPos, double pos_Max, double pos_Min, double cutDtp, int OD_IDType = 1);


    QList<PL_Finish_Data_G70> getFinishData(double startposX, double startposZ, QList<QString> StrLst, int type_G71, int starLineNo, bool &errFlag);

    /*
     * 功能：G代码字符串特殊处理
     * 参数：str_Old       -- 待处理的字符串
     * 返回：处理之后的字符串
    */

    QString SpecifyStr(QString str_Old);

 /*
     * 功能：解析G74,G75指令数据
     * 参数：data_G74_G75      -- 待解析的循环指令
     * 返回值：解析之后的运动指令
    */
    QList<QString> AnalyG74_75(PL_Data_G74_G75 data_G74_G75);


    QList<double> CaucleDataG74_75(double StartPos, double EndPos, double Distance,int type);

    PL_Data_G74_G75 ClearG74_75();



    PL_Finish_Data_Group  copyData(PL_Finish_Data_Group dataBuf);

    /*
     * 功能：解析宏程序转换格式
     * 参数：oldLst        -- 待处理的宏程序
     * 返回： 处理之后的宏程序
    */

    QList<PL_GCodeLine> AnalyMarProg(QList<QString> pathMar, bool MainMar, int &old_StartLNum, int &act_StartNum, short &nErr, int GCodeProgType = 2);


    //检验循环指令数值
    ///G71~G73
    bool JudgeValforG71_73(PL_Finish_Data_Group dataG71_73, int lineNo, bool MainFlag, QString strName_Sub, int lineNo_Sub);

    ///G74~G75
    bool JudgeValforG74_75(PL_Data_G74_G75 &dataG74_75, int lineNo, bool MainFlag, QString strName_Sub, int lineNo_Sub);

    ///G76
    bool JudgeValforG76(PL_Data_G76 dataG76, int lineNo, bool MainFlag, QString strName_Sub, int lineNo_Sub);

    ///G90
    bool JudgeValforG90(PL_DataG90 dataG90, int lineNo, bool MainFlag, QString strName_Sub, int lineNo_Sub);

    ///G92
    bool JudgeValforG92(PL_DataG92 dataG92, int lineNo, bool MainFlag, QString strName_Sub, int lineNo_Sub);

    ///G94
    bool JudgeValforG94(PL_DataG94 dataG94, int lineNo, bool MainFlag, QString strName_Sub, int lineNo_Sub);

    ///G83
    bool JudgeValforG83(PL_DataG83 dataG83, int lineNo, bool MainFlag, QString strName_Sub, int lineNo_Sub);

    ///G84
    bool JudgeValforG84(PL_DataG84 dataG84, int lineNo, bool MainFlag, QString strName_Sub, int lineNo_Sub);


    bool JudgeFormatGCodeEachL(QString &str_G, QString & errStr, int oldLineNo, int &G_Num, QString &strGMode, bool MainFlag, QString strName_Sub, int oldLineNo_Sub);


    QList<PL_GCodeLine> GetMarProg(const QString *path_Mar, QString MarName ,bool MainProg, int &old_StartNum, int &act_StartNum, short &nErr);


    QList<QString> AnalyG71_73_Tal();

    bool JudgeARCIsOk(double posX, double posZ, double posCX, double posCZ, double R)
    {

        double aw2 = sqrt((posX - posCX) * (posX - posCX) + (posZ - posCZ) * (posZ - posCZ)) - R;

        if(fabs(sqrt((posX - posCX) * (posX - posCX) + (posZ - posCZ) * (posZ - posCZ)) - R) > 0.0001)
        {
            return false;
        }
        else
        {
            return true;
        }
    }


    PL_Finish_Data_G70 ClearFData_G70()
    {
        PL_Finish_Data_G70 retFData_G70;

        retFData_G70.FirstFlag = 0;
        retFData_G70.GCodeAlias = 0;
        retFData_G70.inOrDecType = 0;
        retFData_G70.MaxPos_X = 0.0;
        retFData_G70.MaxPos_Z = 0.0;
        retFData_G70.MinPos_X = 0.0;
        retFData_G70.MinPos_Z = 0.0;
        memset(&retFData_G70.m_Pos_ARC,0,sizeof(PL_GCodePos_ARC));
        memset(&retFData_G70.m_Pos_Line,0,sizeof(PL_GCodePos_Line));
        memset(&retFData_G70.Pos_End,0,sizeof(PL_ST_Pos));
        memset(&retFData_G70.Pos_Start,0,sizeof(PL_ST_Pos));
        memset(&retFData_G70.Pos_High,0,sizeof(PL_ST_Pos));
        memset(&retFData_G70.Pos_Right,0,sizeof(PL_ST_Pos));
        memset(&retFData_G70.Pos_Left,0,sizeof(PL_ST_Pos));
        memset(&retFData_G70.Pos_Low,0,sizeof(PL_ST_Pos));

        retFData_G70.Type = 0;
        retFData_G70.Str_Line = "";

        return retFData_G70;
    }


    double CaculePosVal(PL_Finish_Data_G70 data, double Val, int type)
    {

        double retVal(0.0),m_CurPosBuf1_Cau(0.0),m_CurPosBuf2_Cau(0.0);

        switch (type) {

        case 1:

            if(data.m_Pos_Line.type == 3)
            {
                retVal = (Val - data.m_Pos_Line.b)/tan(data.m_Pos_Line.f);



            }
            else if(data.m_Pos_Line.type == 2)
            {
                retVal = data.m_Pos_Line.Pos_Z_St;
            }
            else {
                retVal = data.m_Pos_Line.Pos_Z_En;
            }

            break;

        case 2:

            m_CurPosBuf1_Cau = sqrt(data.m_Pos_ARC.R * data.m_Pos_ARC.R - (Val - data.m_Pos_ARC.Pos_X_Ce) * (Val - data.m_Pos_ARC.Pos_X_Ce)) + data.m_Pos_ARC.Pos_Z_Ce;

            m_CurPosBuf2_Cau = (0.0 - (sqrt(data.m_Pos_ARC.R * data.m_Pos_ARC.R - (Val - data.m_Pos_ARC.Pos_X_Ce) * (Val - data.m_Pos_ARC.Pos_X_Ce)))) + data.m_Pos_ARC.Pos_Z_Ce;

            if(PosIsOkByArc(m_CurPosBuf1_Cau,data.m_Pos_ARC.Pos_Z_St,data.m_Pos_ARC.Pos_Z_En))
            {
                retVal = m_CurPosBuf1_Cau;
            }

            if(PosIsOkByArc(m_CurPosBuf2_Cau,data.m_Pos_ARC.Pos_Z_St,data.m_Pos_ARC.Pos_Z_En))
            {
                retVal = m_CurPosBuf2_Cau;
            }

            break;


        default:
            break;
        }


        return retVal;
    }

    QString match(const QString &string, const QString &startFlag, const QString &endFlag)
    {
        QString itemNames;
        QStringList children = string.split(startFlag);
        for (int i = 0; i < children.size(); i++)
        {
            QString child = children[i];
            int epos = child.indexOf(endFlag);
            //qDebug() << child << epos;
            if(epos >= 0)
            {
                itemNames+=(child.mid(0, epos));
            }
        }
        return itemNames;
    }

    bool IsSameByGCodeMode(QString str_GC, QList<QString> strLst_GC)
    {
        bool retFlag = false;

        for(int i = 0; i < strLst_GC.size();i++)
        {
            if(str_GC == strLst_GC[i])
            {
                retFlag = true;
            }
        }

        return retFlag;
    }


    //判断是否为数字（G码专用）
    bool IsDigitString(QString strSource)
    {
        bool bDigit = false;

        if (strSource.isEmpty())
        {
            return bDigit;
        }

        QByteArray strByteArray = strSource.toLatin1();
        const char *chString = strByteArray.data();

        while (*chString && (*chString>='0' && *chString<='9' || *chString == '.')) chString++;

        if (*chString)
        {
            bDigit = false;
        }
        else
        {
            bDigit = true;
        }

        return bDigit;
    }

    //判断是否为数字（其他使用）
    bool IsDigitString2(QString strSource)
    {
        bool bDigit = false;

        if (strSource.isEmpty())
        {
            return bDigit;
        }

        QByteArray strByteArray = strSource.toLatin1();
        const char *chString = strByteArray.data();

        int ch_Count = 0;

        while (*chString && (*chString>='0' && *chString<='9' || *chString == '.' || *chString == '+' || *chString == '-'))
        {

            if(*chString == '+' || *chString == '-')
            {
                ch_Count++;
            }

            chString++;


        }

        if ((*chString) || (ch_Count > 1))
        {
            bDigit = false;
        }
        else
        {
            bDigit = true;
        }

        return bDigit;
    }


    PL_ST_Pos CauclePathOptiVal(QList<PL_Finish_Data_G70> dataPath, int type,int groupNo)
    {
        PL_ST_Pos retPos;

        memset(&retPos,0,sizeof (PL_ST_Pos));

        switch (type)
        {

        //最高点位
        case 1:
            if(dataPath.size() > 0)
            {
                for (int j = 0; j < dataPath.size(); ++j) {
                    if(dataPath[j].FirstFlag == 0)
                    {
                        retPos = dataPath[j].Pos_High;

                        break;
                    }
                }
            }


            for (int i = 0; i < dataPath.size(); ++i)
            {
                if(i != 0 || groupNo != 0)
                {
                    if(retPos.Pos_X - dataPath[i].Pos_High.Pos_X < 0.001)
                    {
                        retPos = dataPath[i].Pos_High;
                    }
                }
            }

            break;

            //最低点位
        case 2:

            if(dataPath.size() > 0)
            {

                for (int j = 0; j < dataPath.size(); ++j) {
                    if(dataPath[j].FirstFlag == 0)
                    {
                        retPos = dataPath[j].Pos_Low;

                        break;
                    }
                }

            }

            for (int i = 0; i < dataPath.size(); ++i)
            {
                if(i != 0 || groupNo != 0)
                {
                    if(retPos.Pos_X - dataPath[i].Pos_Low.Pos_X > 0.001)
                    {
                        retPos = dataPath[i].Pos_Low;
                    }
                }

            }

            break;

            //最左点位
        case 3:

            if(dataPath.size() > 0)
            {
                for (int j = 0; j < dataPath.size(); ++j) {
                    if(dataPath[j].FirstFlag == 0)
                    {
                        retPos = dataPath[j].Pos_Left;

                        break;
                    }
                }
            }

            for (int i = 0; i < dataPath.size(); ++i)
            {
                if(i != 0 || groupNo != 0)
                {
                    if(retPos.Pos_Z - dataPath[i].Pos_Left.Pos_Z > 0.001)
                    {
                        retPos = dataPath[i].Pos_Left;
                    }
                }
            }

            break;

            //最右点位
        case 4:

            if(dataPath.size() > 0)
            {
                for (int j = 0; j < dataPath.size(); ++j) {
                    if(dataPath[j].FirstFlag == 0)
                    {
                        retPos = dataPath[j].Pos_Right;

                        break;
                    }
                }

            }

            for (int i = 0; i < dataPath.size(); ++i)
            {
                if(i != 0 || groupNo != 0)
                {
                    if(retPos.Pos_Z - dataPath[i].Pos_Right.Pos_Z < 0.001)
                    {
                        retPos = dataPath[i].Pos_Right;
                    }
                }
            }

            break;
        }

        return retPos;
    }

    QString getVal(QString str)
    {

        QString retStr;

        QRegularExpression rx("F(.*?),");

        QRegularExpressionMatch m_Macth = rx.match(str);

        if(m_Macth.hasMatch())
        {
            retStr = m_Macth.captured(1);

            //qDebug() << "retStr = " << retStr;

        }

        return retStr;
    }


    //在数字/小数点和字母之间添加空格

    QString AddSpaceBwtVal_DoulAndLetter(QString str_GL)
    {
        QString retStr;

        for (int i = 0; i < str_GL.size(); ++i)
        {
            if(i>0)
            {

                if(((str_GL[i-1]>='0' && str_GL[i-1] <= '9')||str_GL[i-1] == '.') && (str_GL[i] >= 'A'&&str_GL[i]<= 'Z'))
                {
                    retStr += ' ';
                }
            }
            retStr += str_GL[i];
        }

        return retStr;
    }


    //根据正则表达式获取符合的内容
    QString FindStrByRegExp(QRegularExpression rx,QString str)
    {
        QString retStr;
        QRegularExpressionMatchIterator it = rx.globalMatch(str);
        while (it.hasNext()) {
            QRegularExpressionMatch match = it.next();
            retStr =  match.captured(1);  // captured(1)获取第一个捕获组
        }

        return retStr;
    }

    void MergeCopiesFiles(QString filePath,QStringList* listCopiesFiles)   // 合并副本文件
    {
#if 0
        QFile file;
        QStringList listSavePath = filePath.split(".");
        file.setFileName(listSavePath[0] + ".HMF");

       QStringList m_listLineNum,m_listMode,m_listText;

        if(file.open(QIODevice::ReadOnly))
        {
            QTextStream ioStream(&file);
            ioStream.setCodec(QTextCodec::codecForName("utf-8"));
            QString temp;
            while(!ioStream.atEnd())
            {
                temp = ioStream.readAll();
            }
            file.close();
    #ifdef Q_OS_LINUX
       QStringList ListTemp =  temp.split("\r");
    #else
       QStringList ListTemp =  temp.split("\n");
    #endif
            for (int i = 0; i < ListTemp.length(); i++)
            {
                if(ListTemp[0].indexOf("./_") > -1)
                {
                    QStringList ListTemp_1 =  ListTemp[0].split("./_");

                    if(ListTemp_1.length() == 3)
                    {
                        m_listLineNum.append(ListTemp_1[0]);
                        m_listMode.append(ListTemp_1[1]);
                        m_listText.append(ListTemp_1[2]);
                    }
                }
            }
        }

        if(m_listLineNum.length() > 0)
        {
            for (int i = 0; i < m_listLineNum.length(); i++)
            {
                if(m_listMode[i] == "1")
                {
                    listCopiesFiles->removeAt(m_listLineNum[i].toInt());
                }
                else if(m_listMode[i] == "2")
                {
                    listCopiesFiles->replace(m_listLineNum[i].toInt(),m_listText[i]);
                }
                else if(m_listMode[i] == "3")
                {
                    listCopiesFiles->insert(m_listLineNum[i].toInt(),m_listText[i]);
                }
            }
        }
#endif

        QFile file;
        QStringList listSavePath = filePath.split(".");
        file.setFileName(listSavePath[0] + ".HMF");
        QStringList m_listLineNum;
        QStringList m_listMode;
        QStringList m_listText;

        QFileInfo fileinfo(listSavePath[0] + ".HMF");
        if(fileinfo.isFile())
        {
            if(file.open(QIODevice::ReadOnly))
            {
                QTextStream ioStream(&file);
                ioStream.setCodec(QTextCodec::codecForName("utf-8"));
                QString temp;
                QStringList ListTemp;
                while(!ioStream.atEnd())
                {
                    temp = ioStream.readLine();
                    if(temp.indexOf("\n") > -1)
                    {
                        temp = temp.replace(QString("\n"), QString(""));
                    }
                    if(temp.indexOf("\r") > -1)
                    {
                        temp = temp.replace(QString("\r"), QString(""));
                    }
                    if(temp.indexOf("./_") > -1)
                    {
                        ListTemp.append(temp);
                    }
                }
                file.close();
//        #ifdef Q_OS_LINUX
//           QStringList ListTemp =  temp.split("\r");
//        #else
//           QStringList ListTemp =  temp.split("\n");
//        #endif
                for (int i = 0; i < ListTemp.length(); i++)
                {
                    if(ListTemp[i].indexOf("./_") > -1)
                    {
                        QStringList ListTemp_1 =  ListTemp[i].split("./_");

                        if(ListTemp_1.length() == 3)
                        {
                            m_listLineNum.append(ListTemp_1[0]);
                            m_listMode.append(ListTemp_1[1]);
                            m_listText.append(ListTemp_1[2]);
                        }
                        else
                        {
                            //emit SendPromptInfo("文件副本异常");
                        }
                    }
                }
            }
            if(m_listLineNum.length() > 0)
            {
                for (int i = 0; i < m_listLineNum.length(); i++)
                {
                    if(m_listText[i].indexOf("\n") > -1)
                    {
                        m_listText[i] = m_listText[i].replace(QString("\n"), QString(""));
                    }
                    if(m_listText[i].indexOf("\r") > -1)
                    {
                        m_listText[i] = m_listText[i].replace(QString("\r"), QString(""));
                    }
                    if(m_listMode[i] == "1")
                    {
                        //qDebug()<<"m_listLineNum[i].toInt() = " <<m_listLineNum[i].toInt();
                        listCopiesFiles->removeAt(m_listLineNum[i].toInt());
                    }
                    else if(m_listMode[i] == "2")
                    {
                        listCopiesFiles->replace(m_listLineNum[i].toInt(),m_listText[i]);
                    }
                    else if(m_listMode[i] == "3")
                    {
                        listCopiesFiles->insert(m_listLineNum[i].toInt(),m_listText[i]);
                    }
                }
            }
        }
    }


    //查找循环代码G71~G73的加工轨迹轮廓
    QList<QString> FindPathforG71_73(int startLine, int endLine, int startIndex, bool &errFlag, QString &errStr, int oldLine, int &oldNum_Start, int &oldNum_End);


    /*
     * 读取子程序
    */

    QList<QString> GetChildProg(QString pth_Child);

    /*************加载子程序，保存子程序时调用***********/

    /*
     * 参数：path_Child            -- 子程序文件的路径
     * 参数：str_ChildName         -- 子程序名字
     * 参数：Num_carry             -- 子程序执行次数
     * 参数：oldNum                -- 原始行号
     * 参数：actNum                -- 实际行号
     * 参数：errId                 -- 报错代码（0：无错误；1：错误）
     * 参数：curNoPel              -- 当前子程序调用的层数（1,2,3,4,.....)
     * 参数：flag_M99              -- 当前子程序是否包含M99
     * 参数：nLine_N_M99           -- 当前子程序M99返回的行号
     * 参数：NumPeil_Sub           -- 子程序的层数
     * 参数：No_Sub                -- 子程序同一层调用的序号
     * 返回：获得的子程序列表
    */

    QList<PL_GCodeLine> LoadChildProgra(const QString *path_Child_NoName,QString path_Child, QString str_ChildName,int Num_carry,int &oldNum, int &actNum, int&actNumBuf, short&errId,int curNoPel, bool&flag_M99, QString& nLine_N_M99,int NumPeil_Sub,int No_Sub);



    /*
     * 功能：将子程序拼接进主程序中（使用状态机）
     * 参数：MainProg          -- 待拼接的主程序
     * 参数：MainProg          -- 待拼接的子程序
     * 返回：拼接组合完成的程序
    */

    QList<PL_GCodeLine> MackUpChildToMain(QList<PL_GCodeLine> MainProg, QMap<QString,QList<PL_GCodeLine>> MapChild,bool outFlag = true);


    /*
     * 参数：path_Child            -- 子程序文件的路径
     * 参数：str_ChildName         -- 子程序名字
     * 参数：Num_carry             -- 子程序执行次数
     * 参数：oldNum                -- 原始行号
     * 参数：actNum                -- 实际行号
     * 参数：errId                 -- 报错代码（0：无错误；1：错误）
     * 参数：curNoPel              -- 当前子程序调用的层数（1,2,3,4,.....)
     * 参数：flag_M99              -- 当前子程序是否包含M99
     * 参数：nLine_N_M99           -- 当前子程序M99返回的行号
     * 参数：NumPeil_Sub           -- 子程序的层数
     * 参数：No_Sub                -- 子程序同一层调用的序号
     * 返回：获得的子程序列表
    */

    QList<PL_GCodeLine> LoadChildProgra_G65(const QString *path_Child_NoName,QString path_Child, QString str_ChildName,int Num_carry,int &oldNum, int &actNum, int&actNumBuf, short&errId,int curNoPel, bool&flag_M99, QString& nLine_N_M99,int NumPeil_Sub,int No_Sub);



    /*
     * 功能：计算G76路径转为G92
    */

    QList<QString> CaucleDataG76(PL_Data_G76 data_G76);


    QList<QString> CaucleDataG90(PL_DataG90 data_G90);

    PL_DataG90 ClearG90();


    /*
     * 功能：计算路径及判断格式
     * 参数：oldLst        --  待处理G代码字符列表
     * 参数：nErr          --  错误标识 （0:无错误；1：报错）
     * 返回：计算之后的G代码字符列表
    */

    short caucleDataLst(QList<PL_GCodeLine> oldLst, int GCodeProgType);

    /*
     * MarcoProgFlag: 宏程序解析的标识 0：非宏程序；1：宏程序
    */

    short caucleDataLst2(QList<PL_GCodeLine> oldLst, int GCodeProgType,int MarcoProgFlag = 0, bool JumpToFlag = false, int nLine_JumpTo = 0, int type_JumpTo = 1,int NumPeilSub_JumpTo = 0,int NoSameSub_JumpTo = 0, int nLineSub_JumpTo = 0, bool queryGcodeOfnLine = true,bool PitchLoad = false);

    short caucleDataLst3(QList<PL_GCodeLine> oldLst, int ToolNum, int ToolEdgeNum,int GCodeProgType,bool Mode_Opera = false,int MarcoProgFlag = 0, bool JumpToFlag = false, int nLine_JumpTo = 0, int type_JumpTo = 1,int NumPeilSub_JumpTo = 0,int NoSameSub_JumpTo = 0, int nLineSub_JumpTo = 0, bool queryGcodeOfnLine = true,bool PitchLoad = false);

    QString FChangeByG71_73(QString str, QString str_FSpeed);

    //根据刀偏号找出相应的刀偏参数
    void FindToolOffSetByToolNum(int toolNum, PL_ToolOffset& toolOffset);

    //

//   QStringList JudgeGcodeMode(QString str_Gcode);


   //
   QList<PL_GCodeType> AddGCodeMode(PL_GCodeType GCodeMode, bool &curIsAdd);

   QString AddM_Mode(QString str_M,QString str_GMTMode);

   QString AddF_Mode(QString str_F, QString strGMode);

   //

   bool JudgeGCodeIsSameGroup(PL_GCodeType str_GcodeOld, PL_GCodeType str_GCodeNew);


    //遍历查找主程序中调用的宏程序

    QList<PL_GCodeLine> FindProg_ByLst(QString No_Mar, QString Name_Mar, bool MainMar , int &oldNum, int &actNum, short &nErr, int GCodeType = 2);


    PL_DataG92 ClearG92();

    QString MakeUpGcmd(QString strOld, PL_DataG92 dataG92);


    QList<QString> CaucleDataG92(PL_DataG92 dataG92);


    QList<QString> CaucleDataG94(PL_DataG94 dataG94);

    PL_DataG94 ClearG94();


    //分解G83
    QList<QString> CaucleDataG83(PL_DataG83 dataG83);

    PL_DataG83 ClearG83();

    /*
     *
    */
    QList<QString> CaucleDataG84(PL_DataG84 dataG84);

    PL_DataG84 ClearG84();

    //G32
    //QList<QString>


    //保存G代码库与M代码库

    void SaveGAndMCmdToLib();


    //查找G70轨迹的索引
    int FindIndexByLstLoop(int startL, int endL, QList<PL_Data_Loop> curLstDataLoop, double &startPosX, double &startPosZ);


    /*
     * 功能：用于宏程序中的格式判断及计算
     * 参数：oldLst                --待处理的G指令列表
     * 参数：GCodeProgType         -- GCode编程类型（1：半径；2：直径）
     * 返回：错误信息               -- 0：无报错；1报错
    */

    short caucleDataLstMar(QList<QString> &curLine, int GCodeProgType);


    /********************处理宏程序变量（编译器，解释器）********************/
    /*
     * 编写时间：2024-5-30
     * 编写人员：张军委
     * 版本：Ver 1.0.0.1
    */

    /*
     * 功能：识别变量(#数值)及运算符号（+,-,*,/,=）,
        /// IF WHILE ELSE GOTO
        /// 条件比较（GT(>),LT(<),EQ(==), GE(>=),LE(<=),NE(<>)）
     * 参数：oldLst        -- 子程序
    */

    QList<PL_GCodeLine> ResolutGCmdLine(QList<QString> strold, int GCodeType, int stLine, int nLine_Sub = 0, int NoSame_Sub = 0, int NumPleOfChild = 0);

    /*
     * 功能：查询宏程序中的WHILE循环部分指令并将其分割出来
     *  ///记录WHILE条件行号，WHILE循环部分起始行号，结束行号； ENDWHILE所在行号，循环部分具体指令(QList<QString>)
     * 参数：oldLst                --  待识别的宏程序原始G代码指令列表
     * 返回值：QList<PL_WHILE_TYPE_Marco>  -- WHILE循环体本身信息结构体列表
    */

    QList<PL_WHILE_TYPE_Marco> ResolutWhile(QList<QString>  oldLst);


    /*
     * 功能：查询宏程序中的IF条件判断指令并查询行号
     * 参数：oldLst            -- 待识别的宏程序原始G代码指令列表
     * 返回值：QList<PL_IF_TYPE_Marco>      -- IF信息结构体列表
    */
    QList<PL_IF_TYPE_Marco> ResolutIF(QList<QString> oldLst);

    /*
     * 功能：将表达式进行分割解析（解析规则：先[] 再* / 最后 + -）
     * 参数: str_Exp          -- 待分割解析的表达式字符串
     * 返回：计算之后的数值
    */

    double ResolutMarExp(QString str_Exp, QList<PL_VarParam_Marco>& VarLst);


    /*
     * 功能：将去除括号之后的表达式解析计算
     *
    */
    void CaucleMarDataExp(QString str_Exp,QList<QString>& dataStr_List);

    void AddOrChangeLstMarco(PL_VarParam_Marco Var_Marco);

    //根据表达式计算出出数值
    double GetDataByExpress(QList<QString> dataStr);


    QString GetVarMarcoByLst(QString Str_Marco);

    QList<PL_StrRes_exp> ResoulteStr_Exp(QString str_Exp);


    void GetInfoByStr_Exp(QString str_Exp, QRegExp rx, QList<PL_IndexInfo_Exp> &Index_Lst, QList<QString>&StrContent_Lst, int&count_Lst);


    void PolishStr_Exp(QString&Str_Exp);

    void ResoluteStrExpByIndex(QString Str_Exp, QList<PL_StrRes_exp> &StrResExpLst , QList<PL_IndexInfo_Exp> Index_Lst, QList<QString> StrContent_Lst, int count_Lst);

    //计算空号中的内容
    double CaucleDataInBracket(QList<PL_StrRes_exp> &StrResExpLst);

    double ResoluteStrInBracket(QString Str_Bracket);

    //double CaucleDataExp(QList<PL_StrRes_exp> &StrResExpLst);

    void ChangeSymbInMarco(QString &Str_Marco);

    void ChangeSymbInMarco(QList<QString>&StrLst_Marco);

    QList<PL_Str_Exp_Line> CaucleLoopWhile(PL_WHILE_TYPE_Marco WhileType_Marco, QList<QString> strCond, QList<QString> oldLst,bool& bGOTOFlag, int& GOTOLine);


    QList<QString> ResoluteCond(QString str_Cond);

    PL_Finish_Data_Group ClearDataGrp();

    void CaucleMaxMinValue(PL_Finish_Data_G70 &dataGrp);

    void CaucleVarmForG65(double Val, QString str);






    QString getValByCmdAndSpace(QRegularExpression rx, QString strL)
    {
        QString retStr;

        QRegularExpressionMatch m_Match = rx.match(strL);

        if(m_Match.hasMatch())
        {
            retStr = m_Match.captured(1);
        }

        return retStr;
    }

    QString getValByCmdAndSpace2(QChar ch,QString strL)
    {
        QString retStr;

        QStringList m_StrBufLst = strL.split(" ");

        for (int i = 0; i < m_StrBufLst.size(); ++i) {

            QString strbuf = m_StrBufLst[i];


            if(strbuf[0] == ch)
            {
                retStr = strbuf.mid(1,strbuf.size() - 1);
            }

        }

        return retStr;
    }

    QString AnalyDataFinishForG71_73(QString str_finish,int GCodeType)
    {
        QString retStr = str_finish;

        QString str_Num;

        if(str_finish.contains("X"))
        {
            QStringList strLst = str_finish.split(" ");

            for(int i = 0; i < strLst.size(); ++i)
            {
                QString strBuf = strLst[i];

                char ch = strBuf[0].toLatin1();

                switch (ch) {

                case 'X':

                    str_Num = strBuf.mid(1,strBuf.size() - 1);

                    if(GCodeType)
                    {
                        retStr = retStr.replace(strBuf,QString("X") + QString::number(str_Num.toDouble()/2.0,'f',3));
                    }

                    break;

                }
            }
        }

        return retStr;

    }


    //坐标清除
    void setCoorInit();



private:

    QString str_CurGFunc;

    QList<Line_G> m_StrList;

    QList<Line_G> m_StrList2;


    /**********限制参数**********/
    double MaxVal_X;
    double MinVal_X;
    double MaxVal_Y;
    double MinVal_Y;
    double MaxVal_Z;
    double MinVal_Z;
    double MinVal_A;
    double MaxVal_A;
    double MinVal_B;
    double MaxVal_B;

    double MinVal_F;
    double MaxVal_F;

    double MinVal_ARCLength;


    QList<GCodeStandInfo> m_GFuncArry; //G功能库
    QList<uint> m_MFuncArry; //M功能库
    int m_nNLimit[2], m_nFLimit[2], m_nSLimit[2];	//N、F、S取值范围
    double m_fCoordLimit[6];
    //QList<MyLineBuf*>* m_pLineBufferList;
    QString m_str;
    QList<QString> m_NCCodeErr;


    QList<GCodePos> m_GCPosList;

    /*定义常量Π*/
    const double PI = 3.141592653589793;

    int             m_MachineType;


    QList<QString> m_List_GCodeMode;


    //记录G70~G73行号
    QList<PL_G_Turn_Caucle> m_List_GTurn;

    //保存原始G代码
    QList<QString> m_Str_G_Orig;

    QString     Str_O;



    //记录G71中数据
    //QList<PL_Rough_Data_G71> m_Rough_Data_G71;

    //记录G71粗车加工轨迹的起始位置(行号)
    QList<int> m_LineNum_G71;

    bool m_TurnG_IsExit = false;

    PL_Finish_Data_Group  m_Data_Grp;

    QList<PL_Data_Loop> m_Str_Grop;             //保存不同G71精加工轨迹路径

    QList<PL_Data_Loop> m_Str_Grp_Rough;        //粗加工执行轨迹

    QList<Line_G> m_SendList;

   QList<PL_Prog_Mar> m_Lst_Mar;

   QList<PL_Prog_Mar> m_LstMar_Main;

   QList<QString> m_SendLst;

   QList<PL_Prog_Sub> m_LstProg_Sub;


   QList<PL_VarParam_Marco> VarLst;

   QList<PL_WHILE_TYPE_Marco> m_WhileTypeLst;

   QList<PL_Str_Exp_Line> m_StrExpLst;

   PL_CurAxisPos        m_CurAxesPos;

   QList<QList<PL_GCodeType>>   m_strLst_GCodeHigh;

   QList<PL_ToolOffset> m_ToolOffsetLst;

   PL_MechinalPos m_MechinalPos;

   QList<PL_WorkCoord> m_WorkCoordLst;

   int m_OldLineMax;

   QList<QString> m_StrLst_GCodeCompe;          //需要补偿的Gcode (断点继续)

   QList<PL_GCodeLine> m_oldLst;

   int m_ToolNum = 0;
   int m_ToolEdgeNum = 0;
   bool m_Mode_Opera = false;
   int m_type = 0;
   int m_GCodeProgType = 2;
   bool m_JumpToFlag = false;
   int m_nLine_JumpTo = 0;
   int m_type_JumpTo = 1;
   int m_NumPeilSub_JumpTo = 0;
   int m_NoSameSub_JumpTo = 0;
   int m_nLineSub_JumpTo = 0;
   bool m_queryGcodeOfnLine = true;
   bool m_PitchLoad = false;



   bool m_StartG71Flag = false, m_StartG74Flag = false, m_StartG76Flag = false, m_StartG70Flag = false,
   m_StartG90Flag = false, m_StartG92Flag = false, m_StartG94Flag = false, m_StartG83Flag = false,
   m_StartG84Flag = false, m_IsRelateFlag = false, m_NCCodeErrFlag = false;

   int CurCount_G71 = 0;


   QString strBuf_L,strBuf_F,strBuf_L2,strLineBuffer,strInfo,strBuf_G76,strBuf_L_G71,str_All,str_All_Orig,strBufSave_G71,strBufSave;

   PL_G_Turn_Caucle m_Buf_GTurn;

  //G71需要计算粗刀路径的数据
  PL_Rough_Data_G71 m_RoughData_G71;

  QList<QString> m_FinishLst_G70;

  bool FIsExit_G70 = false;



  PL_Data_G74_G75 m_Data_G74_75;

  PL_Data_G76     m_Data_G76;

  int             m_CurToolNum = 0;

  PL_ToolOffset m_ToolOffsetBuf;


  int m_CodePos2 = 0;



  PL_Data_Loop m_Loop_Data;

  double m_CurRoughMargin_X = 0.0,m_CurFinishMargin_X = 0.0,
          m_CurRoughMargin_Z = 0.0,m_CurFinishMargin_Z = 0.0,
          m_CurCutDpt_X = 0.0,m_CurRetVal = 0.0;

  Line_G m_LineG_Buf;

  int m_CurType_Line = 0,nReptCount = 0,nResult = 0;     //当前行加工轨迹类型 0:无；1:直线；2:圆弧

   double fVal_End = 0,fVaL_Save  = 0;

   int     m_CurCutDpt_Dir = 0;

   int  nFuncVal = 0,nErr = 0,Val_M307 = 0;
   uint  nFuncVal_UI = 0;

   QString strBufSave_3;



   int m_CurType_G71_73 = 0; //1:G71 2:G72 3:G73



  GCodePos m_GCodePos;

  //int nResult = 0;
  int nLineCount = 0;
  QString strSourPath;

  int         FlatFlag = 1;               //用于判断当前G02,G03是否为顺/逆时针
                                              //1：ZX平面（G18）    2：XY平面（G17） 3：YZ平面（G19）


  QStringList LstBuf;


  //用于保存精车轨迹
  QList<PL_Finish_Data_G70>  m_List_Finish_Data;

  QList<QString> m_RoughStr_Caucle;                   //计算出来的粗加工轨迹


  //用计算G01,G02,G03,G04出现次数
  int m_G_Num = 0;

  int nLine = 0,nLineBuf = -1,nLineAct = -1,type = 0 ,nLine_Sub = 0,NumPeil_Sub = 0,NoSame_Sub = 0;

   QString strErrLine, strErrType, strErrCh,str_Rule,str_T;

  //bool NCCodeErrFlag = false;

  double atan_Val = 0.0;

      //此方式以机械坐标为基准计算坐标

  double		MechPos_XBuf_St = 0;

  double		MechPos_YBuf_St = 0;

  double		MechPos_ZBuf_St = 0;

  double      MechPos_ABuf_St = 0;

  double      MechPos_BBuf_St = 0.0;

  double		MechPos_XBuf_En = 0;

  double		MechPos_YBuf_En = 0;

  double		MechPos_ZBuf_En = 0;

  double      MechPos_ABuf_En = 0;

  double      MechPos_BBuf_En = 0.0;



  double		Pos_XBuf_St = 0.0;

  double		Pos_YBuf_St = 0.0;

  double		Pos_ZBuf_St = 0.0;

  double      Pos_ABuf_St = 0.0;

  double      Pos_BBuf_St = 0.0;

  double		Pos_XBuf_En = 0.0;

  double		Pos_YBuf_En = 0.0;

  double		Pos_ZBuf_En = 0.0;

  double      Pos_ABuf_En = 0.0;

  double      Pos_BBuf_En = 0.0;

  double		Pos_XBuf_St2 = 0.0;

  double		Pos_ZBuf_St2 = 0.0;


  double		Pos_XBuf_En2 = 0.0;

  double		Pos_ZBuf_En2 = 0.0;


  double      m_PosX_G70_2 = 0.0, m_PosZ_G70_2 = 0.0,m_StartPosG70_X =0.0, m_StartPosG70_Z = 0.0;


  //int      nFuncVal(0);
  double   fNumOfFunc=0.0;

  PL_WorkCoord m_WorkCoorBuf;





  GCodeType m_BufGType;

  QList<QString> m_Str_G74;

  QList<QString> m_Str_G76;

  QList<QString> m_Str_G90;

  QList<QString> m_Str_G92;

  QList<QString> m_Str_G94;

  QList<QString> m_Str_G83;

  QList<QString> m_Str_G84;


  bool m_SaveGCmdIsG83 = false;
  bool m_SaveGCmdIsG90 = false;
  bool m_SaveGCmdIsG92 = false, m_SaveGCmdIsG92_2 = false;
  bool m_SaveGCmdIsG94 = false;
  bool m_SaveGCmdIsG84 = false;

  int m_CountL_G83 = 0,m_CountL_G84 = 0;

  //保存圆弧信息Buf
  GCodePos_ARC m_GCPos_ARC;

  bool MotionFlag_G70 = false;

  bool G02_IsExit2 = false;

  bool G03_IsExit2 = false;

  bool G00_IsExit2 = false;

  bool G01_IsExit2 = false;


  bool G02_IsExit = false;

  bool G03_IsExit = false;

  bool G00_IsExit = false;

  bool G01_IsExit = false;

  int m_Index_G71_72_73 = -1;

  bool m_CurGCmdIs_G71 = false, m_CurGCmdIs_G73 = false;
  bool m_CurLineIsGCmdIs_G71_PQ = false;

  int m_CurGCmd_Loop = NO_LOOP,m_CurGL_Loop = NO_0_LINE,m_SaveGCmd_Loop = NO_LOOP;

  //T指令
  bool TIsExitFlag = false;

  //判断当前是否是直线
  bool LineFlag = false;

  bool m_CurIsFinishG_L = false;
  bool m_CurIsFinishGBuf_L = false;
  bool m_CurIsFinishGL = false;

  bool  IsOFlag = false;

  bool GIsG04Flag = false;

  QString str_O, str_N;


  //G92专用
  bool m_GCmdIsG92 = false, m_GCmdIsG92_2 = false;

  PL_DataG92 m_dataG92,m_dataG92_2,m_CurdataG92;


  int CurCount_G92 = 0, CurCount_G92_2 = 0;

  int JCLineNoJudge_Act = 0,JCLineNoJudgeSub_Act = 0;          //跳段记录起始行行数

  PL_DataG90 m_dataG90;


  bool m_GCmdIsG90 = false;

  PL_DataG94 m_dataG94;


  PL_DataG83 m_dataG83;

  PL_DataG84 m_dataG84;

  bool m_GCmdIsG94 = false;

  bool m_GCmdIsG83 = false;

  bool m_GCmdIsG84 = false;

  bool StartJumpToFlag = false;

  bool JumpIsFirstFlag = true;

  bool CurIsG70_76 = false;

  bool m_LoopFlag = false;


  ToolOffset m_curToolParam1;
  WorkCoord m_CurWorkCoord2;

  int m_StartLineNo_G71 = -1, m_EndLineNo_G71 = -1;

  double m_FSpeedAll = 0.0;

  int m_Loop_Num = 0;

  QList<QString> m_StrLst_Draw;

};

#endif // MYNCTRASLATE_H
