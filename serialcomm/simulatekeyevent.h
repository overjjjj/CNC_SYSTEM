/*****************************************************************************                                                                            *
*  @file     simulatekeyevent.h                                              *
*  @brief    创建虚拟输入设备                                                   *
*  Details.  通过该虚拟设备发送按键等事件，                                       *
*            这些事件将被传递给用户空间和内核中的使用者                             *
*                                                                            *
*  @author   Sunhanxue                                                       *
*  @email    ***                                                             *
*  @version  1.0.0.1                                                         *
*  @date     2023/10/16                                                      *
*  @license  GNU General Public License (GPL)                                *
*                                                                            *
*----------------------------------------------------------------------------*
*  Remark         : Description                                              *
*----------------------------------------------------------------------------*
*  Change History :                                                          *
*  <Date>     | <Version> | <Author>       | <Description>                   *
*----------------------------------------------------------------------------*
*  2023/10/16 | 1.0.0.1   | Sunhanxue      | Create file                     *
*----------------------------------------------------------------------------*
*                                                                            *
*****************************************************************************/

#ifndef SIMULATEKEYEVENT_H
#define SIMULATEKEYEVENT_H

#include <string.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <qobject.h>
#ifdef Q_OS_LINUX
#include <linux/input.h>
#include <linux/uinput.h>
#endif

#include <sys/time.h>
#include <unistd.h>
#include <errno.h>

class SimulateKeyEvent {
public:
    static void open_dev();
    /**
     * @brief 使用uinput创建虚拟设备节点，生成虚拟设备/dev/input/event*
     * @param [in] dev uinput所在路径 /dev/uinput或/dev/input/uinput
     * @return 0 创建成功 | 其它 失败
     */
    static int init_dev(char *dev);
    /**
     * @brief 关闭文件
     */
    static void close_dev(void);
    /**
     * @brief 向系统发送按键事件
     * @param [in] key_code linux按键键值 参见linux/input-event-codes.h
     * @param [in] is_pressed_or_release 1 按下 | 0 释放
     */
    static void send_button_event(unsigned short key_code, int is_pressed_or_release);
    /**
     * @brief 向系统发送鼠标移动事件
     * @param [in] is_rel 1 相对 | 其它 绝对
     * @param [in] pos_x x轴移动路径
     * @param [in] pos_y y轴移动路径
     */
    static void send_mouse_move_events(unsigned short is_rel, short pos_x, short pos_y);
    /**
     * @brief 向系统发送鼠标滚轮事件
     * @param [in] wheel_value
     */
    static void send_wheel_events(short wheel_value);
    /**
     * @brief 发送完整按键事件，包括按下和释放
     * @param [in] key_code linux按键键值 参见linux/input-event-codes.h
     */
    static void send_full_key_event(unsigned short key_code);

private:
    static int uinput_fd;
    static struct uinput_user_dev uinput;
    static struct input_event event;        ///< 保存事件信息
};

#endif // SIMULATEKEYEVENT_H
