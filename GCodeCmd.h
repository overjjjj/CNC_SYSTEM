#ifndef GCODECMD_H
#define GCODECMD_H

#include <QString>
#include <math.h>
#include <QVector>
#include <QList>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QStringList>


#ifndef TestDebug

#define  TestDebug 0

#endif


enum GFUNCTYPE_LOOP
{
    NO_LOOP = 0,
    LOOP_G71,
    LOOP_G72,
    LOOP_G73,
    LOOP_G74,
    LOOP_G75,
    LOOP_G76,
    LOOP_G83,
    LOOP_G84,
    LOOP_G90,
    LOOP_G92,
    LOOP_G94,



    LOOP_G70
};

enum GFUNCNUML_LOOP
{
    NO_0_LINE = 0,
    NO_1_LINE,
    NO_2_LINE,
};

enum GFUNC_TYPE {
    INTERP_GRP = 0, //G00,01,02,03,33
    PLANE_GRP,    //G17,G18,G19
    TCOMP_GRP,	  //G40,41,42
    OFFSET_GRP,   //
    LOOP_GRP,	  //
    DIM_GRP,	  //G90,91
    FEED_GRP,	  //
    SPIN_GRP,	  //
    NONMODAL_GRP  //G04,07,09,28,29,52,53,60 非模态指令
};
enum MFUNC_TYPE {
    PRGEXEC_GRP = 0,
    SPINST_GRP,
    COOL_GRP
};

enum GCodeCmd
{
    //00组非模态指令
    G04 = 0,
    G09,
    G27,
    G28,
    G29,
    G30,
    G31,
    G50,
    G52,
    G53,
    G92,
    G92_1,

    //01组运动相关指令
    G00,
    G01,
    G01_1,
    G02,
    G03,
    G05,
    G06_2,
    G06_3,
    G07_1,
    G07_2,
    G07_3,

    G12_1,
    G13_1,



    //02组(添加进给速度)
    G96,
    G97,
    G98,
    G99,
    //03组尺寸方式指令
    G90,
    G90_1,
    G91,
    G91_1,

    //04组(螺纹加工指令)
    G32,
    G76,

    //05组进给方式指令
    G94,
    G95,

    //06组单位指令
    G20,
    G21,

    G32_1,
    G33,
    G34,




    //07组刀具直径偏置
    G40,
    G41,
    G42,

    //08组
    G25,
    G26,

    //09组(车削加工)
    G70,
    G71,
    G72,
    G73,
    G74,
    G75,

    //10组(钻孔攻丝指令)
    G80,
    G83,
    G84,
    G87,
    G88,

    //11组

    //12组

    //13组

    //14组坐标系统
    G54,
    G55,
    G56,
    G57,
    G58,
    G59,

    //15组
    G61,
    G64,
    G65,
    G66,
    G67,

    //16组平面选择指令
    G17,
    G18,
    G19,

    //17组

    //18组

    //19组

    //20组

    //21组

    //22组
    G50_1,
    G51_1,

    //23组刀具长补正
    G43,
    G44,
    G49,
    G43_4,

    //24组

    //25组

    //26组

};

enum MyErrorInfo
{
    No_Err = 0,
    NC_Translate_Err,
    OpenFile_Err,
};

#define VALID_DATA 0.0000001


typedef struct ST_Pos
{

    double          Pos_X;

    double          Pos_Y;

    double          Pos_Z;

}PL_ST_Pos;

typedef struct ST_Pos_Type
{
    int            type;

    int             typeL;

    bool            VerFlag;

    bool            RmFlag;

    int             pointGroup;

    int             pointNo;

    int             index_Path;

    PL_ST_Pos       stPos;

    PL_ST_Pos       EndPos;

    PL_ST_Pos       StartPos;

    double          SPos;

    double          R;

}PL_ST_Pos_Type;


