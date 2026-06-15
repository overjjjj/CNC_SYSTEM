#include "simulatekeyevent.h"

//static int uinput_fd = -1;
//static struct uinput_user_dev uinput;
//static struct input_event event;

#ifdef Q_OS_LINUX
int SimulateKeyEvent::uinput_fd = -1;
struct uinput_user_dev SimulateKeyEvent::uinput;
struct input_event SimulateKeyEvent::event;

void SimulateKeyEvent::open_dev()
{
    int ret = -1;
    ret = init_dev("/dev/uinput");
    if (ret < 0) {
        ret = init_dev("/dev/input/uinput");
        if (ret < 0) {
            printf("call open_dev failure\n");
            return;
        }
    }
}

int SimulateKeyEvent::init_dev(char *dev)
{
    int i = 0;
    if (dev == NULL) {
        printf("the device is null\n");
        return -1;
    }

    ///< 打开uinput,需设置为非阻塞模式
    uinput_fd = open(dev, O_WRONLY | O_NDELAY);
    if (uinput_fd < 0) {
        perror("open uinput device failure:");
        return -1;
    }

    memset(&uinput, 0, sizeof(uinput));
    strncpy(uinput.name,"jinling's virtual device", UINPUT_MAX_NAME_SIZE);  ///< 用户定义生成虚拟设备的名称
    uinput.id.version = 4;                                                  ///< 生成描述虚拟设备的一些参数信息(连接方式、厂商ID、产品ID、版本)
    uinput.id.bustype = BUS_USB;

    ///< 通过驱动的ioctl函数来配置uinput设备的参数，包括鼠标参数、键盘参数等
    ioctl(uinput_fd, UI_SET_EVBIT, EV_KEY);        ///< 键盘或者按键，表示一个键码
    ioctl(uinput_fd, UI_SET_EVBIT, EV_REL);        ///< 鼠标设备，表示一个相对的光标位置结果
    ///< 设置虚拟鼠标包含的REL事件
    ioctl(uinput_fd, UI_SET_RELBIT, REL_X);
    ioctl(uinput_fd, UI_SET_RELBIT, REL_Y);
    ioctl(uinput_fd, UI_SET_RELBIT, REL_WHEEL);
    ///< 设置虚拟键盘对应的EV_KEY事件
    for (i = 0; i < 256; i++)
        ioctl(uinput_fd, UI_SET_KEYBIT, i);

    ///< 设置虚拟鼠标包含的EV_KEY事件
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_MOUSE);
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_TOUCH);
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_LEFT);
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_MIDDLE);
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_RIGHT);
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_FORWARD);
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_BACK);
    ///< 将设备信息写入到文件标识符fd中,创建设备
    write(uinput_fd, &uinput, sizeof(uinput));
    if (ioctl(uinput_fd, UI_DEV_CREATE)) {
        perror("create uinput device");
        return -1;
    }

    return 0;
}

void SimulateKeyEvent::send_mouse_move_events(unsigned short is_rel, short pos_x, short pos_y)
{
    if (uinput_fd <= 0) {
        printf("SK : %s please call init_dev first\n", __FUNCTION__);
        open_dev();
        if(uinput_fd <= 0)
            return;
    }
    /* Move pointer to (0,0) location */
    memset(&event, 0, sizeof(event));
    gettimeofday(&event.time, NULL);
    event.type = (is_rel == 1) ? EV_REL : EV_ABS;
    event.code = (is_rel == 1) ? REL_X : ABS_X;
    event.value = pos_x;
    write(uinput_fd, &event, sizeof(event));
    event.type = EV_SYN;
    event.code = SYN_REPORT;
    event.value = 0;
    write(uinput_fd, &event, sizeof(event));
    memset(&event, 0, sizeof(event));
    gettimeofday(&event.time, NULL);
    event.type = (is_rel == 1) ? EV_REL : EV_ABS;
    event.code = (is_rel == 1) ? REL_Y : ABS_Y;
    event.value = pos_y;
    write(uinput_fd, &event, sizeof(event));
}

void SimulateKeyEvent::send_button_event(unsigned short key_code, int is_pressed_or_release)
{
    if(uinput_fd <= 0){
        printf("SK : %s please call init_dev first\n", __FUNCTION__);
        open_dev();
        if(uinput_fd <= 0)
            return;
    }
    ///< 发送按键事件
    memset(&event, 0, sizeof(event));
    gettimeofday(&event.time, NULL);
    event.type = EV_KEY;
    event.code = key_code;
    event.value = is_pressed_or_release;
    if (write(uinput_fd, &event, sizeof(event)) < 0) {
        printf("SK : write EV_KEY failure : %s %d\n", __FUNCTION__, __LINE__);
        return;
    }
    ///< 发送同步事件，否则内核不会马上处理按键事件
    event.type = EV_SYN;
    event.code = SYN_REPORT;
    event.value = 0;
    if (write(uinput_fd, &event, sizeof(event)) < 0) {
        printf("SK : write EV_SYN failure : %s %d\n", __FUNCTION__, __LINE__);
        return;
    }
}

void SimulateKeyEvent::send_full_key_event(unsigned short key_code)
{
     send_button_event(key_code, 1);
     send_button_event(key_code, 0);
}

void SimulateKeyEvent::send_wheel_events(short wheel_value){
    if(uinput_fd <= 0){
        printf("RC : %s please call init_dev first/n", __FUNCTION__);
        open_dev();
        if(uinput_fd <= 0)
            return;
    }
    /* Move pointer to (0,0) location */
    memset(&event, 0, sizeof(event));
    gettimeofday(&event.time, NULL);
    event.type = EV_REL;
    event.code = REL_WHEEL;
    event.value = wheel_value;
    write(uinput_fd, &event, sizeof(event));
    event.type = EV_SYN;
    event.code = SYN_REPORT;
    event.value = 0;
    write(uinput_fd, &event, sizeof(event));
}

void SimulateKeyEvent::close_dev(void)
{
    if (uinput_fd > 0) {
        ioctl(uinput_fd, UI_DEV_DESTROY);
        close(uinput_fd);
    }
}
#endif


#if 0
int main(int argc, char **argv){
  printf("argc value: %d\n", argc);
  if(argc <2){
    printf("Please specified the uinput device path/n");
    return -1;
  }
  printf("The device is :%s/n",argv[1]);
  if(init_dev(argv[1]) < 0){
    printf("Call init_uinput_dev failure/n");
    return -1;
  }

  while(1){
    printf("we will send a click and a button event/n");
    //send_click_events();
    send_button_event(KEY_LEFT, 1);
    send_button_event(KEY_LEFT, 0);
    sleep(3);
    send_button_event(KEY_1,1);
    send_button_event(KEY_1,0);
    sleep(2);
    send_button_event(KEY_DOWN,1);
    send_button_event(KEY_DOWN,0);
    sleep(2);
    send_button_event(KEY_2,1);
    send_button_event(KEY_2,0);
    sleep(2);
    send_button_event(KEY_A,1);
    send_button_event(KEY_A,0);
    sleep(2);
  /*
    printf("we will call send_wheel_events/n");
    send_wheel_events(10);
    printf("We will wheel back up/n");
    sleep(2);

    send_wheel_events(-10);
  */
  }
  close_dev();
  return 0;
}
#endif
