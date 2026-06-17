#ifndef MYGLOBALVALDEF_H
#define MYGLOBALVALDEF_H

#include <stdint.h>
#include <QList>
#include "mynctraslate.h"

enum CPL
{
    Manuf_Level,            //制造商
    Seriver_Level,          //管理维修人员
    Manager_Level,          //经理级别
    Gover_Level,            //主管级别
    User_Level              //用户级别
};


typedef struct KeyVal
{
    uint32_t P_2092;        //0~23使用（按位表示，定义参照表格P2092点位定义）；24~31预留
    union {
        uint32_t P_2093;    //0~23使用（按位表示，定义参照表格P2093点位定义）；24~31预留
        uint32_t P_2903;    //兼容旧代码命名，实际对应 P2093
    };

    uint32_t P_2094;        //0~23使用（按位表示，定义参照表格P2094点位定义）；24~31预留

    int      P2002;

    int      MainAxesRatio; //主轴倍率
    int      FeedRatio;     //进给倍率



}ST_KeyVal;



typedef struct Light
{

    uint16_t light_1;
    uint16_t light_2;
    uint16_t light_3;
    uint16_t light_4;

}ST_Light;

class MyGlobalValDef
{


public:

    static ST_KeyVal m_KeyVal_App_PMAC;     //从APP->PMAC下发的指令（参照表格面板输入定义）

    static ST_KeyVal m_KeyVal_PMAC_App;     //从PMAC->APP读取的灯指令（参照表格面板输出灯定义）

    static ST_Light m_Light;                //解析之后对应的灯亮（App->面板）

    /*记录X~C轴脉冲当量*/
    static double g_Pulse_Equilva[8];

    /*螺距补偿文件中的原始坐标位置与补偿值*/
    static QList<double> g_PosOrig_Pitch[8];
    static QList<double> g_offsetOrig_Pitch[8];

    /*用于对螺距补偿界面列表刷新数据*/
    static QList<double> g_PosBufOrig_Pitch[8];
    static QList<double> g_offsetBufOrig_Pitch[8];


    /*螺距补偿规则排序之后的坐标位置与补偿值*/
    static QList<double> g_PosSort_Pitch[8];
    static QList<double> g_offsetSort_Pitch[8];

    static QList<QString> g_CmdList_Pitch;

    /*螺距补偿前置设置参数(7个轴)*/
    static double g_StartPos_PreParam_Pitch[8];
    static double g_EndPos_PreParam_Pitch[8];
    static double g_DistVal_PreParam_Pitch[8];
    static int    g_LaserType_PreParam_Pitch[8];

    static double g_BackLash_Pitch[8];

    static double g_ZeroPosOffSet[8];

    static double g_BackLash_x87;


    /*保存X~C轴的起始点，终点，间隔距离*/
    static double g_StartPos_Pitch[8];
    static double g_EndPos_Pitch[8];
    static double g_InterV_Pitch[8];

    /*控制卡螺补单位值*/
    static double g_Ctr_Card_Pitch;

    /*开启初始化螺补参数*/
    static bool g_StartPitch_Flag;

    //多线程处理完成3000条指令的标识
    static bool g_Flag_3000;

    static bool g_Flag_Judge_4000;

    static bool g_Flag_3000_2;

    static bool g_Flag_Judge_4000_2;

    //多线程处理完成计算GCode
    static bool g_CaucleDone;

    //多线程处理完成计算发生绘图信号
    static bool g_CaucleDone2;


    //多线程处理完成判断GCode格式
    static bool g_JudgeDone;

    static MyNCTraslate* m_NCTraslate2;

    static bool g_ErrFlag;

    static bool g_ResetDone;

    static QList<QString> g_ErrStrLst;

    static QList<QString> g_NewGCodeLst;

    static QList<GCodePos> g_GCodeLst;

    static QList<QStringList> g_GCodeModeHighLst;

    static QList<QString> g_GMLst;

    static QList<QString> m_GCodeLst;

    static QList<PL_Prog_Sub> m_SubStrLst;

   // static QList<QByteArray> m_List_RevData_Pend;
};

#endif // MYGLOBALVALDEF_H