//用于处理G70~G73起始/终止行号
typedef struct G_Turn_Caucle
{

    QString G_cmdNum;              //当前记录的G指令

    QString LineStr_P_G70;         //起始行号字符串_P
    QString LineStr_Q_G70;         //终止行号字符串_Q

    int     LineInt_P_G70;         //起始行号Int_P
    int     LineInt_Q_G70;         //终止行号Int_Q

    QString LineStr_P_G71;         //起始行号字符串_P
    QString LineStr_Q_G71;         //终止行号字符串_Q

    int     LineInt_P_G71;         //起始行号Int_P
    int     LineInt_Q_G71;         //终止行号Int_Q


    QString LineStr_P_G72;         //起始行号字符串_P
    QString LineStr_Q_G72;         //终止行号字符串_Q

    int     LineInt_P_G72;         //起始行号Int_P
    int     LineInt_Q_G72;         //终止行号Int_Q


    QString LineStr_P_G73;         //起始行号字符串_P
    QString LineStr_Q_G73;         //终止行号字符串_Q

    int     LineInt_P_G73;         //起始行号Int_P
    int     LineInt_Q_G73;         //终止行号Int_Q

    int     LineNoStart;           //精加工轨迹的起始行号

    int     LineNoEnd;              //精加工轨迹的终止行号

    QList<QString> m_StrLst_Path;   //精加工轨迹

}PL_G_Turn_Caucle;


typedef struct GCodeType
{
    int             GrpNum;             //组别号

    int				GCodeAlias;			//用于判断G代码的别名，与Gcode保持一致

    QString			GCode;				//保存读取的指令字

    bool            GCodeModeFlag;      //用于判断是否为模态G代码
}PL_GCodeType;

typedef struct GCodeStandInfo
{
    int				GrpNum;

    QList<QString>	GCodeStandGrp;
}PL_GCodeStandInfo;


//刀偏参数
typedef struct ToolOffsetParam
{

    double          ShapeX;

    double          WearX;

    double          ShapeZ;

    double          WearZ;

    double          R;

}PL_ToolOffsetParam;

//工件坐标系偏置
typedef struct ToolCoordOffSet
{
    double          OffSetX;

    double          OffSetT_X;

    double          OffSetY;

    double          OffSetT_Y;

    double          OffSetZ;

    double          OffSetT_Z;

    double          OffSetA;

    double          OffSetT_A;

    double          OffSetC;

    double          OffSetT_C;

}PL_ToolCoordOffSet;

typedef struct GCodePos_Line {

    int             type;           //记录当前直线的类型 0：无；1：水平线；2：垂直线；3：斜线

    double          MaxPos_X;

    double          MaxPos_Z;

    double          MinPos_X;

    double          MinPos_Z;

    double			Pos_X_St;

    double			Pos_Y_St;

    double			Pos_Z_St;

    double          Pos_A_St;

    double          Pos_B_St;

    double          Pos_C_St;

    double			Pos_X_En;

    double			Pos_Y_En;

    double			Pos_Z_En;

    double          Pos_A_En;

    double          Pos_B_En;

    double          Pos_C_En;

    double          f;

    double          b;



}PL_GCodePos_Line;

typedef struct GCodePos_ARC
{
    int				type;				//1：使用IJK;2：使用R

    int				Dir;				//1:逆时针；2:顺时针

    double          MaxPos_X;

    double          MaxPos_Z;

    double          MinPos_X;

    double          MinPos_Z;

    double			Pos_X_Ce;

    double			Pos_Y_Ce;

    double			Pos_Z_Ce;

    double			Pos_X_St;       //圆弧起始点（空间圆弧）

    double			Pos_Y_St;

    double			Pos_Z_St;

    double          Pos_A_St;

    double          Pos_B_St;

    double          Pos_C_St;

    double          Pos_X_AuxiP;        //圆弧辅助点（空间圆弧）

    double          Pos_Y_AuxiP;

    double          Pos_Z_AuxiP;

    double          Pos_A_AuxiP;

    double          Pos_B_AuxiP;

    double          Pos_C_AuxiP;


    double			Pos_X_En;           //圆弧终点（空间圆弧）

    double			Pos_Y_En;

    double			Pos_Z_En;

    double          Pos_A_En;

    double          Pos_B_En;

    double          Pos_C_En;

    double			R;

    double			Ang_St;

    double			Ang_En;

    double			I;				//起始点相对于圆心X向量

    double			J;				//起始点相对于圆心Y向量

    double			K;				//起始点相对于圆心Z向量


}PL_GCodePos_ARC;

