 //https://community.renesas.com/mcu/rh850/f/rh850-forum/19322/how-to-access-the-gpio-pins/63592

#include "BSC_Code.h"
#include "databank.h"

uint8_t CAN0_Data[8]={0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10};
uint8_t CAN1_Data[8]={0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11};
//uint8_t DataBuff_0[8] = {0, 0, 0, 0, 0, 0, 0, 0};
//uint8_t DataBuff_1[8] = {1, 1, 1, 1, 1, 1, 1, 1};
//uint8_t DataBuff_2[8] = {2, 2, 2, 2, 2, 2, 2, 2};
uint8_t mcu_l_i1_buffer[8];
uint8_t mcu_l_i2_buffer[8];
uint8_t mcu_r_i1_buffer[8];
uint8_t mcu_r_i2_buffer[8];
uint8_t hmi_buffer[8];
uint8_t test_buffer[8];

st_mcu_info MCU_Left;
st_mcu_info MCU_Right;
st_hmi_info HMI;
st_bms BMS;
st_vcu_info VCU;
st_imu IMU;
//uint8_t STL_status;
uint8_t ParkingBrakeStatus;
uint16_t CAN_RX_FrameTimeout[NUM_CAN_RX_FRAMES];

void SteeringLockTask(uint8_t STL_status){
    uint32_t i=0;
    uint8_t cycles=0;

/* TODO: repeat the sequence to ensure mechanism movement*/
/* Frame 0x222 byte 0 bit 1 set to 1: unlock steering lock 0: lock steering lock*/
    if(STL_status==UNLOCK){
        //synch
        PORT.P10 |= 1<<3;
        for(i=0;i<15000;i++);
        PORT.P10 &= ~(1<<3);
        for(i=0;i<(200000);i++);
        for(cycles=0;cycles<8; cycles++){
            //1ms up
            PORT.P10 |= 1<<3;
            for(i=0;i<14000;i++);
            //3ms down
            PORT.P10 &= ~(1<<3);
            for(i=0;i<(75000);i++);
            //3ms up
            PORT.P10 |= 1<<3;
            for(i=0;i<(61000);i++);
            //1ms down
            PORT.P10 &= ~(1<<3);
            for(i=0;i<(37000);i++);
        }
        //1ms up
        PORT.P10 |= 1<<3;
        for(i=0;i<(15000);i++);
    }
    else{
        //synch
        PORT.P10 |= 1<<3;
        for(i=0;i<15000;i++);
        PORT.P10 &= ~(1<<3);
        for(i=0;i<200000;i++);
        for(cycles=0;cycles<8; cycles++){
            //3ms up
            PORT.P10 |= 1<<3;
            for(i=0;i<(61000);i++);  
            //1ms down
            PORT.P10 &= ~(1<<3);
            for(i=0;i<(37000);i++);
            STL_status=1;           
             // 1ms up
            PORT.P10 |= 1<<3;
            for(i=0;i<14000;i++);       
            //3ms down
            PORT.P10 &= ~(1<<3);
            for(i=0;i<(75000);i++);
        }
        //1ms up
        PORT.P10 |= 1<<3;
        for(i=0;i<(15000);i++);
    }
/* TODO: Add delay after send the comand.*/
}

void PowerManagementTask(void){
    static uint16_t cnt_PS_Status=0;

/*    if (cnt_PS_Status==0){
        Set_GPO_State(A7_GPOUTPUT1_HS1_E, GPIO_SET);
        cnt_PS_Status=1;
    }
    else{
        Set_GPO_State(A7_GPOUTPUT1_HS1_E, GPIO_RESET);
        cnt_PS_Status=0;
    }
        */
    if (!Get_GPInput_State(B4_GPINUPUT1_E))  cnt_PS_Status++;
    else{
        cnt_PS_Status=0;
        SteeringLockTask(UNLOCK);
        Set_GPO_State(A7_GPOUTPUT1_HS1_E, GPIO_SET);

    }
    
    if (cnt_PS_Status>=40){
        SteeringLockTask(LOCK);
    }
    if (cnt_PS_Status>=100){
        Set_GPO_State(A7_GPOUTPUT1_HS1_E, GPIO_RESET);
        cnt_PS_Status = 100;
    }  

}

