/*
 * VCU_OBDII.c
 *
 *  Created on: 17 sept. 2023
 *      Author: Portatil
 */

#include "OBDII.h"
#include "BSC_Code.h"

#include"pal_can_conf.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

OBDFrame_struct OBDFrame;

OBDStruct OBD;
//VCUStruct VCU;
uint8_t rx_buffer[8];

extern uint16_t valueADC0_THROTTLE;
uint8_t OBD_FlashedFaults[90];
uint8_t OBD_FreezeFrame[20];
uint8_t OBDFlashStore = FALSE;
uint8_t OBDFirstCheckPerformed=0;
CurrentFreezeFrameStruct FreezeFrameCurrent;
extern st_mcu_info MCU_Left;
extern st_mcu_info MCU_Right;
extern st_hmi_info HMI;
extern st_bms BMS;
extern st_vcu_info VCU;

#define MSG_BUF_SIZE  4

void OBDII_Task (void){
    uint8_t i;

	strcpy(VCU.vin,"BISCUTER_VIN_1234");
	strcpy(VCU.cvn, "CALV");
	strcpy(VCU.calid, "CALI0000202410000");

	//	if (OBDFirstCheckPerformed){
		switch(OBDFrame.Request){
			case Service_01:
				switch(OBDFrame.PIDRequest){
					case 0x00:			//Supported PID, 00 (fixed value)
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x00;
						rx_buffer[3] = 0x48;
						rx_buffer[4] = 0x18;
						rx_buffer[5] = 0x80;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x51;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						break;
					case 0x20:			//Supported PID_20 (fixed value)
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x20;
						rx_buffer[3] = 0x80;
						rx_buffer[4] = 0x01;
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x01;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						break;
					case 0x40:			//Supported PID_40 (fixed value)
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x40;
						rx_buffer[3] = 0x00;
						rx_buffer[4] = 0x08;
						rx_buffer[5] = 0x80;
						rx_buffer[6] = 0x01;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						break;
					case 0x60:			//supported PID_60 (valor fijo)
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x60;
						rx_buffer[3] = 0x02;
						rx_buffer[4] = 0x00;
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						break;
					case _MIL_DTC:

						//Check for active DTCs.
						GetCurrentDTCs(MP_OBDDefinedErrorCount,&OBD.DTCArray[0], &OBD.NActiveDTC);

						//OBD.MIL=1;
						//Bit7 : MIL, bits 6 to 0: number of active
						//OBD.LiveDTCs = (OBD.MIL<<7)+OBD.NActiveDTC;
						//			OBD.LiveDTCs=0x00;

						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x01;
						rx_buffer[3] = (OBD.MIL<<7)+OBD.NActiveDTC;//OBD.LiveDTCs;
						rx_buffer[4] = 0x00;
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						break;
					case _FREEZ_DTC:
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x02;
						rx_buffer[3] = 0x0C;//OBD.LiveDTCs;
						rx_buffer[4] = 0x00;
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);

						break;
					case _ENGINE_LOAD:
						break;
					case _ENGINE_TEMP:
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x05;
                        if (MCU_Left.motor_temperature > MCU_Right.motor_temperature)   rx_buffer[3] = MCU_Left.motor_temperature;
                        else                                                            rx_buffer[3] = MCU_Right.motor_temperature;
						rx_buffer[4] = 0x00;
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						break;
					case _ENGINE_RPM:
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x0C;
                        rx_buffer[3] = ((MCU_Left.rpm * 4) & 0xFF00)>>8;
						rx_buffer[4] = (MCU_Left.rpm * 4) & 0x00FF;
						rx_buffer[5] = 0x55;
						rx_buffer[6] = 0x55;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						break;
					case _V_SPEED:
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x0D;
						rx_buffer[3] = HMI.speed;
						rx_buffer[4] = 0x00;
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						break;
					case _THROTTLE:
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x11;
						rx_buffer[3] = MCU_Left.throttle_signal;
						rx_buffer[4] = 0x00;
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						break;
					case _MIL_TRAVELED:
/*TODO*/
/*						SecureFlashRead(MIL_Traveled);
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x21;
						if (OBD.MIL){
							rx_buffer[3] = (*(uint32_t*)MIL_Traveled.dataFLASH & 0xFF00)>>8;
							rx_buffer[4] = *(uint32_t*)MIL_Traveled.dataFLASH & 0x00FF;
						}
						else{
							rx_buffer[3] = 0;
							rx_buffer[4] = 0;

						}
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
*/						
                        rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x21;
						if (OBD.MIL){
							rx_buffer[3] = 0xFF;    //kms mil simulation
							rx_buffer[4] = 0x01;    //kms mil simulation
						}
						else{
							rx_buffer[3] = 0;
							rx_buffer[4] = 0;

						}
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);						break;
					case _MIL_TIME:
						break;
					case _FUEL_TYPE:
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x41;
						rx_buffer[2] = 0x51;
						rx_buffer[3] = 8;	//BATTERY/ELECTRIC
						rx_buffer[4] = 0x00;
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						break;
					case _ENGINE_TEMP2:
						break;
					}
					break; 	//case Service_01

				case Service_02: //Freeze Frame