typedef struct GCodePos {

    int				type;					//线的类型(1:线段；2：圆弧)

    int             CoorType;                //用于判断当前G02,G03是否为顺/逆时针
                                                //1：ZX平面（G18）    2：XY平面（G17） 3：YZ平面（G19）

    int             GFlag;                  //G代码标识（1：G00）

    int             ToolNum;                //刀具序号

    GCodePos_Line	m_Pos_Line;				//线段坐标


    GCodePos_ARC	m_Pos_ARC;				//圆弧坐标
}PL_GCodePos;

typedef struct DataG92{

    double          posX_Start;             //起点坐标X

    double          posZ_Start;             //起点坐标Z

    double          posX_End;               //终点坐标X

    double          posZ_End;               //终点坐标Z

    double          J_Tial;                 //X向退尾比例

    double          K_Tail;                 //Z向退尾比例

    double          R_Worm;                 //螺纹起点与终点的半径差

    double          F_Worm;                 //螺纹导程（公制）

    double          I_Worm;                 //每英寸牙数（英制）

    double          L_Worm;                 //螺纹头数

    double          P_TailLenth;            //退尾长度

}PL_DataG92;

typedef struct TWord
{
    QString			m_Tool_Num;				//刀具号

    QString			m_Tool_Comp_Num;			//刀补位号
}PL_TWord;

typedef struct  SAxisInfo
{
    double x;
    double z;
    double operator *(SAxisInfo OperatedVal)
    {
        double Result;
        Result = x * OperatedVal.x + z * OperatedVal.z;
        return Result;
    };
}PL_SAxisInfo;



typedef struct Tool_Compenslate
{
    double		Tool_L_X;				//x轴长度

    double		Tool_Worn_X;			//X轴磨损

    double		Tool_L_Y;			//Y轴形状

    double		Tool_Worn_Y;			//Y轴磨损

    double		Tool_L_Z;			//Z轴形状

    double		Tool_Worn_Z;			//Z轴磨损

    double		Tool_R;					//刀具半径

}PL_Tool_Compenslate;

typedef struct Tool_Param
{
    QString					Tool_borad;				//刀沿

    Tool_Compenslate		 Tool_Comp;				//刀具补偿参数
}PL_Tool_Param;

typedef struct Line_G
{
    int                     type;               //1：主程序 2：宏程序 3：子程序

    int                     NumPleOfChild;      //子程序的层数

    int                     NoSame_Sub;         //子程序同层序号

    int                     LineNum;                //行号
    int                     LineNum_Act;            //实际加工行号
    int                     LineNumBuf_Act;         //实际加载行号

    int                     nLine_Sub;          //子程序原始行号

    int                     IndexLoop_G70;          //G70循环轨迹的索引

    double                  Feed_G70;               //G70速度

    double                  StartPosG70_X;

    double                  StartPosG70_Z;

    int                     G71_G70_NoPQ_Flag;      //

    int                     G71_G70_Flag;           //当前为G71,G70标识 0：非；1：G71；2：G70; 3: G74,G75 4；G76 5:G90 6:G92 7:G94 8:G83

    int                     LineNUm_G74;            //当前G74,G75的行号

    int                     LineNUm_G76;            //当前G76行号

    int                     LineNUM_G83;            //当前G83行号

    int                     LineNUM_G84;            //当前G84行号

    int                     Val_M307;               //高亮G代码的索引值

    QString					Str_GCode;				//预处理之后的字符串
}PL_Line_G;