void ParkingBrakeControlTaskMomentary(void){
    static uint16_t btn_PS_Status=0;
    static uint8_t CounterParkingInAction=0;

     if (Get_GPInput_State(B5_GPINUPUT2_E)){
            btn_PS_Status++;
            if (btn_PS_Status>300) btn_PS_Status = 300;
     } 
     else   btn_PS_Status = 0;

     switch(ParkingBrakeStatus){
        case UNBRAKED:
            if (btn_PS_Status>0){ 
                ParkingActuator(REV);
                //Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_RESET);  //FWD    
                //Set_GPO_State(B8_GPOUTPUT7_HS4_E, GPIO_SET);    //REV
                CounterParkingInAction = 0;
                ParkingBrakeStatus = BRAKING;
            }
            break;
            
        case BRAKING:
            CounterParkingInAction++;
            if (CounterParkingInAction>BRAKING_TIMEOUT){
                if(btn_PS_Status!=0){
                    //do nothing
                }
                else{
                    ParkingActuator(STOP);
                    //Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_RESET);  //FWD    
                    //Set_GPO_State(B8_GPOUTPUT7_HS4_E, GPIO_RESET);  //REV  
                    ParkingBrakeStatus = BRAKED;                                     
                }
            } 
            break;
        
        case BRAKED:
            if (btn_PS_Status>0){ 
                ParkingActuator(FWD);
                //Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_SET);  //FWD    
                //Set_GPO_State(B8_GPOUTPUT7_HS4_E, GPIO_RESET);    //REV
                CounterParkingInAction = 0;
                ParkingBrakeStatus = UNBRAKING;
            }
            break;
        
        case UNBRAKING:
            if (CounterParkingInAction>UNBRAKING_TIMEOUT){
                if(btn_PS_Status!=0){
                    //do nothing
                }
                else{
                    ParkingActuator(STOP);
                    //Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_RESET);  //FWD    
                    //Set_GPO_State(B8_GPOUTPUT7_HS4_E, GPIO_RESET);  //REV  
                    ParkingBrakeStatus = UNBRAKED;                                     
                }
            } 
            break;
     }
}

void ParkingActuator(uint8_t status){
    if (status==REV){
        Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_RESET);  //FWD
        Set_GPO_State(B8_GPOUTPUT6_HS4_E, GPIO_SET);    //REV
        //PORT.PU10 |= 1<<5;                              //REV
        //PORT.P10 |= 1<<5;
    }
    else if (status==FWD){
        Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_SET);    //FWD        
        Set_GPO_State(B8_GPOUTPUT6_HS4_E, GPIO_RESET);    //REV
       // PORT.PU10 &= ~(1<<5);                           //REV   
       // PORT.P10 &= ~(1<<5);  
    }
    else{
        Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_RESET);  //FWD  
        Set_GPO_State(B8_GPOUTPUT6_HS4_E, GPIO_RESET);    //REV
        //PORT.PU10 &= ~(1<<5);                           //REV   
        //PORT.P10 &= ~(1<<5);      
    }
}

void ParkingBrakeControlTaskLatched(void){
    static uint16_t btn_PS_Status=0;
    static uint8_t CounterParkingInAction=0;
    
 /*    if (Get_GPInput_State(B5_GPINUPUT2_E)){
        Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_RESET);  //FWD 
        PORT.PU10 |= 1<<5;
        PORT.P10 |= 1<<5;
     } 
     else{
        Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_SET);    //FWD    
        PORT.PU10 &= ~(1<<5);   
        PORT.P10 &= ~(1<<5);   
     }
*/

     if (Get_GPInput_State(B5_GPINUPUT2_E)){
            btn_PS_Status++;
            if (btn_PS_Status>300) btn_PS_Status = 300;
     } 
     else   btn_PS_Status = 0;

     switch(ParkingBrakeStatus){
        case UNBRAKED:
            if (btn_PS_Status>0){ 
                ParkingActuator(REV);
                //Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_RESET);  //FWD    
                //Set_GPO_State(B8_GPOUTPUT7_HS4_E, GPIO_SET);    //REV
                CounterParkingInAction = 0;
                ParkingBrakeStatus = BRAKING;
            }
            break;
            
        case BRAKING:
            CounterParkingInAction++;
            if (CounterParkingInAction>BRAKING_TIMEOUT){
                if(btn_PS_Status!=0){
                    //do nothing
                }
                else{
                    ParkingActuator(STOP);
                    //Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_RESET);  //FWD    
                    //Set_GPO_State(B8_GPOUTPUT7_HS4_E, GPIO_RESET);  //REV  
                    ParkingBrakeStatus = BRAKED;                                     
                }
            } 
            else ParkingBrakeStatus = BRAKED;
            break;
        
        case BRAKED:
            if (btn_PS_Status==0){ 
                ParkingActuator(FWD);
                //Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_SET);  //FWD    
                //Set_GPO_State(B8_GPOUTPUT7_HS4_E, GPIO_RESET);    //REV
                CounterParkingInAction = 0;
                ParkingBrakeStatus = UNBRAKING;
            }
            break;
        
        case UNBRAKING:
            CounterParkingInAction++;
            if (CounterParkingInAction>UNBRAKING_TIMEOUT){
                ParkingActuator(STOP);
                //Set_GPO_State(A8_GPOUTPUT3_HS3_E, GPIO_RESET);  //FWD    
                //Set_GPO_State(B8_GPOUTPUT7_HS4_E, GPIO_RESET);  //REV  
                ParkingBrakeStatus = UNBRAKED;
            } 
            else ParkingBrakeStatus = UNBRAKED;
            break;

        default: 
            ParkingBrakeStatus = UNBRAKED;
            break;
     }
}

