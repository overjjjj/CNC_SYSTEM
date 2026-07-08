QMAKEFEATURES += $$PWD/features
QT       += core gui network  serialport
QT       += sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    GraphicsWidghts/TwoDimensionalGraphics/drawarea.cpp \
    GraphicsWidghts/TwoDimensionalGraphics/element.cpp \
    GraphicsWidghts/TwoDimensionalGraphics/graphwidget.cpp \
    MessageWidghts/frm_message_list.cpp \
    OffsetWidghts/PopUp/frm_tool_blade_edge_pop_up.cpp \
    OffsetWidghts/PopUp/frm_tool_magazine_pop_up.cpp \
    OffsetWidghts/frm_offset_coordinates.cpp \
    OffsetWidghts/frm_offset_custom_variable.cpp \
    OffsetWidghts/frm_offset_grind_and_polish.cpp \
    OffsetWidghts/frm_offset_grind_manual.cpp \
    grindingdownloadtask.cpp \
    grindingparameterpreviewrules.cpp \
    OffsetWidghts/frm_offset_magazine_list.cpp \
    OffsetWidghts/frm_offset_measurement.cpp \
    OffsetWidghts/frm_offset_parameter.cpp \
    Pitch/mypitchcaucle.cpp \
    PreprocessThreads/format_determination_thread.cpp \
    ProgramWidghts/frm_program_edit.cpp \
    ProgramWidghts/frm_program_folder_management.cpp \
    ProgramWidghts/frm_program_import_or_export.cpp \
    QRoundProgressBar.cpp \
    GraphicsWidghts/frm_graphics.cpp \
    HelpWidghts/frm_help.cpp \
    MainWidghts/frm_main.cpp \
    MessageWidghts/frm_message.cpp \
    OffsetWidghts/frm_offset.cpp \
    ProgramWidghts/frm_program.cpp \
    SystemWidghts/Diagnosis/frm_overall_diagnosis.cpp \
    SystemWidghts/Diagnosis/frm_sys_coordinate_diagnosis.cpp \
    SystemWidghts/Diagnosis/frm_sys_dev_diagon.cpp \
    SystemWidghts/Diagnosis/frm_sys_diagn.cpp \
    SystemWidghts/Diagnosis/frm_sys_in_diagnosis.cpp \
    SystemWidghts/Diagnosis/frm_sys_mainaxisstatis_diag.cpp \
    SystemWidghts/Diagnosis/frm_sys_motor_diagnosis.cpp \
    SystemWidghts/Diagnosis/frm_sys_out_diagnosis.cpp \
    SystemWidghts/Diagnosis/frm_sys_panel_diagnosis.cpp \
    SystemWidghts/Diagnosis/frm_sys_position_diagnosis.cpp \
    SystemWidghts/Diagnosis/frm_sys_servaxis_diagn.cpp \
    SystemWidghts/frm_sys_advanced_debug.cpp \
    SystemWidghts/frm_sys_axis_program.cpp \
    SystemWidghts/frm_sys_coordinates.cpp \
    SystemWidghts/frm_sys_fpga.cpp \
    SystemWidghts/frm_sys_data_collection.cpp \
    SystemWidghts/frm_sys_parameter.cpp \
    SystemWidghts/frm_sys_pitch_compensation.cpp \
    SystemWidghts/frm_system.cpp \
    SystemWidghts/guideform_pitch.cpp \
    buttoncustomcontrol.cpp \
    calculate.cpp \
    frm_message_box.cpp \
    grindingprocessstore.cpp \
    hmidesignstyle.cpp \
    main.cpp \
    mainwindow.cpp \
    mycombox.cpp \
    myglobalvaldef.cpp \
    LogThread/mylogthread.cpp \
    mymessagebox.cpp \
    myncjudgethread.cpp \
    mynctranslthread.cpp \
    mynctraslate.cpp \
    myoperationlog.cpp \
    myqfilesystemmodel.cpp \
    mythread.cpp \
    pre_compile.cpp \
    serialcomm/myserialport.cpp \
    serialcomm/serialthread.cpp \
    serialcomm/simulatekeyevent.cpp \
    simulatekeyboardevents.cpp \
    tcpclient/tcpclientworker.cpp \
    tcpclient/tcpcontroller.cpp \
    tcpclient/tcpthread.cpp

