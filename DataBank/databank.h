/*******************************************************************************
|-------------------------------------------------------------------------------
|   FILE DESCRIPTION
|-------------------------------------------------------------------------------
|    File           : DataBank.h
|    Project        :
|    Description    :
|-------------------------------------------------------------------------------
|
|-------------------------------------------------------------------------------
|               A U T H O R   I D E N T I T Y
|-------------------------------------------------------------------------------
|   Date             Name                      Company
| --------     ---------------------     ---------------------------------------
|
|-------------------------------------------------------------------------------
|******************************************************************************/
#ifndef DATABANK_H
#define DATABANK_H
/*******************************************************************************
 *  HEARDER FILE INCLUDES
 ******************************************************************************/
#include "app_typedef.h"
#include "data_acquire.h"

/*******************************************************************************
 *  MACRO DEFNITION
 ******************************************************************************/

/*******************************************************************************
 *  STRUCTURES, ENUMS and TYPEDEFS
 ******************************************************************************/
typedef enum
{
	GPINUPUT_START_E = 0,
	B4_GPINUPUT1_E = GPINUPUT_START_E,
	B5_GPINUPUT2_E,
	B6_GPINUPUT3_E,
	GPINUPUT_TOTAL_E
} GPInput_Signal_En_t;

typedef enum
{
	GPOUTPUT_START_E = 0,
	A7_GPOUTPUT1_HS1_E = GPOUTPUT_START_E,
	B7_GPOUTPUT2_HS2_E,
	A8_GPOUTPUT3_HS3_E,
	A4_GPOUTPUT4_LS1_E,
	A5_GPOUTPUT5_LS2_E,
	B8_GPOUTPUT6_HS4_E,
	A6_GPOUTPUT7_LS3_E,
	GPOUTPUT_TOTAL_E,
} GPOutput_Signal_En_t;

// typedef enum
// {
// 	ADC_START_E = 0,
// 	A1_ADC1_LS_E = ADC_START_E,
// 	B1_ADC2_LS_E,
// 	C1_ADC3_LS_E,
// 	D1_ADC4_LS_E,
// 	E4_ADC5_LS_E,
// 	F4_ADC6_LS_E,
// 	G3_ADC7_E,
// 	G4_ADC8_E,
// 	H3_ADC9_E,
// 	H4_ADC10_E,
// 	J3_ADC11_E,
// 	J4_ADC12_E,
// 	K3_ADC13_E,
// 	K4_ADC14_E,
// 	ADC_TOTAL_E
// } ADCSignal_En_t;

/*******************************************************************************
 *  EXTERN GLOBAL VARIABLES
 ******************************************************************************/

/*******************************************************************************
 *  EXTERN FUNCTION
 ******************************************************************************/

extern uint8_t Get_GPInput_State(GPInput_Signal_En_t GPI_Channel_Num);
//extern uint16_t Get_ADC_Result(ADCSignal_En_t ADC_Channel_Num);
extern void Set_GPO_State(GPOutput_Signal_En_t GPOutput_Channel_Num, bool PinState_b);

#endif
/*---------------------- End of File -----------------------------------------*/