void Call_Back_CAN0_Tx_Test(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32)
{
    uint8_t i=0;

    for (i=0; i<8; i++){
        CAN0_Data[i] = DataBuff_pu8[i];
    }
    CanMsgTransmit(CAN_0, CAN0_Data, 8, 0, 0, 0x150);
    return;
}

void Call_Back_CAN1_Tx_Test(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32)
{
    uint8_t i=0;

    for (i=0; i<8; i++){
        CAN1_Data[i] = DataBuff_pu8[i];
    }
//    STL_status = CAN1_Data[0] & 0x01;
    CanMsgTransmit(CAN_1, CAN1_Data, 8, 0, 0, 0x250);
    return;
}

void CAN_Test1(uint8_t CanNum_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32)
{
/*    CanMsgTransmit(CAN_1, mcu_l_i1_buffer, 8, 0, 0, 0x112); //mculefti1
    CanMsgTransmit(CAN_1, mcu_l_i2_buffer, 8, 0, 0, 0x113); //mculefti2
    CanMsgTransmit(CAN_1, mcu_r_i1_buffer, 8, 0, 0, 0x122); //mcurighti1
    CanMsgTransmit(CAN_1, mcu_r_i2_buffer, 8, 0, 0, 0x123); //mcurighti1
    CanMsgTransmit(CAN_1, hmi_buffer, 8, 0, 0, 0x15A);      //hmi
    CanMsgTransmit(CAN_1, test_buffer, 8, 0, 0, 0x300);     //test
*/
/*    test_buffer[0] = IMU.Acceleration[X]/100;
    test_buffer[1] = IMU.Acceleration[Y]/100;
    test_buffer[2] = IMU.Acceleration[Z]/100;
    CanMsgTransmit(CAN_1, test_buffer, 8, 0, 0, 0x300);     //imu

    test_buffer[0] = IMU.AngleOutput[X]/100;
    test_buffer[1] = IMU.AngleOutput[Y]/100;
    test_buffer[2] = IMU.AngleOutput[Z]/100;
    CanMsgTransmit(CAN_1, test_buffer, 8, 0, 0, 0x301);     //imu

    test_buffer[0] = IMU.AngularVelocity[X]/100;
    test_buffer[1] = IMU.AngularVelocity[Y]/100;
    test_buffer[2] = IMU.AngularVelocity[Z]/100;
    CanMsgTransmit(CAN_1, test_buffer, 8, 0, 0, 0x302);     //imu
    
    test_buffer[0] = IMU.MagneticField[X]/100;
    test_buffer[1] = IMU.MagneticField[Y]/100;
    test_buffer[2] = IMU.MagneticField[Z]/100;
    CanMsgTransmit(CAN_1, test_buffer, 8, 0, 0, 0x303);     //imu    
*/
    test_buffer[0] = CAN_RX_FrameTimeout[CAN_FRAME_RX_LEFT_MCU_INFO_1];
	test_buffer[1] = CAN_RX_FrameTimeout[CAN_FRAME_RX_LEFT_MCU_INFO_2];
	test_buffer[2] = CAN_RX_FrameTimeout[CAN_FRAME_RX_RIGHT_MCU_INFO_1];
	test_buffer[3] = CAN_RX_FrameTimeout[CAN_FRAME_RX_RIGHT_MCU_INFO_2];
    test_buffer[7] = Get_MCU_CAN_Status();
    CanMsgTransmit(CAN_1, test_buffer, 8, 0, 0, 0x111);  
}

