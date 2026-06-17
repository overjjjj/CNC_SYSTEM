#ifndef PANELKEYMAP_H
#define PANELKEYMAP_H

namespace PanelKeyMap {

enum P2092Bit {
    P2092_Manual = 0,
    P2092_Handwheel = 1,
    P2092_Home = 2,
    P2092_Jog = 3,
    P2092_HandwheelX1 = 4,
    P2092_HandwheelX10 = 5,
    P2092_HandwheelX100 = 6,
    P2092_HandwheelX1000 = 7,
    P2092_OptionalStopM01 = 8,
    P2092_Auto = 9,
    P2092_MDI = 10,
    P2092_SingleBlock = 11,
    P2092_Reset = 12,
    P2092_OvertravelRelease = 13,
    P2092_HandwheelSimulation = 14,
    P2092_BlockSkip = 15,
    P2092_WorkpieceCoolant = 16,
    P2092_Coolant1 = 17,
    P2092_Coolant2 = 18,
    P2092_Coolant3 = 19,
    P2092_ToolCoolant = 20,
    P2092_Dresser1 = 21,
    P2092_Dresser2 = 22,
    P2092_MachineLock = 23
};

enum P2093Bit {
    P2093_WorkLight = 0,
    P2093_ReturnReference = 1,
    P2093_TableForward = 2,
    P2093_TableReverse = 3,
    P2093_SafetyDoor = 4,
    P2093_JogPositive = 5,
    P2093_JogNegative = 6,
    P2093_AxisX = 7,
    P2093_AxisZ = 8,
    P2093_AxisA = 9,
    P2093_AxisB1 = 10,
    P2093_AxisB2 = 11,
    P2093_AxisC = 12,
    P2093_Rapid = 13,
    P2093_CycleStart = 14,
    P2093_CycleStop = 15,
    P2093_Chuck = 16,
    P2093_SubTailstock = 17,
    P2093_LoaderDoor = 18,
    P2093_MeasureCylinder = 19,
    P2093_DressingCylinder = 20,
    P2093_K1 = 21,
    P2093_K2 = 22,
    P2093_K3 = 23
};

enum P2094Bit {
    P2094_K4 = 0,
    P2094_K5 = 1,
    P2094_K6 = 2,
    P2094_K7 = 3,
    P2094_SpindleOrient = 4,
    P2094_SpindleReverse = 5,
    P2094_SpindleStop = 6,
    P2094_SpindleForward = 7,
    P2094_EmergencyStop = 8,
    P2094_Lubrication = 9,
    P2094_ToolStartStop = 10
};

}

#endif // PANELKEYMAP_H
