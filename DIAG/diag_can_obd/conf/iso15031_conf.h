/***************************************************************************************************
 *    FILENAME    : iso15031_conf.h
 *
 *    DESCRIPTION : This file has the definition for all the configuration items.
 *
 *    AUTHOR      :
 *
 *    $Id         : $    
 *
 ***************************************************************************************************
 */
#ifndef _ISO15031_CONF_H
#define _ISO15031_CONF_H
/*
 **************************************************************************************************
 *    Includes
 **************************************************************************************************
 */
//#include "typedefs.h"
// #include "diag_typedefs.h"
#include "app_typedef.h"
#include "math_util.h"
#include "str_util.h"
#include "obd_session.h"
#include "diag_sys_conf.h"
#include "cil_can_conf.h"
/*
 **************************************************************************************************
 *    Defines
 **************************************************************************************************
 */
// For identifying the UINT32 variable 
#define  S32 1
// For identifying the SINT32 variable 
#define  U32 2
// For identifying the SINT16 variable
#define  S16 3
// For identifying the UINT16 variable
#define  U16 4
// For identifying the SINT8 variable
#define  S8  5
// For identifying the UINT8 variable
#define  U8  6
// For OBD service function fail
#define OBD_SERVICE_FUN_FAILED -1
// Maximum PID request per attempt
#define MAX_PID_REQ 6

#define ServDist_OBD_NumEntries 		7U

#define NUMBYTES_SID_OBD 1      // Number of bytes that can hold a valid SID according to ISO protocol
#define NUMBYTES_PID_OBD 1      // Number of bytes that can hold a valid PID according to ISO protocol
#define NUMDATABYTES_OBD 253    // Remaining data reserved for sending data
#define NUMBYTES_RESPCODE_OBD 1 // Number of bytes to hole positive or neg response code.

// Number of bytes reserved for the diagnostic main buffer is 255 bytes
// This includes 1 byte for SID, 1 byte for PID and the remaining for data
#define MAX_LENGTH_DIAGBUFFER_OBD (NUMBYTES_SID_OBD) + (NUMBYTES_PID_OBD) + (NUMDATABYTES_OBD)
// Number of bytes avalaible for the service intrepreter is the max size - the size of
// response code (which is 1 byte) and the SID sent in the response
#define MAX_LENGTH_DIAGSERVICE_OBD MAX_LENGTH_DIAGBUFFER_OBD - NUMBYTES_RESPCODE_OBD - NUMBYTES_SID_OBD
//#define SID_INDEX  0
//#define RESPCODE_INDEX 0
//#define NUM_TIMESLICE_TO_WAIT 5
/*
 **************************************************************************************************
 *    Variable
 **************************************************************************************************
 */
extern UINT16 OBD_DTC_FrzFr_u16;
extern UINT32 OBD_MonSt_u32;
// CVN value 
extern UINT32 OBD_CVN_u32;
extern UINT8  OBD_CALID[];
extern UINT8 Test_Calid[];
extern UINT8  OBD_VIN[];
extern UINT8  Test_VIN[];


// Time since MI is ON
extern UINT16 OBD_TimeMILOn_u16;
// Time since DTC is cleared
extern UINT16 OBD_tiSinceDTCClr_u16;
// Driven distance with MI ON
extern UINT16 OBD_DrvDist_MILOn_u16;
// Driven distance since DTC Cleared
extern UINT16 OBD_DrvDist_DTCClr_u16;
// Warm up cycls since DTC cleared
extern UINT8 OBD_WUC_DTCClr_u8;

extern SINT16 STR_Ect_16;
extern SINT16 STR_Act_s16;
extern SINT16 Vpwr_16;
extern UINT16 STR_Map_u16;
extern UINT16 STR_Rpm_u16;
extern UINT16 STR_Cmd_u16;

 typedef struct
 {
     UINT16 vehicle_speed;
 }CCVSbuf_St;

extern CCVSbuf_St CCVSbuf;

extern SINT16 OBD_MAFS_airMassFlow_s16;
extern UINT16 OBD_AMC_actValValve_u16;
extern SINT16 OBD_MAFS_ambAirTemp_s16;
extern UINT16 OBD_AMC_actValThrottle_u16;
extern UINT16 OBD_tisi_start_u16;
extern UINT16 OBD_EGR_error_u16;
extern SINT16 OBD_STR_CalcLoad_s16;
extern UINT16  OBD_BaroPressure_u16;
extern const ServiceDistOBD_St_t OBDServDist_apt[ServDist_OBD_NumEntries];


 /****Dummy area********/  
extern UINT8  CVN_Calc_flag; 

/*
 **************************************************************************************************
 *    Enum
 **************************************************************************************************
 */
/**
   Enum for all items that have to be cleared using service 04
*/
typedef enum
{
#if(TRUE == DIAG_CONF_FM_SUPPORTED)
    SERV04_CLEARMI_E,
    SERV04_CLEARFML2_CONFFAULTS_E,
    //SERV04_CLEARFML2_PENDFAULTS_E,
    SERV04_CLEARFML1_RDY_E,
//    SERV04_CLEARFML1_TESTRES_E,
    SERV04_CLEARFML2_DURCTR_E,
#endif
    SERV04_NUMCALLBACK_E
}Service04_callback_En_t;