void CAN_Test0(uint8_t CanNum_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32)
{
        uint8_t i=0;

    for (i=0; i<8; i++){
        CAN0_Data[i] = DataBuff_pu8[i];
    }
    CAN0_Data[0] = ParkingBrakeStatus;
    CanMsgTransmit(CAN_0, CAN0_Data, 8, 0, 0, 0x250);
    return;

 //   CanMsgTransmit(CAN_0, DataBuff_0, 8, 0, 0, 0x100);
//    CanMsgTransmit(CAN_1, DataBuff_1, 8, 0, 0, 0x200);

}

void Call_Back_CAN1_Tx_MCU_L_I1(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
    uint8_t i=0;
    CAN_RX_FrameTimeout[CAN_FRAME_RX_LEFT_MCU_INFO_1]=0;
    MCU_Left.moto_error             =   DataBuff_pu8[0] & 0x01;
    MCU_Left.hall_error             =  (DataBuff_pu8[0] & 0x02 >> 1);
    MCU_Left.throttle_error         =  (DataBuff_pu8[0] & 0x04 >> 2);
    MCU_Left.mcu_error              =  (DataBuff_pu8[0] & 0x08 >> 3);
    MCU_Left.brake_error            =  (DataBuff_pu8[0] & 0x10 >> 4);
    MCU_Left.lamehome_bit           =  (DataBuff_pu8[0] & 0x20 >> 5);
    MCU_Left.lock                   =   DataBuff_pu8[1] & 0x01;
    MCU_Left.brake                  =  (DataBuff_pu8[1] & 0x02 >> 1);
    MCU_Left.cruise                 =  (DataBuff_pu8[1] & 0x04 >> 2);
    MCU_Left.sidebrake              =  (DataBuff_pu8[1] & 0x08 >> 3);
    MCU_Left.prnd                   =  (DataBuff_pu8[1] & 0x30 >> 4);
    MCU_Left.gear                   =  (DataBuff_pu8[1] & 0xC0 >> 6);
    MCU_Left.rpm                    =  DataBuff_pu8[2] | (DataBuff_pu8[3]<<8) ;
    MCU_Left.battery_voltage        =  DataBuff_pu8[4] | (DataBuff_pu8[3]<<5) ;
    MCU_Left.battery_current        =  DataBuff_pu8[6] | (DataBuff_pu8[3]<<7) ;
    for (i=0; i<8; i++) {mcu_l_i1_buffer[i] = DataBuff_pu8[i];}
    CAN_RX_FrameTimeout[CAN_FRAME_RX_LEFT_MCU_INFO_1]=0;
}