/*TODO*/
/*					if (FreezeFrameCurrent.Active_FreezeFrame){
						switch(OBDFrame.PIDRequest){
							case 0x00:
								rx_buffer[0] = 0x06;
								rx_buffer[1] = 0x42;
								rx_buffer[2] = 0x00;
								rx_buffer[3] = 0x00;
								rx_buffer[4] = 0x48;//01001000
								rx_buffer[5] = 0x18;//00011000
								rx_buffer[6] = 0x00;//00000000
								rx_buffer[7] = 0x01;//00000000
                                CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
								break;
							case 0x20:
								rx_buffer[0] = 0x06;
								rx_buffer[1] = 0x42;
								rx_buffer[2] = 0x20;
								rx_buffer[3] = 0x00;
								rx_buffer[4] = 0x80;
								rx_buffer[5] = 0x00;
								rx_buffer[6] = 0x00;
								rx_buffer[7] = 0x00;
                                CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
								break;
							case 0x02: //DTC that caused required freeze frame data storage
								rx_buffer[0]   = 0x05;
								rx_buffer[1] 	= 0x42;
								rx_buffer[2] 	= 0x02;
								rx_buffer[3] 	= 0x00;
								if (FreezeFrameCurrent.Active_FreezeFrame){
									rx_buffer[4] 	= (FreezeFrameCurrent.DTC_Code>>8) & 0xFF;
									rx_buffer[5] 	= FreezeFrameCurrent.DTC_Code & 0xFF;
								}
								else{
									rx_buffer[4] 	= 0x00;
									rx_buffer[5] 	= 0x00;
								}
								rx_buffer[6] 	= 0x00;
								rx_buffer[7] 	= 0x00;
								CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
								break;
							case 0x05: //Engine Coolant Temperature
								rx_buffer[0]   = 0x04;
								rx_buffer[1] 	= 0x42;
								rx_buffer[2] 	= 0x05;
								rx_buffer[3] 	= 0x00;
								if (FreezeFrameCurrent.Active_FreezeFrame){
									rx_buffer[4] 	= FreezeFrameCurrent.EngineTemperature;
								}
								else{
									rx_buffer[4] 	= 0x00;
								}
								rx_buffer[5] 	= 0x00;
								rx_buffer[6] 	= 0x00;
								rx_buffer[7] 	= 0x00;
		                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
								break;
							case 0x0C: //Engine RPM
								rx_buffer[0]   = 0x05;
								rx_buffer[1] 	= 0x42;
								rx_buffer[2] 	= 0x0C;
								rx_buffer[3] 	= 0x00;
								if (FreezeFrameCurrent.Active_FreezeFrame){
									rx_buffer[4] 	= ((FreezeFrameCurrent.EngineRPM*4) & 0xFF00)>>8;
									rx_buffer[5] 	= (FreezeFrameCurrent.EngineRPM*4) & 0x00FF;
								}
								else{
									rx_buffer[4] 	= 0x00;
									rx_buffer[5] 	= 0x00;
								}
								rx_buffer[6] 	= 0x00;
								rx_buffer[7] 	= 0x00;
								CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
								break;
							case 0x0D: //Vehicle Speed
								rx_buffer[0]   = 0x04;
								rx_buffer[1] 	= 0x42;
								rx_buffer[2] 	= 0x0D;
								rx_buffer[3] 	= 0x00;
								if (FreezeFrameCurrent.Active_FreezeFrame){
									rx_buffer[4] 	= FreezeFrameCurrent.VehicleSpeed;
								}
								else{
									rx_buffer[4] 	= 0x00;
								}
								rx_buffer[5] 	= 0x00;
								rx_buffer[6] 	= 0x00;
								rx_buffer[7] 	= 0x00;
                                CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
								break;
							case 0x11: //Absolute Throttle Position
								rx_buffer[0]   = 0x04;
								rx_buffer[1] 	= 0x42;
								rx_buffer[2] 	= 0x11;
								rx_buffer[3] 	= 0x00;
								if (FreezeFrameCurrent.Active_FreezeFrame){
									rx_buffer[4] 	= FreezeFrameCurrent.ThrottlePosition*255/100;
								}
								else{
									rx_buffer[4] 	= 0x00;
								}
								rx_buffer[5] 	= 0x00;
								rx_buffer[6] 	= 0x00;
								rx_buffer[7] 	= 0x00;
                                CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
								break;
							case 0x21: //MIL Traveled
								if(VCU.INFO.Odometer > FreezeFrameCurrent.MILDistanceWError){
									FF_MIL_Traveled = VCU.INFO.Odometer - FreezeFrameCurrent.MILDistanceWError;
									if (FF_MIL_Traveled > 65535) FF_MIL_Traveled = 0xFFFF;
								}
								else FF_MIL_Traveled = 0;

								rx_buffer[0]   = 0x04;
								rx_buffer[1] 	= 0x42;
								rx_buffer[2] 	= 0x21;
								rx_buffer[3] 	= 0x00;
								if (FreezeFrameCurrent.Active_FreezeFrame){
									rx_buffer[4] 	= (FF_MIL_Traveled & 0x0000FF00)>>8;
									rx_buffer[5] 	= (FF_MIL_Traveled & 0x000000FF);
									rx_buffer[6] 	= 00;//(FF_MIL_Traveled & 0x00FF0000)>>16;
									rx_buffer[7] 	= 00;//(FF_MIL_Traveled & 0xFF000000)>>24;
								}
								else{
									rx_buffer[4] 	= 0x00;
									rx_buffer[5] 	= 0x00;
									rx_buffer[6] 	= 0x00;
									rx_buffer[7] 	= 0x00;
								}
								CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
								break;
						}
					}
*/				break;	//case Service_02

				case Service_03:	//Request emission-related diagnostic trouble codes (DTCs)
					if(OBD.NActiveDTC<=2){
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x43;
						rx_buffer[2] = OBD.NActiveDTC;
						rx_buffer[3] = (OBD.DTCArray[0] & 0xFF00)>>8;
						rx_buffer[4] = OBD.DTCArray[0] & 0x00FF;
						if (OBD.DTCArray[1]==0x0000){
							rx_buffer[5] = 0x55;
							rx_buffer[6] = 0x55;
						}
						else{
							rx_buffer[5] = (OBD.DTCArray[1] & 0xFF00)>>8;
							rx_buffer[6] = OBD.DTCArray[1] & 0x00FF;
						}
						rx_buffer[7] = 0x55;
                        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						}
					else{
						if (!OBDFrame.ConsecutiveFrames){
							rx_buffer[0] = 0x10;
							rx_buffer[1] = ((OBD.NActiveDTC*2)+2);
							rx_buffer[2] = 0x43;
							rx_buffer[3] = OBD.NActiveDTC;
							rx_buffer[4] = (OBD.DTCArray[0] & 0xFF00)>>8;
							rx_buffer[5] = OBD.DTCArray[0] & 0x00FF;
							rx_buffer[6] = (OBD.DTCArray[1] & 0xFF00)>>8;
							rx_buffer[7] = OBD.DTCArray[1] & 0x00FF;
							CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
							}
						else{
							float bytestosend = OBD.NActiveDTC*2 - 4;
							uint8_t dtc=2;
							float framestosend = bytestosend/7;
							framestosend = ceil(framestosend);
							for (i=0;i<framestosend;i++)
							{
								if (i%2==0){
									rx_buffer[0] = (0x21+i);
									if (OBD.DTCArray[dtc]==0x0000){
										rx_buffer[1] = 0x55;
										rx_buffer[2] = 0x55;
									}
									else{
										rx_buffer[1] = (OBD.DTCArray[dtc] & 0xFF00)>>8;
										rx_buffer[2] = OBD.DTCArray[dtc] & 0x00FF;
									}
									dtc++;
									if (OBD.DTCArray[dtc]==0x0000){
										rx_buffer[3] = 0x55;
										rx_buffer[4] = 0x55;
									}
									else{
										rx_buffer[3] = (OBD.DTCArray[dtc] & 0xFF00)>>8;
										rx_buffer[4] = OBD.DTCArray[dtc] & 0x00FF;
									}
									dtc++;
									if (OBD.DTCArray[dtc]==0x0000){
										rx_buffer[5] = 0x55;
										rx_buffer[6] = 0x55;
									}
									else{
										rx_buffer[5] = (OBD.DTCArray[dtc] & 0xFF00)>>8;
										rx_buffer[6] = OBD.DTCArray[dtc] & 0x00FF;
									}
									dtc++;
									if (OBD.DTCArray[dtc]==0x0000){
										rx_buffer[7] = 0x55;
									}
									else{
										rx_buffer[7] = (OBD.DTCArray[dtc] & 0xFF00)>>8;
									}
							        CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
								}
								else{
									rx_buffer[0] = (0x21+i);
									if (OBD.DTCArray[dtc]==0x0000){
										rx_buffer[1] = 0x55;
									}
									else{
										rx_buffer[1] = OBD.DTCArray[dtc] & 0x00FF;
									}
									dtc++;
									if (OBD.DTCArray[dtc]==0x0000){
										rx_buffer[2] = 0x55;
										rx_buffer[3] = 0x55;
									}
									else{
										rx_buffer[2] = (OBD.DTCArray[dtc] & 0xFF00)>>8;
										rx_buffer[3] = OBD.DTCArray[dtc] & 0x00FF;
									}
									dtc++;
									if (OBD.DTCArray[dtc]==0x0000){
										rx_buffer[4] = 0x55;
										rx_buffer[5] = 0x55;
									}
									else{
										rx_buffer[4] = (OBD.DTCArray[dtc] & 0xFF00)>>8;
										rx_buffer[5] = OBD.DTCArray[dtc] & 0x00FF;
									}
									dtc++;
									if (OBD.DTCArray[dtc]==0x0000){
										rx_buffer[6] = 0x55;
										rx_buffer[7] = 0x55;
									}
									else{
										rx_buffer[6] = (OBD.DTCArray[dtc] & 0xFF00)>>8;
										rx_buffer[7] = OBD.DTCArray[dtc] & 0x00FF;
									}
									dtc++;
									CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
									}
							}
						}//switch(OBD.Service3Case)
					}
					break;//case Service_03

				case Service_04:
					rx_buffer[0] = 0x44;
					rx_buffer[1] = 0x00;
					rx_buffer[2] = 0x00;
					rx_buffer[3] = 0x00;
					rx_buffer[4] = 0x00;
					rx_buffer[5] = 0x00;
					rx_buffer[6] = 0x00;
					rx_buffer[7] = 0x00;
					CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);

					//Erase DTCs
					for(i=0;i<MP_OBDDefinedErrorCount;i++){
							OBD.OBDVector[i].ErrorFlag=FALSE;
							OBD.OBDVector[i].ActiveDTC=FALSE;
							OBD.OBDVector[i].ErrorThisCycle=FALSE;
//							OBD.OBDVector[i].Freeze.MILDistanceWError = 0x00;
//							OBD.OBDVector[i].Freeze.EngineTemperature = 0x00;
//							OBD.OBDVector[i].Freeze.EngineRPM = 0x00;
//							OBD.OBDVector[i].Freeze.ThrottlePosition = 0x00;
//							OBD.OBDVector[i].Freeze.VehicleSpeed = 0x00;
//							OBD.OBDVector[i].Freeze.PowerONCyclesWError = 0; //first time with this error, reset counter
//							OBD.OBDVector[i].Freeze.PowerONCyclesWOError = 0;
//							OBD.OBDVector[i].Freeze.PowerONCyclesWOError = 0;
					}
					OBD.NActiveDTC = 0;
					OBDFlashStore = TRUE;
					break;//case Service_04

				case Service_09:
					if(OBDFrame.InfoType==0){
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x49;
						rx_buffer[2] = 0x00;
						rx_buffer[3] = 0x54;//0xFC;
						rx_buffer[4] = 0x00;//0x20;
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x00;//0x55;
						CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
					}
					else if(OBDFrame.InfoType==1){
						rx_buffer[0] = 0x06;
						rx_buffer[1] = 0x49;
						rx_buffer[2] = 0x01;
						rx_buffer[3] = 0x05;
						rx_buffer[4] = 0x00;
						rx_buffer[5] = 0x00;
						rx_buffer[6] = 0x00;
						rx_buffer[7] = 0x55;
						CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
					}
					else if(OBDFrame.InfoType==_VIN){
						if (!OBDFrame.ConsecutiveFrames){
							rx_buffer[0] = 0x10;
							rx_buffer[1] = 0x14;
							rx_buffer[2] = 0x49;
							rx_buffer[3] = 0x02;
							rx_buffer[4] = 0x03;
							rx_buffer[5] = VCU.vin[0];
							rx_buffer[6] = VCU.vin[1];
							rx_buffer[7] = VCU.vin[2];
							CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						}
						else{
							uint8_t dts=3;
                            uint8_t fts=0;
							for (fts=0; fts<2; fts++){
								rx_buffer[0] = 0x21+fts; //0x21+fts;
								rx_buffer[1] = VCU.vin[dts];
								dts++;
								rx_buffer[2] = VCU.vin[dts];
								dts++;
								rx_buffer[3] = VCU.vin[dts];
								dts++;
								rx_buffer[4] = VCU.vin[dts];
								dts++;
								rx_buffer[5] = VCU.vin[dts];
								dts++;
								rx_buffer[6] = VCU.vin[dts];
								dts++;
								rx_buffer[7] = VCU.vin[dts];
								dts++;
								CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
							}
						}
					}
					else if(OBDFrame.InfoType==_CAL){
						if (!OBDFrame.ConsecutiveFrames){
							rx_buffer[0] = 0x10;
							rx_buffer[1] = 0x13;
							rx_buffer[2] = 0x49;
							rx_buffer[3] = 0x04;
							rx_buffer[4] = 0x05;
							rx_buffer[5] = VCU.calid[0];
							rx_buffer[6] = VCU.calid[1];
							rx_buffer[7] = VCU.calid[2];
							CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						}
						else{
							uint8_t dts=3;
                            uint8_t fts=0;
							for (fts=0; fts<2; fts++){
								rx_buffer[0] = 0x21+fts;
								rx_buffer[1] = VCU.calid[dts];
								dts++;
								rx_buffer[2] = VCU.calid[dts];
								dts++;
								rx_buffer[3] = VCU.calid[dts];
								dts++;
								rx_buffer[4] = VCU.calid[dts];
								dts++;
								rx_buffer[5] = VCU.calid[dts];
								dts++;
								rx_buffer[6] = VCU.calid[dts];
								dts++;
								rx_buffer[7] = VCU.calid[dts];
								dts++;
								CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
							}
						}
					}
					else if(OBDFrame.InfoType==_CVN){
						if (!OBDFrame.ConsecutiveFrames){
							rx_buffer[0] = 0x10;
							rx_buffer[1] = 0x07;
							rx_buffer[2] = 0x49;
							rx_buffer[3] = 0x06;
							rx_buffer[4] = 0x01;
							rx_buffer[5] = VCU.cvn[0];
							rx_buffer[6] = VCU.cvn[1];
							rx_buffer[7] = VCU.cvn[2];
							CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						}
						else{
							rx_buffer[0] = 0x21;
							rx_buffer[1] = VCU.cvn[3];
							rx_buffer[2] = 0x55;
							rx_buffer[3] = 0x55;
							rx_buffer[4] = 0x55;
							rx_buffer[5] = 0x55;
							rx_buffer[6] = 0x55;
							rx_buffer[7] = 0x55;
							CanMsgTransmit(CAN_1, rx_buffer, 8, 0, 0, CAN_MSG_ID_OBDII_PID_REPLY);
						}
					}
					break;//case Service_09
		}//switch(OBDFrame.Request)
	//}
}