typedef struct Rough_Data_G71
{

    int         Count;                   //当前G71的次数

    double      CutDpt;                  //切深量

    double      RetVal;                  //退刀量

    double      Finish_Margin_X;         //精加工余量X

    double      Finish_Margin_Z;         //精加工余量Z

    double      StartPos_X;              //起始位置X

    double      StartPos_Z;              //起始位置Z



}PL_Rough_Data_G71;


//记录G70精车路径，用于计算粗加工轨迹
typedef struct Finish_Data_G70
{

    int                     Type;                //指令类型 1：线段；2：圆弧

    int                     FirstFlag;          //第一个点位标识

    int                     inOrDecType;    //增减标识 1：增；2：减 3：相等


    QString                 Str_Line;

    int                     GCodeAlias;			//用于判断G代码的别名，与Gcode保持一致

    double                  MinPos_X;           //当前G指令X最小值

    double                  MinPos_Z;           //当前G指令Z最小值

    double                  MaxPos_X;           //当前G指令X最大值

    double                  MaxPos_Z;           //当前G指令Z最大值

    PL_ST_Pos               Pos_Start;          //起始点坐标

    PL_ST_Pos               Pos_End;            //终点坐标

    PL_ST_Pos               Pos_Low;            //最低点坐标

    PL_ST_Pos               Pos_High;           //最高点坐标

    PL_ST_Pos               Pos_Left;           //最左点坐标

    PL_ST_Pos               Pos_Right;          //最右点坐标

    PL_GCodePos_Line        m_Pos_Line;         //记录线参数

    PL_GCodePos_ARC         m_Pos_ARC;          //记录圆弧参数



}PL_Finish_Data_G70;

typedef struct Data_G74_G75
{
    int                     GCmdType;           //1:G74; 2:G75

    double                  EndPos_X;           //终点X
    double                  EndPos_Z;           //终点Z

    double                  StartPos_X;         //起点X
    double                  StartPos_Z;         //起点Z

    double                  CutDpt_X;           //X方向进刀量
    double                  CutDpt_Z;           //Z方向进刀量
    double                  RetVal_X;           //X方向退刀量
    double                  RetVal_Z;           //Z方向退刀量


    double                 Feed_G74_75;        //F74,75速度

    int                    FeedIsExit;          //速度是否存在（0：不存在；1：存在）


}PL_Data_G74_G75;

typedef struct Data_G76
{

    double                  startPos_X;         //起点坐标位置X

    double                  startPos_Z;         //起点坐标位置Z

    double                  endPos_X;           //终点坐标位置X

    double                  endPos_Z;           //终点坐标位置Z

    int                     finish_Num;         //精加工重复次数(2位，P后1-2)

    double                  r_Worm;             //螺纹倒角量r(2位，P后3-4)

    int                     ang_Worm;           //螺纹刀尖角度（2位，P后5-6）

    double                  distMin;            //最小切入量（dmin）

    double                  margin_Finish;      //精加工余量

    double                  dist_R;             //螺纹半径差

    double                  k_Worm;             //螺纹牙高（螺纹切削的高度，终点X+k=下刀其实位置）

    double                  dist_First;         //第一次切削深度（d,d*sqrt(2)）

    double                  F_Worm;             //螺纹导程（公制）

    double                  I_Worm;             //螺纹导程（英制）

    double                  J_XVal;             //退刀槽X方向

    double                  K_ZVal;             //退刀槽Z方向


}PL_Data_G76;


typedef struct DataG90
{
    double                  PosX_Start;         //起始位置X

    double                  PosZ_Start;         //起始位置Z

    double                  PosX_End;           //终点位置X

    double                  PosZ_End;           //终点位置Z

    double                  R;                  //坐标X方向的坐标分量

    double                  F_Speed;            //进给速度


}PL_DataG90;

typedef struct DataG94
{

    double                  PosX_Start;         //起始位置X

    double                  PosZ_Start;         //起始位置Z

    double                  PosX_End;           //终点位置X

    double                  PosZ_End;           //终点位置Z

    double                  R;                  //坐标Z方向的坐标分量

    double                  F_Speed;            //进给速度

}PL_DataG94;


