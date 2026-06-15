#include "myglobalvaldef.h"

ST_KeyVal MyGlobalValDef::m_KeyVal_App_PMAC;
ST_KeyVal MyGlobalValDef::m_KeyVal_PMAC_App;
ST_Light MyGlobalValDef::m_Light;

QList<QString> MyGlobalValDef::g_CmdList_Pitch;

//QList<QByteArray> MyGlobalValDef::m_List_RevData_Pend;


/*记录X~C轴脉冲当量*/
double MyGlobalValDef::g_Pulse_Equilva[8] = {-1.0,-1.0,-1.0,-1.0,-1.0,-1.0};

/*螺距补偿文件中的原始坐标位置与补偿值*/
QList<double> MyGlobalValDef::g_PosOrig_Pitch[8];
QList<double> MyGlobalValDef::g_offsetOrig_Pitch[8];

/*用于对螺距补偿界面列表刷新数据*/
QList<double> MyGlobalValDef::g_PosBufOrig_Pitch[8];
QList<double> MyGlobalValDef::g_offsetBufOrig_Pitch[8];


/*螺距补偿规则排序之后的坐标位置与补偿值*/
QList<double> MyGlobalValDef::g_PosSort_Pitch[8];
QList<double> MyGlobalValDef::g_offsetSort_Pitch[8];

/*保存X~C轴的起始点，终点，间隔距离*/
double MyGlobalValDef::g_StartPos_Pitch[8] = {0.0,};
double MyGlobalValDef::g_EndPos_Pitch[8] = {0.0,};
double MyGlobalValDef::g_InterV_Pitch[8] = {0.0,};

/*螺距补偿前置设置参数(7个轴)*/
double MyGlobalValDef::g_StartPos_PreParam_Pitch[8] = {0,};
double MyGlobalValDef::g_EndPos_PreParam_Pitch[8] = {0,};
double MyGlobalValDef::g_DistVal_PreParam_Pitch[8] = {0,};
int    MyGlobalValDef::g_LaserType_PreParam_Pitch[8] = {0,};
double MyGlobalValDef::g_BackLash_Pitch[8]={0,};
double MyGlobalValDef::g_ZeroPosOffSet[8] = {0,};

double MyGlobalValDef::g_BackLash_x87 = 0.03;


/*控制卡螺补单位值*/
double MyGlobalValDef::g_Ctr_Card_Pitch = 1.0/16.0;

/*开启初始化螺补参数*/
bool MyGlobalValDef::g_StartPitch_Flag = false;

//多线程处理完成3000条指令的标识
bool MyGlobalValDef::g_Flag_3000 = false;

bool MyGlobalValDef::g_Flag_Judge_4000 = false;

bool MyGlobalValDef::g_Flag_3000_2 = false;

bool MyGlobalValDef::g_Flag_Judge_4000_2 = false;

MyNCTraslate* MyGlobalValDef::m_NCTraslate2 = new MyNCTraslate();

//多线程处理完成计算GCode
bool MyGlobalValDef::g_CaucleDone = false;

//多线程处理完成计算发生绘图信号
bool MyGlobalValDef::g_CaucleDone2 = false;

//多线程处理完成判断GCode格式
bool MyGlobalValDef::g_JudgeDone = false;

//处理报错标识
bool MyGlobalValDef::g_ErrFlag = false;

bool MyGlobalValDef::g_ResetDone =  true;

QList<QString> MyGlobalValDef::g_ErrStrLst;

QList<QString> MyGlobalValDef::g_NewGCodeLst;

QList<GCodePos> MyGlobalValDef::g_GCodeLst;

QList<QStringList> MyGlobalValDef::g_GCodeModeHighLst;

QList<QString> MyGlobalValDef::g_GMLst;

QList<QString> MyGlobalValDef::m_GCodeLst;

QList<PL_Prog_Sub> MyGlobalValDef::m_SubStrLst;

