#ifndef MYHMIKEYINFO_H
#define MYHMIKEYINFO_H

#include <stdio.h>
#include "stdint.h"

//键值查询表

static uint8_t key_value_table[12][9]={ //  Q	  W		E  	  R	  	T	  Y		U  	  I		O
                                        {	0x51, 0x57, 0x45, 0x52, 0xE4, 0x59, 0x55, 0x49, 0x4F  },//0
                                        //  P	  A		S 	  D		F	  G		H	  J		K
                                        {	0x50, 0x41, 0x53, 0x44, 0x46, 0x47, 0x48, 0x4A, 0x4B  },//1
                                        //  L	  TAB	Z	  X	    C	  V		B	  N		M
                                        {	0x4C, 0xA0, 0x5A, 0x58, 0x43, 0x56, 0x42, 0x4E, 0x4D  },//2
                                        //  ;	  BACK	SHIFT CTRL	ALT	  \		[	  ]		,
                                        {	0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9  },//3
                                        //  -	  空格	SHIFT CALARM INPUT CH	HELP  7	    8
                                        {	0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0x37, 0x38  },//4
                                        //  9	  /		BACK  MENU	↑	  PAUP	4	  5		6
                                        {	0x39, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0x34, 0x35, 0x36  },//5
                                        //  *	  DEL	←	  CYC	→	  1		2	  3		-
                                        {	0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0x31, 0x32, 0x33, 0xBB  },//6
                                        //  INSERT END	 ↓	  PADW	 -	   0	 .	   +    INPUT
                                        {	0xBC, 0xBD, 0xBE, 0xBF, 0xC0, 0x30, 0xC1, 0xC2, 0xC3  },//7

                                        //屏幕键盘
                                        //  F1	  F2	F3	  F4	F5	  F6	F7	  F8
                                        {	0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xFF  },//8
                                        //  F9	  F10	F11	  F12	F13	  F14
                                        {	0xCC, 0xCD, 0xCE, 0xCF, 0xD0, 0xD1, 0xFF, 0xFF, 0xFF  },//9
                                        //  F15	  F16	F17	  F18	F19	  F20
                                        {	0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xFF, 0xFF, 0xFF  },//10
                                        //  E21	  E22	E23   E24	E25	  E26	E27	  E28
                                        {	0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF, 0xFF  },//11
                                        //
                                    //	{		0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0x08, 0x2F, 0x2F, 0x2F  },//12
                                    };
static uint8_t key_value_table_SHIFT[10][7]={//	0			1			2			3			4			5			6
                                                                                        //  程序	刀补	坐标  系统	复位	删除	帮助
                                                                                        {		0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0x08, 0x2F  },//0
                                                                                        //  P			Q			R			B			#			@			$
                                                                                        {		0x50, 0x51, 0x52,	0x42,	0x23, 0x40, 0x24 	},//1
                                                                                        //  U			V			W			D			<			=			>
                                                                                        {		0x55, 0x56, 0x57, 0x44, 0x3C, 0x3D, 0x3E	},//2
                                                                                        //	I			J			K			L			[			]			,
                                                                                        {		0x49, 0x4A, 0x4B, 0x4C, 0x5B, 0x5D, 0x2C	},//3
                                                                                        //	(			)			*			:			+			"			?
                                                                                        {		0x29, 0x30, 0x2A, 0x3A, 0x2B, 0x22, 0x3F	},//4
                                                                                        //	←		↓		↑		→		回车	空格	上档
                                                                                        {		0x25, 0x28, 0x26, 0x27, 0x0D, 0x20, 0x10	},//5
                                                                                        //	削液	工灯	暂停	手轮	跳跃	主锁	夹抓
                                                                                        {		0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xEB, 0xEC	},//6
                                                                                        //	UP		DN		开始	停止	开门	程锁
                                                                                        {		0x16, 0x17, 0xED, 0xEE, 0xEF, 0xF0, 0x00	},//7
                                                                                        //	F10		F9		F8		F7		F6
                                                                                        {		0x79, 0x78, 0x77, 0x76, 0x75,	0x00,	0x00  },//8
                                                                                        //	F5		F4		F3		F2		F1
                                                                                        {		0x74, 0x73, 0x72, 0x71, 0x70,	0x00,	0x00  } //9

                                                                                    };