//G83正向钻孔循环

typedef struct DataG83
{

    double              StartPos_X;             //上一点的X位置

    double              StartPos_Z;             //上一点的Z位置

    double              EndPos_X;               //终点X

    double              EndPos_Z;               //终点Z

    double              F_Speed;                //设定的进给速率

    double              Dist_StartPosToR;       //初始点到R点距离（Z）

    double              CutDptEach;             //每次切深量

    double              d;                      //d (设定值)

    double              StopTime;               //切深完成暂停时间、

    int                 Times_Rep;              //重复次数

}PL_DataG83;

//G84 刚性攻丝
typedef struct DataG84
{

    double              StartPos_X;             //上一点的X位置

    double              StartPos_Z;             //上一点的Z位置

    double              EndPos_X;               //终点位置X

    double              EndPos_Z;               //终点位置Z

    double              StopTime;               //终点暂停时间

    double              F_Pitch;                //螺距

    int                 Timps_Rep;              //攻丝重复次数

}PL_DataG84;

typedef struct Finish_Data_Group
{

    int                     GCmdType;           //G指令类型 1：G71; 2:G72 3:G73 4:G74 5:G75 6:G76

    int                     AnalyType;          //解析类型（1：第一行没有切深方向的轴向坐标，2：第一行有切深方向的轴向坐标）
                                                ///非切深方向的轴向坐标：G71:Z/W G72:X/U

    int                     OD_IDType;          //外径内径类型(1:外径；2:内径)

    int                     StartNum_L;         //起始行号

    int                     Num_Act;            //实际行号

    int                     Line_S_G71;         //G71 P行号

    int                     Line_E_G71;         //G71 Q行号

    int                     CutDir;             //进刀方向  1：X;2:Y;3:Z

    int                     Num_L;              //当前G71轨迹的行数

    double                  MaxPos_X;           //X方向最大值

    double                  MaxPos_Y;           //Y方向最大值

    double                  MaxPos_Z;           //Z方向最大值

    double                  MinPos_X;           //X方向最小值

    double                  MinPos_Y;           //Y方向最小值

    double                  MinPos_Z;           //Z方向最小值

    double                  MaxPos_X_Path;      //轨迹X方向最大值

    double                  MinPos_X_Path;      //轨迹X方向最小值

    double                  MaxPos_Z_Path;      //轨迹Z方向最大值

    double                  MinPos_Z_Path;      //轨迹Z方向最小值

    double                  StartPos_X;          //粗加工轨迹起始位置X

    double                  StartPos_Y;          //粗加工轨迹起始位置Y

    double                  StartPos_Z;          //粗加工轨迹起始位置Z

    double                  CutDpt;             //每次切入量

    double                  CutDpt_Z;           //Z向每次切入量

    double                  RectVal;            //每次退刀量

    double                  RectVal_X;          //X方向每次退刀量

    int                     MachineNum_Rough;   //粗车加工次数(G73专用)

    double                  TotalRectValX_Rough; //退刀总量X(G73专用)

    double                  TotalRectValZ_Rough; //退刀总量Z(G73专用)

    double                  Finish_Rati_X;      //精加工余量X

    double                  Finish_Rati_Z;      //精加工余量Z

    bool                    AdjustFlag;         //是否调整轨迹顺序

    double                  FeedSpeed;          //进给轴速度

    double                  MainAxesSpeed;      //主轴速度

    QString                 Str_T;              //换刀字符(粗加工)

    QString                 Str_S;              //主轴转速字符（粗加工）

    QString                 Str_T_F;              //换刀字符（精加工）

    QString                 Str_S_F;              //主轴转速字符(精加工)

    QList<PL_Finish_Data_G70> Data_Line;

    QList<PL_Finish_Data_G70> Data_Line_Old;

    QList<QString>         Str_Finish_path;     //精加工轨迹

}PL_Finish_Data_Group;