void Call_Back_CAN1_Tx_MCU_L_I2(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
    uint8_t i=0;
    CAN_RX_FrameTimeout[CAN_FRAME_RX_LEFT_MCU_INFO_2]=0;
    MCU_Left.mcu_temperature        =   DataBuff_pu8[0];
    MCU_Left.motor_temperature      =   DataBuff_pu8[1];
    MCU_Left.hall_a_status          =   DataBuff_pu8[3] & 0x01;
    MCU_Left.hall_b_status          =  (DataBuff_pu8[3] & 0x02 >> 1);
    MCU_Left.hall_c_status          =  (DataBuff_pu8[3] & 0x04 >> 2);
    MCU_Left.throttle_signal        =   DataBuff_pu8[4];
    MCU_Left.mcu_overcurrent        =   DataBuff_pu8[6] & 0x01;
    MCU_Left.brake                  =  (DataBuff_pu8[6] & 0x02 >> 1);
    MCU_Left.mcu_overvoltage        =  (DataBuff_pu8[6] & 0x04 >> 2);
    MCU_Left.mcu_overtemperature    =  (DataBuff_pu8[6] & 0x08 >> 3);
    MCU_Left.motor_overtemperature  =  (DataBuff_pu8[6] & 0x30 >> 4);
    for (i=0; i<8; i++) {mcu_l_i2_buffer[i] = DataBuff_pu8[i];}    
}
void Call_Back_CAN1_Tx_MCU_R_I1(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
    uint8_t i=0;
    CAN_RX_FrameTimeout[CAN_FRAME_RX_RIGHT_MCU_INFO_1]=0;
	MCU_Right.moto_error             =   DataBuff_pu8[0] & 0x01;
    MCU_Right.hall_error             =  (DataBuff_pu8[0] & 0x02 >> 1);
    MCU_Right.throttle_error         =  (DataBuff_pu8[0] & 0x04 >> 2);
    MCU_Right.mcu_error              =  (DataBuff_pu8[0] & 0x08 >> 3);
    MCU_Right.brake_error            =  (DataBuff_pu8[0] & 0x10 >> 4);
    MCU_Right.lamehome_bit           =  (DataBuff_pu8[0] & 0x20 >> 5);
    MCU_Right.lock                   =   DataBuff_pu8[1] & 0x01;
    MCU_Right.brake                  =  (DataBuff_pu8[1] & 0x02 >> 1);
    MCU_Right.cruise                 =  (DataBuff_pu8[1] & 0x04 >> 2);
    MCU_Right.sidebrake              =  (DataBuff_pu8[1] & 0x08 >> 3);
    MCU_Right.prnd                   =  (DataBuff_pu8[1] & 0x30 >> 4);
    MCU_Right.gear                   =  (DataBuff_pu8[1] & 0xC0 >> 6);
    MCU_Right.rpm                    =  DataBuff_pu8[2] | (DataBuff_pu8[3]<<8) ;
    MCU_Right.battery_voltage        =  DataBuff_pu8[4] | (DataBuff_pu8[3]<<5) ;
    MCU_Right.battery_current        =  DataBuff_pu8[6] | (DataBuff_pu8[3]<<7) ;
    for (i=0; i<8; i++) {mcu_r_i1_buffer[i] = DataBuff_pu8[i];}
}
void Call_Back_CAN1_Tx_MCU_R_I2(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
    uint8_t i=0;
    CAN_RX_FrameTimeout[CAN_FRAME_RX_RIGHT_MCU_INFO_2]=0;
    MCU_Right.mcu_temperature        =   DataBuff_pu8[0];
    MCU_Right.motor_temperature      =   DataBuff_pu8[1];
    MCU_Right.hall_a_status          =   DataBuff_pu8[3] & 0x01;
    MCU_Right.hall_b_status          =  (DataBuff_pu8[3] & 0x02 >> 1);
    MCU_Right.hall_c_status          =  (DataBuff_pu8[3] & 0x04 >> 2);
    MCU_Right.throttle_signal        =   DataBuff_pu8[4];
    MCU_Right.mcu_overcurrent        =   DataBuff_pu8[6] & 0x01;
    MCU_Right.brake                  =  (DataBuff_pu8[6] & 0x02 >> 1);
    MCU_Right.mcu_overvoltage        =  (DataBuff_pu8[6] & 0x04 >> 2);
    MCU_Right.mcu_overtemperature    =  (DataBuff_pu8[6] & 0x08 >> 3);
    MCU_Right.motor_overtemperature  =  (DataBuff_pu8[6] & 0x30 >> 4);
    for (i=0; i<8; i++) {mcu_r_i2_buffer[i] = DataBuff_pu8[i];}
}

void Call_Back_CAN1_Tx_HMI(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
    uint8_t i=0;
    HMI.odometer                = DataBuff_pu8[0] | (DataBuff_pu8[1] << 8) | (DataBuff_pu8[2] << 16);
    HMI.tripmeter               = DataBuff_pu8[3] | (DataBuff_pu8[4] << 8);
    HMI.speed                   = DataBuff_pu8[5];
    HMI.count                   = DataBuff_pu8[6] | (DataBuff_pu8[7] << 8);
    for (i=0; i<8; i++) {hmi_buffer[i] = DataBuff_pu8[i];}
}

void Call_Back_CAN1_Tx_BMS_INF_1(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
    BMS.inf.packvoltage             = DataBuff_pu8[1] | (DataBuff_pu8[0] << 8);
    BMS.inf.packcurrent             = DataBuff_pu8[3] | (DataBuff_pu8[2] << 8);
    BMS.inf.maxdischargecurrent     = DataBuff_pu8[5] | (DataBuff_pu8[4] << 8);
    BMS.inf.maxchargecurrent        = DataBuff_pu8[6];
    BMS.inf.faultlevel              = DataBuff_pu8[7] & 0x03;
    BMS.inf.chargewarninglevel      = (DataBuff_pu8[7] & 0x0C) >> 2;
    BMS.inf.dischargewarninglevel   = (DataBuff_pu8[7] & 0x30) >> 4;
}

