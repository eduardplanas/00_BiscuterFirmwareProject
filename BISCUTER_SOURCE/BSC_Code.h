#ifndef BSC_CODE
#define BSC_CODE

#include"pal_can_conf.h"

#define GPIO_SET     1
#define GPIO_RESET   0

#define LOCK    1
#define UNLOCK  0

typedef enum
{
    UNBRAKED = 0,
    BRAKING,
    BRAKED,
    UNBRAKING
} brake_typedef;

#define BRAKING_TIMEOUT 100
#define UNBRAKING_TIMEOUT 100

#define STOP    0
#define FWD     1
#define REV     2


#define MSG_ID_LEFT_MCU_INFO_1              0x10261012
#define MSG_ID_LEFT_MCU_INFO_2              0x10261013
#define MSG_ID_RIGHT_MCU_INFO_1             0x10261022
#define MSG_ID_RIGHT_MCU_INFO_2             0x10261023
#define MSG_ID_HMI_INFO                     0x1026105A
#define MSG_ID_BMS_BASIC_INF_1              0x101
#define MSG_ID_BMS_BASIC_INF_2              0x201
#define MSG_ID_BMS_FAILURE_STATE            0x301
#define MSG_ID_BMS_BASIC_INF_3              0x401

typedef enum
{
 CAN_FRAME_RX_LEFT_MCU_INFO_1=0,
 CAN_FRAME_RX_LEFT_MCU_INFO_2,
 CAN_FRAME_RX_RIGHT_MCU_INFO_1,
 CAN_FRAME_RX_RIGHT_MCU_INFO_2,
 CAN_FRAME_RX_HMI_INFO,
 CAN_FRAME_RX_BMS_BASIC_INF_1,
 CAN_FRAME_RX_BMS_BASIC_INF_2,
 CAN_FRAME_RX_BMS_FAILURE_STATE,
 CAN_FRAME_RX_BMS_BASIC_INF_3,
 NUM_CAN_RX_FRAMES
} RX_CAN_Frames_typedef;


#define CAN_MSG_ID_OBDII_PID_REQUEST		0x7DF
#define CAN_MSG_ID_OBDII_PID_CONSECUTIVE	0x7E0
#define CAN_MSG_ID_OBDII_PID_REPLY			0x7E8

#define CAN_MSG_HWT901BCAN                  0x050

#define CAN_OK		0
#define CAN_ERROR	1

#define CAN_TIMEOUT_FAILURE 30

typedef struct{
    uint8_t moto_error:1;
    uint8_t hall_error:1;
    uint8_t throttle_error:1;
    uint8_t mcu_error:1;
    uint8_t brake_error:1;
    uint8_t lamehome_bit:1;
    uint8_t lock:1;
    uint8_t brake:1;
    uint8_t cruise:1;
    uint8_t sidebrake:1;
    uint8_t prnd:2;
    uint8_t gear:2;
    uint16_t rpm;
    uint16_t battery_voltage;
    uint16_t battery_current;
    uint8_t mcu_temperature;
    uint8_t motor_temperature;
    uint8_t hall_a_status:1;
    uint8_t hall_b_status:1;
    uint8_t hall_c_status:1;
    uint8_t throttle_signal;
    uint8_t mcu_overcurrent:1;
    uint8_t mcu_overvoltage:1;
    uint8_t mcu_overtemperature:1;
    uint8_t motor_overtemperature:2;
}st_mcu_info;

typedef struct{
    uint32_t odometer;
    uint16_t tripmeter;
    uint8_t speed;
    uint16_t count;
}st_hmi_info;

typedef struct{
    uint16_t packvoltage;   //0.1
    uint16_t packcurrent;   //0.1
    uint16_t maxdischargecurrent; //0.1
    uint8_t maxchargecurrent;
    uint8_t faultlevel:2;
    uint8_t chargewarninglevel:2;
    uint8_t dischargewarninglevel:2;

    uint16_t maxcellvoltage;
    uint16_t mincellvoltage;
    uint8_t maxcellvoltageindex;
    uint8_t mincellvoltageindex;
    uint8_t chargestatus:1;
    uint8_t dischargestatus:1;
    uint8_t allowfeedbackcurrent:1;
    uint8_t chargermosstatus;
    uint8_t dischargemosstatus;
    uint8_t predischargestatus;
    uint8_t chargerblockmosstatus;
    uint8_t dischargeblockmosstatus;
    uint8_t cellheatsignal;
    uint8_t acckeysignal;
    uint8_t chargerinsertsignal;

    uint8_t soc;
    uint8_t maxcelltemperature;
    uint8_t mincelltemperature;
    uint8_t mostemperature;
    uint16_t remaincapacity;
    uint16_t cyclecounter;
}st_bms_info;