typedef struct Data_Loop
{
    int                     GCmdType;           //1： G70~G73 2:G74,G75 3:G76 4:G90 5:G92 6:G94 7:G83 8:G84

    PL_Data_G74_G75         Data_G74_G75;       //G74,G75参数

    PL_Finish_Data_Group    Data_Grp_G70_73;    //G70~G73参数

    PL_Data_G76             Data_G76;           //G76参数


    PL_DataG90              Data_G90;           //G90参数

    PL_DataG92              Data_G92;           //G92参数

    PL_DataG94              Data_G94;           //G94参数

    PL_DataG83              Data_G83;           //G83参数

    PL_DataG84              Data_G84;           //G84参数

}PL_Data_Loop;


typedef struct Str_Seg_G71_2
{

    int                         type;           //  1:单侧；2：双侧

    int                         conType;        //连接标识 1：连接 2：未连接



    PL_ST_Pos                   Pos_Left;

    PL_ST_Pos                   Pos_Right;

    PL_ST_Pos                   Pos_High;       //最高点坐标

    PL_ST_Pos                   Pos_Low;        //最低点坐标

    QList<PL_Finish_Data_G70>   Data_G71;

}PL_Str_Seg_G71_2;



/*************************************五轴解析参数结构体**********************************/

typedef struct Para_5Axes
{

    int                     type;               //参数类型

    double                  para[30];           //30个参数



}PL_Para_5Axes;


typedef struct Spiral_Para
{
    int                     type;               //螺旋插补的类型 1：XY平面，2：ZX平面；3：YZ平面

    double                  Pos_X_St;

    double                  Pos_Y_St;

    double                  Pos_Z_St;

    double                  Pos_A_St;

    double                  Pos_B_St;

    double                  Pos_X_Ce;

    double                  Pos_Y_Ce;

    double                  Pos_Z_Ce;

    double                  Pos_A_Ce;

    double                  Pos_B_Ce;

    double                  Pos_X_En;

    double                  Pos_Y_En;

    double                  Pos_Z_En;

    double                  Pos_A_En;

    double                  Pos_B_En;


    double                  R;

    double                  I;

    double                  J;

    double                  K;



}PL_Spiral_Para;


typedef struct GCode_5Axes
{
    int                 type;					//线的类型(1:线段；2：圆弧)

    int                 CoorType;                //用于判断当前G02,G03是否为顺/逆时针
                                                //1：ZX平面（G18）    2：XY平面（G17） 3：YZ平面（G19）

    float                 GFlag;                  //G代码标识（1：G00）

    float              Pos_X;

    float              Pos_Y;

    float              Pos_Z;

    float              Pos_A;

    float              Pos_C;

}PL_GCode_5Axes;



typedef struct GCodePosMax_5Axes
{

    float       MaxPos_X;
    float       MaxPos_Y;
    float       MaxPos_Z;
    float       MaxPos_A;
    float       MaxPos_C;

    float       MinPos_X;
    float       MinPos_Y;
    float       MinPos_Z;
    float       MinPos_A;
    float       MinPos_C;

}PL_GCodePosMax_5Axes;


typedef struct GCodeLine
{

    int                     type;               //1：主程序 2：宏程序 3：子程序

    int                     NumPleOfChild;      //子程序的层数

    int                     NoSame_Sub;         //子程序同层序号

    int                     IsM99Flag;          //0:非M98,M99,1：M98 2:M99

    int                     oldLNum;            //原始行号

    int                     actLNum;            //实际行号

    int                     actLNumBuf;

    int                     nLine_Sub;          //子程序原始行号


    QString                 strLine;            //原始G代码行

    QString                 nLine_N;            //原始G代码每行标注的N行号

    QString                 nLine_M99;          //M98P后文件名  M99跳转行号

    QString                 StrName;            //子程序/宏程序名

}PL_GCodeLine;

typedef struct GCodeLst
{
    int                     type;               //1：程序 2：宏程序

    QList<PL_GCodeLine>     GCodeLLst_Main;     //主程序列表

    QList<PL_GCodeLine>     GCodeLst_Mar;       //宏程序列表


}PL_GCodeLst;