HEADERS += \
    GCodeCmd.h \
    GraphicsWidghts/TwoDimensionalGraphics/drawarea.h \
    GraphicsWidghts/TwoDimensionalGraphics/element.h \
    GraphicsWidghts/TwoDimensionalGraphics/graphwidget.h \
    MessageWidghts/frm_message_list.h \
    MyHmiKeyInfo.h \
    OffsetWidghts/PopUp/frm_tool_blade_edge_pop_up.h \
    OffsetWidghts/PopUp/frm_tool_magazine_pop_up.h \
    OffsetWidghts/frm_offset_coordinates.h \
    OffsetWidghts/frm_offset_custom_variable.h \
    OffsetWidghts/frm_offset_grind_and_polish.h \
    OffsetWidghts/frm_offset_grind_manual.h \
    grindingdownloadtask.h \
    grindingparameterpreviewrules.h \
    OffsetWidghts/frm_offset_magazine_list.h \
    OffsetWidghts/frm_offset_measurement.h \
    OffsetWidghts/frm_offset_parameter.h \
    Pitch/mypitchcaucle.h \
    PlcDownloader.h \
    PreprocessThreads/format_determination_thread.h \
    ProgramWidghts/frm_program_edit.h \
    ProgramWidghts/frm_program_folder_management.h \
    ProgramWidghts/frm_program_import_or_export.h \
    QRoundProgressBar.h \
    GraphicsWidghts/frm_graphics.h \
    HelpWidghts/frm_help.h \
    MainWidghts/frm_main.h \
    MessageWidghts/frm_message.h \
    OffsetWidghts/frm_offset.h \
    ProgramWidghts/frm_program.h \
    SystemWidghts/Diagnosis/frm_overall_diagnosis.h \
    SystemWidghts/Diagnosis/frm_sys_coordinate_diagnosis.h \
    SystemWidghts/Diagnosis/frm_sys_dev_diagon.h \
    SystemWidghts/Diagnosis/frm_sys_diagn.h \
    SystemWidghts/Diagnosis/frm_sys_in_diagnosis.h \
    SystemWidghts/Diagnosis/frm_sys_mainaxisstatis_diag.h \
    SystemWidghts/Diagnosis/frm_sys_motor_diagnosis.h \
    SystemWidghts/Diagnosis/frm_sys_out_diagnosis.h \
    SystemWidghts/Diagnosis/frm_sys_panel_diagnosis.h \
    SystemWidghts/Diagnosis/frm_sys_position_diagnosis.h \
    SystemWidghts/Diagnosis/frm_sys_servaxis_diagn.h \
    SystemWidghts/frm_sys_advanced_debug.h \
    SystemWidghts/frm_sys_axis_program.h \
    SystemWidghts/frm_sys_coordinates.h \
    SystemWidghts/frm_sys_fpga.h \
    SystemWidghts/frm_sys_data_collection.h \
    SystemWidghts/frm_sys_parameter.h \
    SystemWidghts/frm_sys_pitch_compensation.h \
    SystemWidghts/frm_system.h \
    SystemWidghts/guideform_pitch.h \
    buttoncustomcontrol.h \
    calculate.h \
    frm_message_box.h \
    grindingprocessstore.h \
    hmidesignstyle.h \
    mainwindow.h \
    mycombox.h \
    myglobalvaldef.h \
    LogThread/mylogthread.h \
    mymessagebox.h \
    myncjudgethread.h \
    mynctranslthread.h \
    mynctraslate.h \
    myoperationlog.h \
    myqfilesystemmodel.h \
    panelkeymap.h \
    mythread.h \
    point.h \
    pre_compile.h \
    serialcomm/myserialport.h \
    serialcomm/serialthread.h \
    serialcomm/simulatekeyevent.h \
    simulatekeyboardevents.h \
    tcpclient/tcpclientworker.h \
    tcpclient/tcpcontroller.h \
    tcpclient/tcpthread.h

FORMS += \
    GraphicsWidghts/frm_graphics.ui \
    HelpWidghts/frm_help.ui \
    MainWidghts/frm_main.ui \
    MessageWidghts/frm_message.ui \
    MessageWidghts/frm_message_list.ui \
    OffsetWidghts/PopUp/frm_tool_blade_edge_pop_up.ui \
    OffsetWidghts/PopUp/frm_tool_magazine_pop_up.ui \
    OffsetWidghts/frm_offset.ui \
    OffsetWidghts/frm_offset_coordinates.ui \
    OffsetWidghts/frm_offset_custom_variable.ui \
    OffsetWidghts/frm_offset_grind_and_polish.ui \
    OffsetWidghts/frm_offset_grind_manual.ui \
    OffsetWidghts/frm_offset_magazine_list.ui \
    OffsetWidghts/frm_offset_measurement.ui \
    OffsetWidghts/frm_offset_parameter.ui \
    ProgramWidghts/frm_program.ui \
    ProgramWidghts/frm_program_edit.ui \
    ProgramWidghts/frm_program_folder_management.ui \
    ProgramWidghts/frm_program_import_or_export.ui \
    SystemWidghts/Diagnosis/frm_overall_diagnosis.ui \
    SystemWidghts/Diagnosis/frm_sys_coordinate_diagnosis.ui \
    SystemWidghts/Diagnosis/frm_sys_dev_diagon.ui \
    SystemWidghts/Diagnosis/frm_sys_diagn.ui \
    SystemWidghts/Diagnosis/frm_sys_in_diagnosis.ui \
    SystemWidghts/Diagnosis/frm_sys_mainaxisstatis_diag.ui \
    SystemWidghts/Diagnosis/frm_sys_motor_diagnosis.ui \
    SystemWidghts/Diagnosis/frm_sys_out_diagnosis.ui \
    SystemWidghts/Diagnosis/frm_sys_position_diagnosis.ui \
    SystemWidghts/Diagnosis/frm_sys_servaxis_diagn.ui \
    SystemWidghts/frm_sys_advanced_debug.ui \
    SystemWidghts/frm_sys_axis_program.ui \
    SystemWidghts/frm_sys_coordinates.ui \
    SystemWidghts/frm_sys_data_collection.ui \
    SystemWidghts/frm_sys_fpga.ui \
    SystemWidghts/frm_sys_parameter.ui \
    SystemWidghts/frm_sys_pitch_compensation.ui \
    SystemWidghts/frm_system.ui \
    SystemWidghts/guideform_pitch.ui \
    buttoncustomcontrol.ui \
    frm_message_box.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    images.qrc

