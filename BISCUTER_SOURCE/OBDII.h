/*
 * VCU_OBDII.h
 *
 *  Created on: 17 sept. 2023
 *      Author: Portatil
 */
#include"pal_can_conf.h"

#ifndef VCU_OBDII_H_
#define VCU_OBDII_H_

//General Defines
#define YES_B1				0x01
#define YES_B2				0x02
#define YES      			0x03
#define NO			    	0x00
#define START        		0x04

#define OBD_OK 0
#define OBD_FAULT 1

//Protocol control information (PCI)
#define TYPE_0 0	//Single frame
#define TYPE_1 1	//First frame
#define TYPE_2 2	//Consecutive frame
#define TYPE_3 3	//Flow Control

//Service Supported
#define Service_01 0x01
#define Service_02 0x02
#define Service_03 0x03
#define Service_04 0x04
#define Service_09 0x09

// SUPPORTED PIDs for $01 & $02
#define _MIL_DTC      0x01
#define _FREEZ_DTC    0x02
#define _ENGINE_LOAD  0x04
#define _ENGINE_TEMP  0x05
#define _ENGINE_RPM   0x0C
#define _V_SPEED      0x0D
#define _THROTTLE     0x11
#define _MIL_TRAVELED 0x21
#define _MIL_TIME     0x4D
#define _FUEL_TYPE    0x51
#define _ENGINE_TEMP2 0x67

//Vehicle information INFOTYPES
#define	_VIN	0x02
#define _CAL	0x04
#define _CVN	0x06

#define _VINnum "VCU_BISCUTER_1234"

#define OBD_RESET_CYCLES 	5
#define OBD_RESET_KMS		10000 //10000m = 100km

/*****************************************	OBD parameters	*****************************************/

#define MP_OBD_SIZE				10				//(n)	Número de errores que se pueden almacenar
#define MP_OBDDefinedErrorCount	10		//Número de erroes de la plantilla OBD

//Vector de error, común para OBD custom e ISO
#define MP_OBD_VECTOR_WIDTH 8	//Campos del vector de errores
//#define MP_CUSTOM_CODE		0   //Posición del código de error personalizado
#define MP_ISO_CODE     	1   //Posición del código de error custom
#define MP_ERROR_FLAG	  	2	//Posición del flag en el vector
#define MP_CHECKED  	  	3   //El OBD ya procesó este error
//#define MP_FULL_BLOCK		4	//Este error bloquea el modo full
//#define	MP_ALL_BLOCK		5	//Este error bloquea toda la moto
#define	MP_ACTIVE_DTC		6	//Columna de DTCs activos
#define	MP_ERROR_THIS_CYCLE	7	//Si el error se dio en algún momento en este ciclo de conducción

typedef struct{
	uint32_t MILDistanceWError;
	uint32_t MILTimeWError;
	uint8_t PowerONCyclesWError;	//Number of cycles with error
	uint8_t PowerONCyclesWOError;	//Number of cycles without error
	uint8_t EngineTemperature;
	uint16_t EngineRPM;
	uint8_t VehicleSpeed;
	uint8_t ThrottlePosition;
}FreezeFrameStruct;

typedef struct{
	uint32_t MILDistanceWError;
	uint32_t MILTimeWError;
	uint8_t PowerONCyclesWError;	//Number of cycles with error
	uint8_t PowerONCyclesWOError;	//Number of cycles without error
	uint8_t EngineTemperature;
	uint16_t EngineRPM;
	uint8_t VehicleSpeed;
	uint8_t ThrottlePosition;
	uint8_t FreezeFrameCounter;
	uint16_t DTC_Code;
	uint8_t Active_DTC;
	uint8_t Active_FreezeFrame;
}CurrentFreezeFrameStruct;

typedef struct{
	uint16_t DTC_Code;
	uint8_t ErrorFlag:1;
	uint8_t ActiveDTC:1;
	uint8_t ErrorThisCycle:1;
	uint8_t FirstCheck:1;
	FreezeFrameStruct Freeze;
}OBDVectorStruct;

typedef struct{
	uint16_t DTCArray[MP_OBDDefinedErrorCount];
	OBDVectorStruct OBDVector[MP_OBDDefinedErrorCount];
	uint8_t NActiveDTC;
	uint8_t MIL;
}OBDStruct;

typedef struct{
	uint8_t Request;
	uint8_t PIDRequest;
	uint8_t InfoType;
	uint8_t DataSize;
	uint8_t index;
	uint8_t TypeCode;
	uint8_t ConsecutiveFrames:1;
	uint8_t RawData[8];
}OBDFrame_struct;

// OBD Configuration
//
////#define OBD_ERR_0_ENABLE
#define OBD_ERR_1_ENABLE
#define OBD_ERR_2_ENABLE //Battery 1 communication failure
#define OBD_ERR_3_ENABLE
#define OBD_ERR_4_ENABLE
#define OBD_ERR_5_ENABLE
#define OBD_ERR_6_ENABLE
#define OBD_ERR_7_ENABLE
#define OBD_ERR_8_ENABLE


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


void OBDII_Task (void);
void GetCurrentDTCs(uint8_t NDTCS, uint16_t *ACTIVE_DTC_ARRAY, uint8_t *N_ACTIVE_DTC);
void OBDLoad(void);
void Call_Back_CAN1_OBDII_PID_REQUEST(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
void Call_Back_CAN1_OBDII_PID_CONSECUTIVE(uint8_t CanNum_u8, uint8_t Channel_u8, uint8_t *DataBuff_pu8, uint8_t Dlc_u8, uint8_t CanMode_u8, uint8_t Ide_u8, uint32_t CanId_u32);
#endif /* VCU_OBDII_H_ */