typedef struct Prog_Mar
{

    QString             No_Mar;             //宏程序定义的程序号

    QString             Name_Mar;           // 宏程序名字

    QList<QString>      Lst_Mar;            //宏程序内容

}PL_Prog_Mar;

//子程序显示表体
typedef struct Prog_Sub
{

    int             NumPlies_Sub;           //子程序层数（用于子程序中调用子程序（起始为1））

    int             NoSamePlies_Sub;        //同层子程序个数（用法：主程序中调用多个子程序，起始为1）

    QString         Path_Sub;               //

    QList<QString>  StrLst_Sub;             //子程序原始文件内容

}PL_Prog_Sub;


typedef struct WHILE_TYPE_Marco
{

    int          LineNo_Start;              //while循环的起始行号

    int          LineNo_End;                //While循环的终止行号

    int          LineNo_WhileIn;            //While所在的行号

    int          LineNo_EndIn;              //EndWhile所在行号

    QString      str_EndFlag;               //WHile循环的标识

    QString      Str_LoopFlag;              //while循环条件

    QList<QString> Lst_While;               //WHile循环体G指令


}PL_WHILE_TYPE_Marco;

typedef struct IF_TYPE_Marco
{
    int         LineNo_IFIn;                //IF所在的行号

    int         LineNoAct_GOTO;             //GOTO跳转行所在的实际行号

    QString     LineNo_GOTO;                //GOTO跳转行号



}PL_IF_TYPE_Marco;


//宏程序变量
typedef struct VarParam_Marco
{

    QString         VarName;                //宏程序的变量名

    double          VarVal;                 //宏程序变量数值

    QString         strExpress;             //求值表达式


}PL_VarParam_Marco;


//一条表达式分解体
typedef struct StrRes_Exp
{

    int         type;                       //分解体类型（1：非空号；2：空号）

    QString     Str_Res;                    //分解体具体内容（空号内容，* / + -为原则（第一个-为负号））

}PL_StrRes_exp;

typedef struct IndexInfo_Exp
{

    int         Index_Start;                //起始位置

    int         Index_End;                  //结束位置

}PL_IndexInfo_Exp;


typedef struct Str_Exp_Line
{

    int         NoOld_Line;                 //当前行原始行号

    int         NoAct_Line;                 //当前行实际行号

    QString     Str_Exp;                    //宏程序解析后的G指令字符串

}PL_Str_Exp_Line;


typedef struct CurAxisPos
{
    double      CurPos_X;

    double      CurPos_Y;

    double      CurPos_Z;

    double      CurPos_A;

    double      CurPos_B;

    double      CurPos_C;


}PL_CurAxisPos;


//模态G代码结构体
typedef struct GCodeModeType
{

    int                 LineGCode;          //行号

    QList<QString>      StrGCode;           //每行的模态G代码

}PL_GCodeModeType;

//刀偏结构体
typedef struct ToolOffset
{

    int                 ToolNum;                //刀偏号

    double              Offset_X;               //X刀偏

    double              Offset_Y;               //X刀偏

    double              Offset_Z;               //X刀偏

    double              Offset_A;               //X刀偏

    double              Offset_C;               //X刀偏

}PL_ToolOffset;

//机械坐标
typedef struct MechinalPos
{

    double              MechPos_X;              //机械坐标X

    double              MechPos_Y;              //机械坐标Y

    double              MechPos_Z;              //机械坐标Z

    double              MechPos_A;              //机械坐标A

    double              MechPos_C;              //机械坐标C

}PL_MechinalPos;

//工件坐标系
typedef struct WorkCoord
{

    QString             str_Work;               //工件坐标系标识

    double              OffSet_X;               //X偏移量

    double              OffSet_Y;               //Y偏移量

    double              OffSet_Z;               //Z偏移量

    double              OffSet_A;               //A偏移量

    double              OffSet_C;               //C偏移量

}PL_WorkCoord;





#endif // GCODECMD_H
#ifndef GCODECMD_H
#define GCODECMD_H

#endif // GCODECMD_H