void GetCurrentDTCs(uint8_t NDTCS, uint16_t *ACTIVE_DTC_ARRAY, uint8_t *N_ACTIVE_DTC){

	uint8_t COUNT, COUNT1;

	//TEST =   NDTCS;

	*N_ACTIVE_DTC=0;

	for(COUNT=0;COUNT<NDTCS;COUNT++){

		if(OBD.OBDVector[COUNT].ActiveDTC)
		{
			for(COUNT1=0;COUNT1<*N_ACTIVE_DTC;COUNT1++)
			{
				if (ACTIVE_DTC_ARRAY[COUNT1]==OBD.OBDVector[COUNT].DTC_Code) break;
			}
			if (COUNT1==*N_ACTIVE_DTC)
			{
				ACTIVE_DTC_ARRAY[*N_ACTIVE_DTC]=OBD.OBDVector[COUNT].DTC_Code;
				(*N_ACTIVE_DTC)++;
			}
		}
	}

	for (COUNT=(*N_ACTIVE_DTC);COUNT<NDTCS;COUNT++){
		ACTIVE_DTC_ARRAY[COUNT]=0;
	}

}//GetCurrentDTCs

/****************************************************************************************/
/****************************************************************************************/

void OBDLoad(void){

	uint8_t Index=0;
    
    uint8_t i,j;

	for(Index=0;Index<MP_OBDDefinedErrorCount;Index++){
		OBD.OBDVector[Index].ErrorFlag=FALSE;
		OBD.OBDVector[Index].ErrorThisCycle=FALSE;
	}

	//https://piembsystech.com/diagnostic-trouble-codes-dtc-a-guide-for-automotive-professionals/?utm_content=cmp-true
	/****************************************OBD DTC CODE***********************************/
	//	DTC BYTE HIGH:
	//		Bits 0..3:
	//				1   - Fuel and Air Metering
	//				2   - Fuel and Air Metering (Injector Circuit Malfunctions Only)
	//				3   - Ignition System or Misfire
	//				4   - Auxiliary Emissions Control
	//				5   - Vehicle Speed Control and Idle Control System
	//				6   - Computer and Auxiliary Outputs.
	//				7-9 - Transmission System
	//				A-C - Hybrid Propulsion
	//				D-F - ISO/SAE Reserved
	//		Bits 4..5:
	//				0 - Generic (SAE)
	//				1 - Manufacturer Specific
	//		Bits 6..7:
	//				0 - P (Power Train)
	//				1 - C (Chassis)
	//				2 - B (Body)
	//				3 - U (Universal Network)
	//
	//	DTC BYTE LOW:
	//		Bits 0..7: Specific Fault Index (0x00 - 0x99)
	//
	//
	/**********************************************************************************/

	OBD.OBDVector[0].DTC_Code=0xC029; //U0029 11 00 0000 0010 1001 -> hex C029 Vehicle Communication A Bus Performance
	OBD.OBDVector[1].DTC_Code=0xC110; //U0110 11 00 0001 0001 0000 -> hex C110 Lost Communication With Drive Motor Control Module
	OBD.OBDVector[2].DTC_Code=0xC111; //U0111 11 00 0001 0001 0001 -> hex C111 Lost Communication With Battery Energy Control Module "A"
	OBD.OBDVector[3].DTC_Code=0xC112; //U0112 11 00 0001 0001 0020 -> hex C112 Lost Communication With Battery Energy Control Module "B"
	OBD.OBDVector[4].DTC_Code=0x0120; //P0120 00 00 0001 0010 0000 -> hex 0120 Throttle Position (TP) System Performance
	OBD.OBDVector[5].DTC_Code=0x1258; //P1258 00 01 0010 0101 1000 -> hex 1258 Engine Coolant Overtemperature - above 268°F - Protection Mode Active
	OBD.OBDVector[6].DTC_Code=0x0606; //P0606 00 00 0110 0000 0110 -> hex 0606 Control Module Internal Performance
	OBD.OBDVector[7].DTC_Code=0x1122; //P1122 00 01 0001 0010 0010 -> hex 1122 Battery Energy Control Module "A" Mosfets
	OBD.OBDVector[8].DTC_Code=0x1123; //P1123 00 01 0001 0010 0011 -> hex 1123 Battery Energy Control Module "B" Mosfets


//	FLASH_ReadnBytes(FLASH_ADDRESS_ODB_FAULTS, 81, &OBD_FlashedFaults);
	OBD.NActiveDTC = OBD_FlashedFaults[0];
	if (OBD.NActiveDTC > 0) OBD.MIL = TRUE;
	else					OBD.MIL = FALSE;

	for (i=0; i<OBD.NActiveDTC ; i++){
		OBD.DTCArray[i] = (OBD_FlashedFaults[4+20*i]<<8) | OBD_FlashedFaults[5+20*i];
		for (j=0; j<9 ; j++){
			if (OBD.DTCArray[i]==OBD.OBDVector[j].DTC_Code){
				OBD.OBDVector[j].ActiveDTC = TRUE;
				OBD.OBDVector[j].Freeze.EngineTemperature = OBD_FlashedFaults[6+20*i];
				OBD.OBDVector[i].Freeze.VehicleSpeed = OBD_FlashedFaults[7+20*i];
				OBD.OBDVector[j].Freeze.MILDistanceWError = (OBD_FlashedFaults[11+20*i]<<24) | (OBD_FlashedFaults[10+20*i]<<16) | (OBD_FlashedFaults[9+20*i]<<8) | OBD_FlashedFaults[8+20*i];
				OBD.OBDVector[j].Freeze.PowerONCyclesWError = OBD_FlashedFaults[12+20*i];
				OBD.OBDVector[j].Freeze.PowerONCyclesWOError = OBD_FlashedFaults[13+20*i]+1;//Increase the number of power on cycles with error.
				OBD.OBDVector[i].Freeze.EngineRPM =(OBD_FlashedFaults[14+20*i]<<8) | OBD_FlashedFaults[15+20*i];
				OBD.OBDVector[i].Freeze.ThrottlePosition =  OBD_FlashedFaults[16+20*i];;
			}
		}
	}


	//Check Freeze Frame.

/*	FLASH_ReadnBytes(FLASH_ADDRESS_ODB_FREEZE_FRAME, 20, &OBD_FreezeFrame);

	//Guardem en flash les darreres dades de freeze frame
	FreezeFrameCurrent.DTC_Code = (OBD_FreezeFrame[0]<<8) | OBD_FreezeFrame[1];
	FreezeFrameCurrent.EngineRPM = 	(OBD_FreezeFrame[2]<<8) | OBD_FreezeFrame[3];
	FreezeFrameCurrent.MILDistanceWError = OBD_FreezeFrame[4] | (OBD_FreezeFrame[5]<<8) | (OBD_FreezeFrame[6]<<16) | (OBD_FreezeFrame[7]<<24);
	FreezeFrameCurrent.EngineTemperature = OBD_FreezeFrame[8];
	FreezeFrameCurrent.ThrottlePosition =  OBD_FreezeFrame[9];
	FreezeFrameCurrent.VehicleSpeed = OBD_FreezeFrame[10];
	FreezeFrameCurrent.PowerONCyclesWOError = OBD_FreezeFrame[11];
	FreezeFrameCurrent.Active_DTC = OBD_FreezeFrame[12];
	FreezeFrameCurrent.Active_FreezeFrame = OBD_FreezeFrame[13];

	//COMPROVAR SI L'ERROR QUE ES MOSTRA SEGUEIX ACTIU
	for (j=0; j<MP_OBDDefinedErrorCount ; j++){
		if (OBD.OBDVector[j].DTC_Code==FreezeFrameCurrent.DTC_Code){
			if (OBD.OBDVector[j].ActiveDTC == TRUE){
				FreezeFrameCurrent.Active_DTC = TRUE;
				//FreezeFrameCurrent.PowerONCyclesWError++;
				FreezeFrameCurrent.PowerONCyclesWOError=0;
			}
			else{
				FreezeFrameCurrent.Active_DTC = FALSE;
				//FreezeFrameCurrent.PowerONCyclesWError=0;
				FreezeFrameCurrent.PowerONCyclesWOError++;
			}
		}
	}

	if (FreezeFrameCurrent.PowerONCyclesWOError > 40) FreezeFrameCurrent.Active_FreezeFrame = FALSE;
	//Guardem en flash les darreres dades de freeze frame
	*(uint32_t*)OBDFreeze.dataFLASH 	= 	((FreezeFrameCurrent.DTC_Code & 0xFF00)>>8) | ((FreezeFrameCurrent.DTC_Code & 0x00FF)<<8) |
											(((FreezeFrameCurrent.EngineRPM & 0xFF00)>>8)<<16) | ((FreezeFrameCurrent.EngineRPM & 0x00FF)<<24);
	*((uint32_t*)OBDFreeze.dataFLASH+1) = 	FreezeFrameCurrent.MILDistanceWError;
	*((uint32_t*)OBDFreeze.dataFLASH+2) = 	FreezeFrameCurrent.EngineTemperature | (FreezeFrameCurrent.ThrottlePosition<<8) |
											(FreezeFrameCurrent.VehicleSpeed<<16) | (FreezeFrameCurrent.PowerONCyclesWOError<<24);
	*((uint32_t*)OBDFreeze.dataFLASH+3) =   FreezeFrameCurrent.Active_DTC | (FreezeFrameCurrent.Active_FreezeFrame<<8) | 0x55550000;
	*((uint32_t*)OBDFreeze.dataFLASH+4) = 	0x55555555;
	SecureFlashWrite(OBDFreeze);
    */
}//OBDLoad();