//接收数据关键字,ARM控制板到键盘板命令（APP到键盘板）
 typedef enum
{
    maReply=1,//握手回令
    maError,//主错误代码
    Start,//开始命令，键盘板收到后、要将当前所有状态命令字发一遍。
    Keyled,//状态灯控制 数据 1～7ff，键盘板要返回第一条，表示确定，有错误反会第二条，ARM控制板要重发当前命令（根据错误代码）。
    MPG_Magn,//手轮倍率设置，数据 0～16，键盘板要返回第一条，表示确定，有错误反会第二条，ARM控制板要重发当前命令（根据错误代码）。
    MPG_Axis, //手轮轴选择，数据 0～16，键盘板要返回第一条，表示确定，有错误反会第二条，ARM控制板要重发当前命令（根据错误代码）。
    Keyled2,  //状态灯控制 第二组
    Keyled3,  //状态灯控制 第三组
    RequeFeedRatio,   //请求进给轴倍率
    RequeMainAxesRatio,    //请求主轴倍率
    keyled4,  //状态灯控制 第四组
    ToolNum,  //刀号数码管显示
    GearNum   //挡位数码管显示

}UART_recState;




//发送数据关键字，键盘板到ARM控制板命令（键盘板到APP）
typedef enum  {
  Reply=1,//握手回令 键盘板只回设备号
  error,//错误代码，ARM控制板根据错误代码处理。
  KeyValue,//键值数据，数据0～255，ARM控制板返回第一条命令，如果有错误、根据错误代码处理。
  ModeSwitch,//模式波段开关,数据0～5，ARM控制板返回第一条命令，如果有错误、根据错误代码处理。
  FeedRateSwitch,//进给倍率波段，数据0～20，ARM控制板返回第一条命令，如果有错误、根据错误代码处理。
  ProgramLock //编程锁数据

}UART_sendState;

//数据、ARM控制板到键盘板命令（APP到键盘板）
typedef enum  {
  mErr01=1,//校验出错重传。
  mErr02, //
  mErr03, //
  mErr04, //
  mErr05  //

}UART_mErrCode;

//数据、键盘板到ARM控制板命令（键盘板到APP）
typedef enum  {
  sErr01=1,//校验出错重传。
  sErr02, //键盘板开机自检，有按键短路。
  sErr03, //
  sErr04, //
  sErr05  //

}UART_sErrCode;


#pragma push(push)
#pragma pack(push,1)
//ARM控制板到键盘板命令，app到键盘板
typedef struct UART_MOSI
{
    uint16_t head;//帧头16位0xA55A
    uint8_t dataLen;//数据长度8位（整个数据长度，最长不超过128个字节）
    uint8_t address;//设备地址8位 (主默认是0x01)
    uint8_t run_state;//功能码8位 (关键字)
    uint16_t data;//数据16位
    uint16_t crc_data;//CRC校验16位

}UART_MOSI;
#pragma pack(pop)


#pragma push(push)
#pragma pack(push,1)
//键盘板到ARM控制板命令，键盘板到app
typedef struct UART_MISO
{
    uint16_t head;//帧头16位0xA55A
    uint8_t dataLen;//数据长度8位（整个数据长度，最长不超过128个字节）
    uint8_t address;//设备地址8位 (键盘板默认是0x02)
    uint8_t run_state;//功能码8位  (关键字)
    uint16_t data;//数据16位
    uint16_t crc_data;//CRC校验16位

}UART_MISO;

#pragma pack(pop)

#pragma push(push)
#pragma pack(push,1)
typedef struct UART_MISO_GET
{
    UART_MISO uart_miso;
    uint8_t crc_err;

}UART_MISO_GET;
#pragma pack(pop)

#endif // MYHMIKEYINFO_H