/*
 **************************************************************************************************
 *    Structures
 **************************************************************************************************
 */
/**
   Structure defination for reading PID data
*/
// Note: The data types of a  few variables are fixed to UINT32 just to avoid padding with zeros.
typedef const struct
{
    UINT8  PidNo_u8;           // PID number
    UINT8  dataType_u8;        // Signal type: Signed or Unsigned
    UINT8  numbytes_inResp_u8; // Number of bytes in response
    UINT8  Precision_dec_u8;   // Decrease the precision by right shifting    
    void*  Signal_p;           // Address of the signal
    SINT16 Offset_16;         // Offset
    UINT16 UnitConv_Nr_u16;    // Unit conversion of the internal variables based on tester requirements
    UINT16 UnitConv_Dr_u16;    // Unit conversion of the internal variables based on tester requirements
    UINT16 TesterRes_Nr_u16;   // Conversion of internal signal to Tester resolution 
    UINT16 TesterRes_Dr_u16;   // Conversion of internal signal to Tester resolution 
}PIDData_St_t;

typedef const struct
{
    UINT8  PidNo_u8;           // PID number
    UINT8  dataType_u8;        // Signal type: Signed or Unsigned
    UINT8  numbytes_inResp_u8; // Number of bytes in response
    UINT8  Precision_dec_u8;   // Decrease the precision by right shifting
    SINT16 Offset_16;         // Offset
    UINT16 UnitConv_Nr_u16;    // Unit conversion of the internal variables based on tester requirements
    UINT16 UnitConv_Dr_u16;    // Unit conversion of the internal variables based on tester requirements
    UINT16 TesterRes_Nr_u16;   // Conversion of internal signal to Tester resolution 
    UINT16 TesterRes_Dr_u16;   // Conversion of internal signal to Tester resolution 
}PIDData02_St_t;

// Variable table structure for OBD service09
typedef const struct
{
    UINT8  MidNo_u8;           // PID number
    UINT8  Tid_u8;           // TID number
    UINT8  dataType_u8;        // Signal type: Signed or Unsigned
    UINT8  numbytes_inResp_u8; // Number of bytes in response
    UINT8  Precision_dec_u8;   // Decrease the precision by Right shifting    
    void*  Signal_p;          // Address of the signal
    SINT16 Offset_16;         // Offset
    UINT16 UnitConv_Nr_u16;    // Unit conversion of the internal variables based on tester requirements
    UINT16 UnitConv_Dr_u16;    // Unit conversion of the internal variables based on tester requirements
    UINT16 TesterRes_Nr_u16;   // Conversion of internal signal to Tester resolution 
    UINT16 TesterRes_Dr_u16;   // Conversion of internal signal to Tester resolution 
    UINT8  UnitScal_u8;          // unit and scaling 
    UINT16 MinLmt_u16;          // Minimum test result limit 
    UINT16 MaxLmt_u16;          // Maximum test result limit
}MIDData06_St_t;

// Variable table structure for OBD service09
typedef struct
{
    UINT8 InfoType_u8;       // PID Number
    void *Data_p;            // Variable address
    UINT8 Num_data_items_u8;     // Number of items
    UINT8 numbytes_inResp_u8; // Response length
            
}PIDData09_St_t;

// Configuration structure for service  01
typedef const struct
{
   PIDData_St_t* pidData_pSt;
   UINT16 numentries_u16;
}OBDServ_Config_St_t;

// Configuration structure for service 02
typedef const struct
{
   PIDData02_St_t* pidData_pSt;
   UINT16 numentries_u16;
}OBDServ02_Config_St_t;

// Configuration structure for service 06
typedef const struct
{
   MIDData06_St_t* MidData_pSt;
   UINT16 numentries_u16;
}OBDServ06_Config_St_t;

// Configuration structure for service 09
typedef const struct
{
   PIDData09_St_t* PIDData09_pSt;   
   UINT16 numentries_u16;
}OBDServ09_Config_St_t;


// Array of function pointers that are called when service 04 request is recieved.
// All tasks are called in a 100ms task
//extern SINT8 (*Service04_Callback)(void)[];
extern PIDData_St_t PidDataServ01_aSt[];
extern PIDData02_St_t PidDataServ02_aSt[];
// Variable table array for service 09
extern PIDData09_St_t PidDataServ09_aSt[];
extern MIDData06_St_t MidDataServ06_aSt[];
extern OBDServ_Config_St_t OBDServ01_Config_St;
extern OBDServ02_Config_St_t OBDServ02_Config_St;
extern OBDServ06_Config_St_t OBDServ06_Config_St;
extern OBDServ09_Config_St_t OBDServ09_Config_St;
extern void(* const Serv04_callback_aFptr[])();

// this flag should be defined in TS
extern UINT8 CVN_Calc_flag;

#endif 