void OBD2Check(void){
	uint8_t	Index=0;
	uint8_t i;
/*
//	OBD.OBDVector[Index].ErrorFlag=FALSE;				//U0029 - Generic - Vehicle Communication Bus A Performance
#ifdef OBD_ERR_0_ENABLE										//ECU CAN communication failure
	OBD.OBDVector[Index].ErrorFlag=TRUE;
#endif

	//01:
	Index++;
//	OBD.OBDVector[Index].ErrorFlag=FALSE;				//U0110 - Generic - Lost communication with Drive Motor Control Module A
#ifdef OBD_ERR_1_ENABLE										//MCU CAN communication failure
	if (Get_MCU_CAN_Status()!=CAN_OK)	OBD.OBDVector[Index].ErrorFlag=TRUE;
//	else								OBD.OBDVector[Index].ErrorFlag=FALSE;
#endif

	//02:
	Index++;
//	OBD.OBDVector[Index].ErrorFlag=FALSE;				//U0111
#ifdef OBD_ERR_2_ENABLE												//Battery 1 communication failure
	if (Get_BMS_Global_CAN_Status()!=CAN_OK)	OBD.OBDVector[Index].ErrorFlag=TRUE;
//	if (Get_BMS1_CAN_Status()!=CAN_OK)	OBD.OBDVector[Index].ErrorFlag=TRUE;
//	else								OBD.OBDVector[Index].ErrorFlag=FALSE;
#endif

	//03:
	Index++;
//	OBD.OBDVector[Index].ErrorFlag=FALSE;				//U0112
#ifdef OBD_ERR_3_ENABLE										//Battery 2 communication failure
	if (Get_BMS_Global_CAN_Status()!=CAN_OK)	OBD.OBDVector[Index].ErrorFlag=TRUE;
	//	if (Get_BMS2_CAN_Status()!=CAN_OK)	OBD.OBDVector[Index].ErrorFlag=TRUE;
//	else								OBD.OBDVector[Index].ErrorFlag=FALSE;
#endif

	//04:
	Index++;
//	OBD.OBDVector[Index].ErrorFlag=FALSE; //P1515
#ifdef OBD_ERR_4_ENABLE						   //Throttle failure
	if(Get_Throttle_Status()!=CAN_OK)	OBD.OBDVector[Index].ErrorFlag=TRUE;
//	else								OBD.OBDVector[Index].ErrorFlag=FALSE;
#endif

	//05:
	Index++;
//	OBD.OBDVector[Index].ErrorFlag=FALSE; //P1258
#ifdef OBD_ERR_5_ENABLE							//Motor coolant temperature
	if(Get_MCU_CoolantTempSensor()!=CAN_OK)	OBD.OBDVector[Index].ErrorFlag=TRUE;
//	else									OBD.OBDVector[Index].ErrorFlag=FALSE;
#endif

	//06:
	Index++;
//	OBD.OBDVector[Index].ErrorFlag=FALSE;	//Clean error
#ifdef OBD_ERR_6_ENABLE							//MCU Error
	if(Get_MCU_Error_Status()!=CAN_OK)  OBD.OBDVector[Index].ErrorFlag=TRUE;
//	else								OBD.OBDVector[Index].ErrorFlag=FALSE;
#endif
		//07: P1122 Manufacturer specific
		Index++;													//Battery 1 MOSFETS Failure
//		OBD.OBDVector[Index].ErrorFlag=FALSE;
#ifdef OBD_ERR_7_ENABLE
		if (Get_BMS1_Mosfet_Status()!=OBD_OK)	OBD.OBDVector[Index].ErrorFlag=TRUE;
//		else									OBD.OBDVector[Index].ErrorFlag=FALSE;
#endif

		//08: P1123 Manufacturer specific
		Index++;
//		OBD.OBDVector[Index].ErrorFlag=FALSE;                 //Battery 2 MOSFETS Failure
#ifdef OBD_ERR_8_ENABLE
		if (Get_BMS2_Mosfet_Status()!=OBD_OK)	OBD.OBDVector[Index].ErrorFlag=TRUE;
//		else									OBD.OBDVector[Index].ErrorFlag=FALSE;
#endif

*/
	//////////////////////////////////////////////////  Info OBD ///////////////////////////////////////////////

	for(i=0;i<MP_OBDDefinedErrorCount;i++){
			if (OBD.OBDVector[i].ErrorFlag==TRUE) {
				if (OBD.OBDVector[i].ActiveDTC==FALSE){
					OBD.OBDVector[i].ActiveDTC=TRUE;
					OBD.OBDVector[i].ErrorThisCycle=TRUE;
					OBD.OBDVector[i].Freeze.MILDistanceWError = HMI.odometer;
                    if (MCU_Left.motor_temperature > MCU_Right.motor_temperature) OBD.OBDVector[i].Freeze.EngineTemperature = MCU_Left.motor_temperature;
                    else                                                        OBD.OBDVector[i].Freeze.EngineTemperature = MCU_Right.motor_temperature;
					OBD.OBDVector[i].Freeze.EngineRPM = MCU_Left.rpm;
					OBD.OBDVector[i].Freeze.ThrottlePosition = MCU_Left.throttle_signal;
					OBD.OBDVector[i].Freeze.VehicleSpeed = HMI.speed;
					OBD.OBDVector[i].Freeze.PowerONCyclesWError = 0; //first time with this error, reset counter
					OBD.OBDVector[i].Freeze.PowerONCyclesWOError = 0;
					OBD.OBDVector[i].FirstCheck = 1;
//afegir aquí una variable CurrentFreezeFrameStruct per a emmagatzemar les dades
					//Mostrem per freeze frame el darrer error que s'ha produit.
					FreezeFrameCurrent.DTC_Code = OBD.OBDVector[i].DTC_Code;
					FreezeFrameCurrent.EngineRPM = OBD.OBDVector[i].Freeze.EngineRPM;
					FreezeFrameCurrent.MILDistanceWError = OBD.OBDVector[i].Freeze.MILDistanceWError;
					FreezeFrameCurrent.EngineTemperature = OBD.OBDVector[i].Freeze.EngineTemperature;
					FreezeFrameCurrent.ThrottlePosition = OBD.OBDVector[i].Freeze.ThrottlePosition;
					FreezeFrameCurrent.VehicleSpeed = OBD.OBDVector[i].Freeze.VehicleSpeed;
					FreezeFrameCurrent.PowerONCyclesWOError = 0;
					FreezeFrameCurrent.Active_DTC = TRUE;
					FreezeFrameCurrent.Active_FreezeFrame=TRUE;
					OBDFlashStore =  TRUE;
				}
				else{
					if (OBD.OBDVector[i].FirstCheck == 0){
						OBD.OBDVector[i].Freeze.PowerONCyclesWError++; //N times with this error
						OBD.OBDVector[i].Freeze.PowerONCyclesWOError=0;
						OBD.OBDVector[i].FirstCheck = 1;
						OBDFlashStore =  TRUE;
					}
				}
			}
			else {
				if (OBD.OBDVector[i].FirstCheck == 0){
					OBD.OBDVector[i].Freeze.PowerONCyclesWOError++;
					OBD.OBDVector[i].Freeze.PowerONCyclesWError=0;
					OBD.OBDVector[i].FirstCheck = 1;
					OBDFlashStore =  TRUE;
				}
				//Reset the error by number of power on cycles without error.
				if (OBD.OBDVector[i].Freeze.PowerONCyclesWOError>=OBD_RESET_CYCLES){
					OBD.OBDVector[i].ActiveDTC=FALSE;
					OBD.OBDVector[i].Freeze.PowerONCyclesWOError=0;
					OBDFlashStore =  TRUE;
				}
				//Reset the error by numer of kms without error.
				else if ((OBD.OBDVector[i].ActiveDTC==TRUE) && ((OBD.OBDVector[i].Freeze.MILDistanceWError + OBD_RESET_KMS) < HMI.odometer)){
					OBD.OBDVector[i].ActiveDTC=FALSE;
					OBDFlashStore =  TRUE;
				}
			}
		}

	GetCurrentDTCs(MP_OBDDefinedErrorCount,&OBD.DTCArray[0], &OBD.NActiveDTC);

/*	if (OBDFlashStore){
		if (OBD.NActiveDTC>0){
			*(uint32_t*)OBDFlash.dataFLASH = OBD.NActiveDTC;
			uint8_t a=1;
			uint8_t j=0;
			for(i=0;i<MP_OBDDefinedErrorCount;i++){
				if (OBD.OBDVector[i].ActiveDTC){
					*((uint32_t*)OBDFlash.dataFLASH+1+3*j) = 	((OBD.OBDVector[i].DTC_Code & 0xFF00)>>8) | ((OBD.OBDVector[i].DTC_Code & 0x00FF)<<8) |
																(OBD.OBDVector[i].Freeze.EngineTemperature<<16) | (OBD.OBDVector[i].Freeze.VehicleSpeed<<24);
					*((uint32_t*)OBDFlash.dataFLASH+2+3*j) = 	OBD.OBDVector[i].Freeze.MILDistanceWError;
					*((uint32_t*)OBDFlash.dataFLASH+3+3*j) = 	OBD.OBDVector[i].Freeze.PowerONCyclesWError | (OBD.OBDVector[i].Freeze.PowerONCyclesWOError<<8) |
																(((OBD.OBDVector[i].Freeze.EngineRPM & 0xFF00)>>8)<<16) | ((OBD.OBDVector[i].Freeze.EngineRPM & 0x00FF)<<24);
					*((uint32_t*)OBDFlash.dataFLASH+4+3*j) = 	OBD.OBDVector[i].Freeze.ThrottlePosition | 0x55555500;
					j++;
				}
			}
		}
		else{
			for(i=0;i<91;i++){
					*((uint32_t*)OBDFlash.dataFLASH+i) = 0x00;
			}
		}
		SecureFlashWrite(OBDFlash);

		//Guardem en flash les darreres dades de freeze frame
		*(uint32_t*)OBDFreeze.dataFLASH 	= 	((FreezeFrameCurrent.DTC_Code & 0xFF00)>>8) | ((FreezeFrameCurrent.DTC_Code & 0x00FF)<<8) |
												(((FreezeFrameCurrent.EngineRPM & 0xFF00)>>8)<<16) | ((FreezeFrameCurrent.EngineRPM & 0x00FF)<<24);
		*((uint32_t*)OBDFreeze.dataFLASH+1) = 	FreezeFrameCurrent.MILDistanceWError;
		*((uint32_t*)OBDFreeze.dataFLASH+2) = 	FreezeFrameCurrent.EngineTemperature | (FreezeFrameCurrent.ThrottlePosition<<8) |
												(FreezeFrameCurrent.VehicleSpeed<<16) | (FreezeFrameCurrent.PowerONCyclesWOError<<24);
		*((uint32_t*)OBDFreeze.dataFLASH+3) =   FreezeFrameCurrent.Active_DTC | (FreezeFrameCurrent.Active_FreezeFrame<<8) | 0x55550000;
		*((uint32_t*)OBDFreeze.dataFLASH+4) = 	0x55555555;
		SecureFlashWrite(OBDFreeze);
		OBDFlashStore=0;
	}
*/





	if (OBD.NActiveDTC>0){
		if (OBD.MIL == FALSE)	OBD.MIL=TRUE;
	}
	else						OBD.MIL=FALSE;

	//Bit7 : MIL, bits 6 to 0: number of active
//	OBD.LiveDTCs=(OBD.MIL<<7)+OBD.NActiveDTC;


}//OBD2Check();