void Call_Back_CAN1_Tx_BMS_INF_2(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
    BMS.inf.maxcellvoltage          = DataBuff_pu8[1] | (DataBuff_pu8[0] << 8);
    BMS.inf.mincellvoltage          = DataBuff_pu8[3] | (DataBuff_pu8[2] << 8);
    BMS.inf.maxcellvoltageindex     = DataBuff_pu8[4];
    BMS.inf.mincellvoltageindex     = DataBuff_pu8[5];
    BMS.inf.chargestatus            = DataBuff_pu8[6] & 0x01;
    BMS.inf.dischargestatus         = (DataBuff_pu8[6] & 0x02) >> 1;
    BMS.inf.allowfeedbackcurrent    = (DataBuff_pu8[6] & 0x04) >> 2;
    BMS.inf.chargermosstatus        = DataBuff_pu8[7] & 0x01;
    BMS.inf.dischargemosstatus      = (DataBuff_pu8[7] & 0x02) >> 1;
    BMS.inf.predischargestatus      = (DataBuff_pu8[7] & 0x04) >> 2;
    BMS.inf.chargerblockmosstatus   = (DataBuff_pu8[7] & 0x08) >> 3;
    BMS.inf.dischargeblockmosstatus = (DataBuff_pu8[7] & 0x10) >> 4;
    BMS.inf.cellheatsignal          = (DataBuff_pu8[7] & 0x20) >> 5;
    BMS.inf.acckeysignal            = (DataBuff_pu8[7] & 0x40) >> 6;
    BMS.inf.chargerinsertsignal     = (DataBuff_pu8[7] & 0x80) >> 7;
}

void Call_Back_CAN1_Tx_BMS_INF_3(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
uint8_t bms_gateway[8]={0,0,0,0,0,0,0,0};
    BMS.inf.soc                     = DataBuff_pu8[0];
    BMS.inf.maxcelltemperature      = DataBuff_pu8[1];
    BMS.inf.mincelltemperature      = DataBuff_pu8[2];
    BMS.inf.mostemperature          = DataBuff_pu8[3];
    BMS.inf.remaincapacity          = DataBuff_pu8[5] | (DataBuff_pu8[4] << 8);
    BMS.inf.cyclecounter            = DataBuff_pu8[7] | (DataBuff_pu8[6] << 8);
    bms_gateway[4]                  = BMS.inf.soc;
    //Battery simulation for HMI SOC:
    CanMsgTransmit(CAN_1, bms_gateway, 8, 0, 0, 0x10261051);
}

