#include "AppTest.h"
#include "databank.h"
bool GPIO_PIN_HIGH_b;
bool GPIO_PIN_LOW_b;

uint8_t DataBuff_0[8] = {0, 0, 0, 0, 0, 0, 0, 0};
uint8_t DataBuff_1[8] = {1, 1, 1, 1, 1, 1, 1, 1};
uint8_t DataBuff_2[8] = {2, 2, 2, 2, 2, 2, 2, 2};
uint8_t GpioInpdata[8];
uint8_t GpioInpdata1[8];
uint32_t i;

/*void Call_Back_CAN0_Tx_Test(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32)
{
  CanMsgTransmit(CAN_0, DataBuff_0, 8, 0, 0, CanId_u32 + 1);
  return;
}
*/
/*void Call_Back_CAN1_Tx_Test(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32)
{
  
  Set_GPO_State(A7_GPOUTPUT1_HS1_E, DataBuff_pu8[0]);
  Set_GPO_State(B7_GPOUTPUT2_HS2_E, DataBuff_pu8[1]);
  Set_GPO_State(A8_GPOUTPUT3_HS3_E, DataBuff_pu8[2]);
  Set_GPO_State(A4_GPOUTPUT4_LS1_E, DataBuff_pu8[3]);
  Set_GPO_State(A5_GPOUTPUT5_LS2_E, DataBuff_pu8[4]);
  return;
}
*/
void Call_Back_CAN2_Tx_Test(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32)
{
  CanMsgTransmit(CAN_2, DataBuff_0, 8, 0, 0, CanId_u32 + 1);

  return;
}

void Test_GpioInput(void)
{
  GpioInpdata[0] = Get_GPInput_State(B4_GPINUPUT1_E); // Read gpio input
  GpioInpdata[1] = Get_GPInput_State(B5_GPINUPUT2_E);
  GpioInpdata[2] = Get_GPInput_State(B6_GPINUPUT3_E);
 
  CanMsgTransmit(CAN_1, &GpioInpdata[0], 8, 0, 0, 0x200);
  return;
}

// void Test_GpioOutput(void)
// {
//   GPIO_PIN_HIGH_b = !GPIO_PIN_HIGH_b;

//   Set_GPO_State(GPOUTPUT6_E, GPIO_PIN_HIGH_b);
//   Set_GPO_State(GPOUTPUT7_E, GPIO_PIN_HIGH_b);
//   Set_GPO_State(GPOUTPUT8_E, GPIO_PIN_HIGH_b);

//   return;
// }
void CAN_functionality()
{
  // void CAN1_Tx_Test1(uint8_t CanNum_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32)
  // {
  DataBuff_1[0] = 1;
  DataBuff_1[1] = 1;
  DataBuff_1[2] = 1;
  DataBuff_1[3] = 1;
  DataBuff_1[4] = 1;
  DataBuff_1[5] = 1;
  DataBuff_1[6] = 1;
  DataBuff_1[7] = 1;
  CanMsgTransmit(CAN_1, DataBuff_1, 8, 0, 0, 0x181);
  // return;
  // }

  // void CAN0_Tx_Test0(uint8_t CanNum_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32)
  // {

  DataBuff_0[0] = 2;
  DataBuff_0[1] = 2;
  DataBuff_0[2] = 2;
  DataBuff_0[3] = 2;
  DataBuff_0[4] = 2;
  DataBuff_0[5] = 2;
  DataBuff_0[6] = 2;
  DataBuff_0[7] = 2;
  CanMsgTransmit(CAN_0, DataBuff_0, 8, 0, 0, 0x180);
  // return;
  // }

  // void CAN2_Tx_Test2(uint8_t CanNum_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32)
  // {
  DataBuff_2[0] = 3;
  DataBuff_2[0] = 3;
  DataBuff_2[1] = 3;
  DataBuff_2[2] = 3;
  DataBuff_2[3] = 3;
  DataBuff_2[4] = 3;
  DataBuff_2[5] = 3;
  DataBuff_2[6] = 3;
  DataBuff_2[7] = 3;
  CanMsgTransmit(CAN_2, DataBuff_2, 8, 0, 0, 0x182);
  //   return;
  // }
}
void can1()
{
   CanMsgTransmit(CAN_1, DataBuff_2, 8, 0, 0, 0x187);
}