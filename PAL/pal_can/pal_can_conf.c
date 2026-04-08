/*******************************************************************************
|-------------------------------------------------------------------------------
|   FILE DESCRIPTION
|-------------------------------------------------------------------------------
|    File           : pal_can_conf.c
|    Project        : VCU SDK
|    Description    : The file contains the configration data of CAN module
|-------------------------------------------------------------------------------
|
|-------------------------------------------------------------------------------
|               A U T H O R   I D E N T I T Y
|-------------------------------------------------------------------------------
|   Date              Name                        Company
| ----------     ---------------     -----------------------------------
| 08/12/2023       Jeevan Jestin N             Sloki Software Technologies LLP
|-------------------------------------------------------------------------------
|******************************************************************************/

/*******************************************************************************
 *  HEADER FILE INCLUDES
 ******************************************************************************/
#include"pal_can_conf.h"
#include"AppTest.h"
#include "BSC_Code.h"
#include "OBDII.h"

/*******************************************************************************
 *  MACRO DEFINITION
 ******************************************************************************/
// #define TOTAL_RX_FILTER_CAN_0       9
// #define TOTAL_RX_FILTER_CAN_1       3
// #define TOTAL_RX_FILTER_CAN_2       9
/*******************************************************************************
 *  GLOBAL VARIABLES DEFNITION 
 ******************************************************************************/
// const uint8_t can0RxSize_u8 = 8;
// const uint8_t can1RxSize_u8 = 3;
// const uint8_t can2RxSize_u8 = 8;


const uint8_t Can0_Rx_filter_u8 = 10;
const uint8_t Can1_Rx_filter_u8 = 17;
const uint8_t Can2_Rx_filter_u8 = 8;


// CanRxFilterConf_St_t Can0RxFilterConf_aSt[];
// CanRxFilterConf_St_t Can1RxFilterConf_aSt[];
// CanRxFilterConf_St_t Can2RxFilterConf_aSt[];
/*******************************************************************************
 *  STRUCTURE AND ENUM DEFNITION 
 ******************************************************************************/
CanRxFilterConf_St_t Can0RxFilterConf_aSt[TOTAL_RX_FILTER_CAN_0] = 
{
    {0x18FEBF0B,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x18FEF200,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x0CF00300,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x0CF00400,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x18F0010B,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x18FECA0B,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x18FEF100,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x111,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN0_Tx_Test},
    {CAN_MSG_ID_OBDII_PID_REQUEST,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN1_OBDII_PID_REQUEST},
    {CAN_MSG_ID_OBDII_PID_CONSECUTIVE,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN1_OBDII_PID_CONSECUTIVE},
};

CanRxFilterConf_St_t Can1RxFilterConf_aSt[TOTAL_RX_FILTER_CAN_1] = 
{
    {0x7F0,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,NULL},
//    {0x7DF,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,NULL},
    {0x222,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN1_Tx_Test},
    {0x18DB33F1,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x18DA10F1,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x710,0x710,RX_FIFO_BUFF_E,STD_IDE_E,NULL},
    {MSG_ID_LEFT_MCU_INFO_1,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,Call_Back_CAN1_Tx_MCU_L_I1},
    {MSG_ID_LEFT_MCU_INFO_2,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,Call_Back_CAN1_Tx_MCU_L_I2},
    {MSG_ID_RIGHT_MCU_INFO_1,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,Call_Back_CAN1_Tx_MCU_R_I1},
    {MSG_ID_RIGHT_MCU_INFO_2,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,Call_Back_CAN1_Tx_MCU_R_I2},
    {MSG_ID_HMI_INFO,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,Call_Back_CAN1_Tx_HMI},
    {MSG_ID_BMS_BASIC_INF_1,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN1_Tx_BMS_INF_1},
    {MSG_ID_BMS_BASIC_INF_2,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN1_Tx_BMS_INF_2},
    {MSG_ID_BMS_FAILURE_STATE,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN1_Tx_BMS_FAILURE},
    {MSG_ID_BMS_BASIC_INF_3,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN1_Tx_BMS_INF_3},
    {CAN_MSG_HWT901BCAN,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN_HWT901BCAN},
//    {CAN_MSG_ID_OBDII_PID_REQUEST,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN1_OBDII_PID_REQUEST},
//    {CAN_MSG_ID_OBDII_PID_CONSECUTIVE,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN1_OBDII_PID_CONSECUTIVE},
};

CanRxFilterConf_St_t Can2RxFilterConf_aSt[TOTAL_RX_FILTER_CAN_2] = 
{
    {0x18FECA5A,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0X18F00503,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x0C61D0D1,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x0C62D0D1,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x0C63D0D1,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x0C64D0D1,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x18FF2A04,0x1FFFFFFF,RX_FIFO_BUFF_E,EXT_IDE_E,NULL},
    {0x333,0x7FF,RX_FIFO_BUFF_E,STD_IDE_E,Call_Back_CAN2_Tx_Test},

};

RSCANchannelConf_St_t RSCANchannelConf_aSt[] = 
{
    /* Note:
            CAN configuration channel number should be in sequential order 
    */
    {true,CAN_FD_MODE_E,CAN_0,TOTAL_RX_FILTER_CAN_0,Can0RxFilterConf_aSt},
    {true,CAN_FD_MODE_E,CAN_1,TOTAL_RX_FILTER_CAN_1,Can1RxFilterConf_aSt},
    {true,CAN_FD_MODE_E,CAN_2,TOTAL_RX_FILTER_CAN_2,Can2RxFilterConf_aSt},
};
RSCANBaudconfg_St_t RSCANbaudconfg_aSt[] =
{
    /* Note:
            CAN Baudrate configuration should be in sequential order 
    */
    {_500K_BAUDRATE_E,_2MBPS_BAUDRATE_E},
    {_500K_BAUDRATE_E,_2MBPS_BAUDRATE_E},
    {_500K_BAUDRATE_E,_2MBPS_BAUDRATE_E},
};

/*******************************************************************************
 *  STATIC FUNCTION PROTOTYPES
 ******************************************************************************/

/*******************************************************************************
 *  FUNCTION DEFINITIONS
 ******************************************************************************/

/* -----------------------------------------------------------------------------
*  FUNCTION DESCRIPTION
*  -----------------------------------------------------------------------------
*   Function Name : NONE
*   Description   : NONE
*   Parameters    : None
*   Return Value  : None
*  ---------------------------------------------------------------------------*/

/*---------------------- End of File -----------------------------------------*/