void Call_Back_CAN1_Tx_BMS_FAILURE(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
    BMS.err.protection              = DataBuff_pu8[0] & 0x01;
    BMS.err.celldrop                = (DataBuff_pu8[0] & 0x02) >> 1;
    BMS.err.imbalance               = (DataBuff_pu8[0] & 0x04) >> 2;
    BMS.err.estimate                = (DataBuff_pu8[0] & 0x08) >> 3;
    BMS.err.record                  = (DataBuff_pu8[0] & 0x10) >> 4;
    BMS.err.rtc                     = (DataBuff_pu8[0] & 0x20) >> 5;
    BMS.err.dischargemosfet         = (DataBuff_pu8[0] & 0x40) >> 6;
    BMS.err.chargemosfet            = (DataBuff_pu8[0] & 0x80) >> 7;
    BMS.err.overcharge              = DataBuff_pu8[1] & 0x01;
    BMS.err.primaryoverdischarge    = (DataBuff_pu8[1] & 0x02) >> 1;
    BMS.err.secondaryoverdischarge  = (DataBuff_pu8[1] & 0x04) >> 2;
    BMS.err.primaryovercurrent      = (DataBuff_pu8[1] & 0x08) >> 3;
    BMS.err.secondaryovercurrent    = (DataBuff_pu8[1] & 0x10) >> 4;
    BMS.err.overchargecurrent       = (DataBuff_pu8[1] & 0x20) >> 5;
    BMS.err.prestartfail            = (DataBuff_pu8[1] & 0x40) >> 6;
    BMS.err.prechargeovertime       = (DataBuff_pu8[1] & 0x80) >> 7;
    BMS.err.mostempsensor           = DataBuff_pu8[2] & 0x01;
    BMS.err.celltempsensor          = (DataBuff_pu8[2] & 0x02) >> 1;
    BMS.err.overdischargertemp      = (DataBuff_pu8[2] & 0x04) >> 2;
    BMS.err.overchargetemp          = (DataBuff_pu8[2] & 0x08) >> 3;
    BMS.err.underdischargetemp      = (DataBuff_pu8[2] & 0x10) >> 4;
    BMS.err.underchargetemp         = (DataBuff_pu8[2] & 0x20) >> 5;
    BMS.err.overtempdischmos        = (DataBuff_pu8[2] & 0x40) >> 6;
    BMS.err.overtempchargemos       = (DataBuff_pu8[2] & 0x80) >> 7;

    BMS.err.overtempsprestart       = DataBuff_pu8[3] & 0x01;
    BMS.err.rom                     = (DataBuff_pu8[3] & 0x02) >> 1;
    BMS.err.dischargefuseburned     = (DataBuff_pu8[3] & 0x04) >> 2;
    BMS.err.chargefuseburned        = (DataBuff_pu8[3] & 0x08) >> 3;
    BMS.err.thirdovercurrent        = (DataBuff_pu8[3] & 0x10) >> 4;
    BMS.err.forthovercurrent        = (DataBuff_pu8[3] & 0x20) >> 5;
    BMS.err.config                  = (DataBuff_pu8[3] & 0x40) >> 6;
//    BMS.err.                        = (DataBuff_pu8[3] & 0x80) >> 7; //Reserved

    BMS.err.protection              = DataBuff_pu8[4] & 0x01;
    BMS.err.celldrop                = (DataBuff_pu8[4] & 0x02) >> 1;
    BMS.err.imbalance               = (DataBuff_pu8[4] & 0x04) >> 2;
    BMS.err.estimate                = (DataBuff_pu8[4] & 0x08) >> 3;
    BMS.err.record                  = (DataBuff_pu8[4] & 0x10) >> 4;
    BMS.err.rtc                     = (DataBuff_pu8[4] & 0x20) >> 5;
//    BMS.err.                        = (DataBuff_pu8[4] & 0x40) >> 6; //Reserved
//    BMS.err.                        = (DataBuff_pu8[4] & 0x80) >> 7; //Reserved

    BMS.err.overcharge              = DataBuff_pu8[5] & 0x01;
    BMS.err.primaryoverdischarge    = (DataBuff_pu8[5] & 0x02) >> 1;
//    BMS.err.                        = (DataBuff_pu8[5] & 0x04) >> 2; //Reserved
    BMS.err.primaryovercurrent      = (DataBuff_pu8[5] & 0x08) >> 3;
//    BMS.err.                        = (DataBuff_pu8[5] & 0x10) >> 4; //Reserved
    BMS.err.overchargecurrent       = (DataBuff_pu8[5] & 0x20) >> 5;
//    BMS.err.                        = (DataBuff_pu8[5] & 0x40) >> 6; //Reserved
    BMS.err.prechargeovertime       = (DataBuff_pu8[5] & 0x80) >> 7; 

    BMS.err.mostempsensor           = DataBuff_pu8[6] & 0x01;
    BMS.err.celltempsensor          = (DataBuff_pu8[6] & 0x02) >> 1;
    BMS.err.overdischargertemp      = (DataBuff_pu8[6] & 0x04) >> 2;
    BMS.err.overchargetemp          = (DataBuff_pu8[6] & 0x08) >> 3;
    BMS.err.underdischargetemp      = (DataBuff_pu8[6] & 0x10) >> 4;
    BMS.err.underchargetemp         = (DataBuff_pu8[6] & 0x20) >> 5;
    BMS.err.overtempdischmos        = (DataBuff_pu8[6] & 0x40) >> 6;
    BMS.err.overtempchargemos       = (DataBuff_pu8[6] & 0x80) >> 7;

    BMS.warn.overtempsprestart      = DataBuff_pu8[6] & 0x01;
}