typedef struct{
    uint8_t protection:1;
    uint8_t celldrop:1;
    uint8_t imbalance:1;
    uint8_t estimate:1;
    uint8_t record:1;
    uint8_t rtc:1;
    uint8_t overcharge:1;
    uint8_t primaryoverdischarge:1;
    uint8_t primaryovercurrent:1;
    uint8_t overchargecurrent:1;
    uint8_t prechargeovertime:1;
    uint8_t mostempsensor:1;
    uint8_t celltempsensor:1;
    uint8_t overdischargertemp:1;
    uint8_t overchargetemp:1;
    uint8_t underdischargetemp:1;
    uint8_t underchargetemp:1;
    uint8_t overtempdischmos:1;
    uint8_t overtempchargemos:1;
    uint8_t overtempsprestart:1;
}st_bms_warning;

typedef struct{
    uint8_t protection:1;
    uint8_t celldrop:1;
    uint8_t imbalance:1;
    uint8_t estimate:1;
    uint8_t record:1;
    uint8_t rtc:1;
    uint8_t dischargemosfet:1;
    uint8_t chargemosfet:1;
    uint8_t overcharge:1;
    uint8_t primaryoverdischarge:1;
    uint8_t secondaryoverdischarge:1;
    uint8_t primaryovercurrent:1;
    uint8_t secondaryovercurrent:1;
    uint8_t overchargecurrent:1;
    uint8_t prestartfail:1;
    uint8_t prechargeovertime:1;
    uint8_t mostempsensor:1;
    uint8_t celltempsensor:1;
    uint8_t overdischargertemp:1;
    uint8_t overchargetemp:1;
    uint8_t underdischargetemp:1;
    uint8_t underchargetemp:1;
    uint8_t overtempdischmos:1;
    uint8_t overtempchargemos:1;
    uint8_t overtempsprestart:1;
    uint8_t rom:1;
    uint8_t dischargefuseburned:1;
    uint8_t chargefuseburned:1;
    uint8_t thirdovercurrent:1;
    uint8_t forthovercurrent:1;
    uint8_t config:1;
}st_bms_error;

typedef struct{
    st_bms_info     inf;
    st_bms_error    err;
    st_bms_warning warn;
}st_bms;

typedef struct{
    uint32_t cvn[4];
    uint16_t calid[17];
    uint8_t vin[17];
    uint32_t Odometer;
	uint8_t Speed;
}st_vcu_info;

typedef struct{
    uint16_t Acceleration[3];
    uint16_t AngularVelocity[3];
    uint16_t AngleOutput[3];
    uint16_t MagneticField[3];
}st_imu;

typedef enum
{
    X = 0,
    Y,
    Z
} axis_typedef;

extern void SteeringLockTask(uint8_t STL_status);
extern void PowerManagementTask(void);
extern void ParkingActuator(uint8_t status);
extern void ParkingBrakeControlTaskMomentary(void);
extern void ParkingBrakeControlTaskLatched(void);

extern void Call_Back_CAN0_Tx_Test(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
extern void Call_Back_CAN1_Tx_Test(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
extern void CAN_Test1(uint8_t CanNum_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
extern void CAN_Test0(uint8_t CanNum_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
void Call_Back_CAN1_Tx_MCU_L_I1(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
void Call_Back_CAN1_Tx_MCU_L_I2(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
void Call_Back_CAN1_Tx_MCU_R_I1(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
void Call_Back_CAN1_Tx_MCU_R_I2(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
void Call_Back_CAN1_Tx_HMI(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
void Call_Back_CAN1_Tx_BMS_INF_1(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
void Call_Back_CAN1_Tx_BMS_INF_2(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
void Call_Back_CAN1_Tx_BMS_INF_3(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
void Call_Back_CAN1_Tx_BMS_FAILURE(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
void Call_Back_CAN_HWT901BCAN(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
uint8_t Get_MCU_CAN_Status(void);
void CAN_Frames_Timeout_Check(void);

#endif /* BSC_CODE */