void Call_Back_CAN1_OBDII_PID_REQUEST(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
uint8_t i;
//    CAN_RX_FrameTimeout[CAN_FRAME_RX_OBDII_PID_REQUEST].RxTimeout = 0;
    OBDFrame.TypeCode	= (DataBuff_pu8[0] & 0xF0)>>4;
    switch(OBDFrame.TypeCode){
    case TYPE_0:
        OBDFrame.DataSize= DataBuff_pu8[0] & 0x0F;
        break;
    case TYPE_1:
        OBDFrame.DataSize= ((DataBuff_pu8[0] & 0x0F)<<8)+ DataBuff_pu8[1];
        break;
    case TYPE_2:
        OBDFrame.index= DataBuff_pu8[0] & 0x0F;
        break;
    case TYPE_3:
        break;
    }	//switch(TypeCode)

    OBDFrame.Request	= DataBuff_pu8[1];
    OBDFrame.PIDRequest	= DataBuff_pu8[2];
    OBDFrame.InfoType	= DataBuff_pu8[2];
    OBDFrame.ConsecutiveFrames = 0;
    for (i=0; i<8; i++){
        OBDFrame.RawData[i] = DataBuff_pu8[i];
    }
    OBDII_Task();
}

void Call_Back_CAN1_OBDII_PID_CONSECUTIVE(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32){
    OBDFrame.ConsecutiveFrames = 1;
	OBDII_Task();
}