void Call_Back_CAN_HWT901BCAN(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
    switch(DataBuff_pu8[1]){
        case 0x51: // Acceleration ((AxH<<8)|AxL)/32768*16g
            IMU.Acceleration[X] = ((DataBuff_pu8[3]<<8)|DataBuff_pu8[2])/32768*16; //*9.8m/s2 measured in G
            IMU.Acceleration[Y] = ((DataBuff_pu8[5]<<8)|DataBuff_pu8[4])/32768*16; //*9.8m/s2 measured in G
            IMU.Acceleration[Z] = ((DataBuff_pu8[7]<<8)|DataBuff_pu8[6])/32768*16; //*9.8m/s2 measured in G
            CanMsgTransmit(CAN_1, DataBuff_pu8, 8, 0, 0, 0x351);     //imu
        break;

        case 0x52: // Angular Velocity Angular velocity X=((WxH<<8)|WxL)/32768*2000°/s
            IMU.AngularVelocity[X]= ((DataBuff_pu8[3]<<8)|DataBuff_pu8[2])/32768*2000; //°/s
            IMU.AngularVelocity[Y]= ((DataBuff_pu8[5]<<8)|DataBuff_pu8[4])/32768*2000; //°/s
            IMU.AngularVelocity[Z]= ((DataBuff_pu8[7]<<8)|DataBuff_pu8[6])/32768*2000; //°/s
            CanMsgTransmit(CAN_1, DataBuff_pu8, 8, 0, 0, 0x352);     //imu
        break;

        case 0x53: // Angle
            IMU.AngleOutput[X]= ((DataBuff_pu8[3]<<8)|DataBuff_pu8[2])/32768*180; //°
            IMU.AngleOutput[Y]= ((DataBuff_pu8[5]<<8)|DataBuff_pu8[4])/32768*180; //°
            IMU.AngleOutput[Z]= ((DataBuff_pu8[7]<<8)|DataBuff_pu8[6])/32768*180; //°
            CanMsgTransmit(CAN_1, DataBuff_pu8, 8, 0, 0, 0x353);     //imu
        break;

        case 0x54: // Magnetic Field
            IMU.MagneticField[X]= ((DataBuff_pu8[3]<<8)|DataBuff_pu8[2]);
            IMU.MagneticField[Y]= ((DataBuff_pu8[5]<<8)|DataBuff_pu8[4]);
            IMU.MagneticField[Z]= ((DataBuff_pu8[7]<<8)|DataBuff_pu8[6]);
            CanMsgTransmit(CAN_1, DataBuff_pu8, 8, 0, 0, 0x354);     //imu
        break;        
    }
}

uint8_t Get_MCU_CAN_Status(void){
    if ((CAN_RX_FrameTimeout[CAN_FRAME_RX_LEFT_MCU_INFO_1] >= CAN_TIMEOUT_FAILURE) &&
	    (CAN_RX_FrameTimeout[CAN_FRAME_RX_LEFT_MCU_INFO_2] >= CAN_TIMEOUT_FAILURE) &&
	    (CAN_RX_FrameTimeout[CAN_FRAME_RX_RIGHT_MCU_INFO_1] >= CAN_TIMEOUT_FAILURE) &&
	    (CAN_RX_FrameTimeout[CAN_FRAME_RX_RIGHT_MCU_INFO_2] >= CAN_TIMEOUT_FAILURE)){
		    return CAN_ERROR;
	}
	else{
		    return CAN_OK;
	}
}

uint8_t Get_BMS_Global_CAN_Status(void){
    if ((CAN_RX_FrameTimeout[CAN_FRAME_RX_BMS_BASIC_INF_1] >= CAN_TIMEOUT_FAILURE) &&
	    (CAN_RX_FrameTimeout[CAN_FRAME_RX_BMS_BASIC_INF_2] >= CAN_TIMEOUT_FAILURE) &&
	    (CAN_RX_FrameTimeout[CAN_FRAME_RX_BMS_FAILURE_STATE] >= CAN_TIMEOUT_FAILURE) &&
	    (CAN_RX_FrameTimeout[CAN_FRAME_RX_BMS_BASIC_INF_3] >= CAN_TIMEOUT_FAILURE)){
		    return CAN_ERROR;
	}
	else{
		    return CAN_OK;
	}    
}

uint8_t Get_Throttle_Status(void){
    if (MCU_Left.throttle_error || MCU_Right.throttle_error)    return CAN_ERROR;
    else                                                        return CAN_OK;
}

uint8_t Get_MCU_CoolantTempSensor(void){
//     if ((MCU_Left.mcu_temperature>250)||(MCU_Right.mcu_temperature>250)||
//         (MCU_Left.motor_overtemperature)||(MCU_Right.motor_overtemperature))
}

void CAN_Frames_Timeout_Check(void){
    uint8_t FrameIndex=0;
    for (FrameIndex=0;FrameIndex<NUM_CAN_RX_FRAMES;FrameIndex++){
        CAN_RX_FrameTimeout[FrameIndex]++;
        if (CAN_RX_FrameTimeout[FrameIndex]>=CAN_TIMEOUT_FAILURE) CAN_RX_FrameTimeout[FrameIndex]=CAN_TIMEOUT_FAILURE;
    }
}