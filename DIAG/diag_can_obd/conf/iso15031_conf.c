/***************************************************************************************************
 *    FILENAME    : iso15031_conf.c
 *
 *    DESCRIPTION : This file contains all EOBD service PID, Info type or MID tables.
 *
 *    AUTHOR      :
 *
 *    $Id         : $
 *
 ***************************************************************************************************
 */
#include "iso15031_conf.h"
#include "iso15031_serv01.h"
#include "iso15031_serv02.h"
#include "iso15031_serv03.h"
#include "iso15031_serv04.h"
#include "iso15031_serv06.h"
#include "iso15031_serv07.h"
#include "iso15031_serv09.h"
#include "diag_sys_conf.h"
#if(TRUE == DIAG_CONF_FM_SUPPORTED)
	#include "fm.h"
#endif

// Note 0x06 indicates EOBD is supported
#define SUPPORTED_OBD_REGULATION 0x06
// Fuel type is diesel
#define FUEL_DIESEL 0x04

// CVN value
UINT32 OBD_CVN_u32 = 0XAA55AA55;//0;
UINT32 OBD_MonSt_u32 = 0;
// Value of VIN and CALID 
UINT8 OBD_CALID[32] = "0123";//{0,};
UINT8 Test_Calid[32] = "0123";//{0,};

UINT8 OBD_VIN[17] = "ABCDEFG0123456789";//{0,};
UINT8 Test_VIN[17] = "ABCDEFG0123456789";//{0,};



UINT16 OBD_DTC_FrzFr_u16 = 0;
// Time since MI is ON
UINT16 OBD_TimeMILOn_u16 = 0;
// Time since DTC is cleared
UINT16 OBD_tiSinceDTCClr_u16 = 0;
// Driven distance with MI ON
UINT16 OBD_DrvDist_MILOn_u16 = 0;
// Driven distance since DTC Cleared
UINT16 OBD_DrvDist_DTCClr_u16 = 0;

// Strategy software parameters
SINT16 STR_Ect_16  = 0;
SINT16 STR_Act_s16 = 0;
SINT16 Vpwr_16     = 0;
UINT16 STR_Map_u16 = 0;
UINT16 STR_Rpm_u16 = 0;
UINT16 STR_Cmd_u16 = 0;

CCVSbuf_St CCVSbuf = {0x3200};


static const UINT8 OBD_ReqType_su8 = SUPPORTED_OBD_REGULATION;
static const UINT8 OBD_Fueltype_su8 = FUEL_DIESEL;

// Warm up cycls since DTC cleared
UINT8 OBD_WUC_DTCClr_u8;

SINT16 OBD_MAFS_airMassFlow_s16;
UINT16 OBD_AMC_actValValve_u16;
SINT16 OBD_MAFS_ambAirTemp_s16;
UINT16 OBD_AMC_actValThrottle_u16;
UINT16 OBD_tisi_start_u16;           // sec [0]
UINT16 OBD_EGR_error_u16;


SINT16 OBD_STR_CalcLoad_s16;         // %[8]
UINT16  OBD_BaroPressure_u16;          // kPa [0]

/**
Constant service distributer table for OBD services. Duplicate the table for ISO 14229 or other diagnostic protocol
*/
ServiceDistOBD_St_t OBDServDist_apt[ServDist_OBD_NumEntries] =
{
    //  PID     Initialization function   service implementation
    //----------------------------------------------------------
    { 0x01,        NULL,                      &iso15031_serv01},  // Configuration structure for service 01
    { 0x02,        NULL,                     &iso15031_serv02},  // Configuration structure for service 02
    { 0x03,        NULL,                     &iso15031_serv03 }, // Configuration structure for service 03
    { 0x04,        NULL,                     &iso15031_serv04 }, // Configuration structure for service 04
    { 0x06,        &serv06_init,             &iso15031_serv06 }, // Configuration structure for service 06
    { 0x07,        NULL,                     &iso15031_serv07 }, // Configuration structure for service 07
    { 0x09,        NULL,                     &iso15031_serv09 }  // Configuration structure for service 09
};
/**
Configuration structure for service 01
*/
PIDData_St_t PidDataServ01_aSt[] =
{
// PidNo_u8  DataType Resp_leng  PriDec Signal_p                 Offset UnicNr UnicDr Tester_Nr Tester_Dr
    // Dont delete this line since 01 01 is mandatory
    
    
    {0x01,    U32,     4,        0,     &OBD_MonSt_u32,            0,     1,     1,     1,       1,    },
    {0x02,    U16,     2,        0,     &OBD_DTC_FrzFr_u16,        0,     1,     1,     1,       1,    },
    {0x04,    S16,     1,        0,     &OBD_STR_CalcLoad_s16,     0,     1,     1,     100,     255,  },
    {0x05,    S16,     1,        0,     &STR_Ect_16,               40,    1,     1,     1,       1,    },
    {0x0B,    U16,     1,        0,     &STR_Map_u16,              0,     1,     10,    1,       1,    },
    {0x0C,    U16,     2,        0,     &STR_Rpm_u16,              0,     1,     1,     1,       4,    },
    {0x0D,    U16,     1,        8,     &(CCVSbuf),    0,     1,     1,     1,       1,    },
    {0x0F,    U16,     1,        0,     &STR_Act_s16,              40,    1,     1,     1,       1,    },
    {0x10,    S16,     2,        4,     &OBD_MAFS_airMassFlow_s16, 0,     1000,  3600,  1,       100,  },
    {0x11,    U16,     1,        0,     &OBD_AMC_actValThrottle_u16,0,     1,     1,     100,     255,  },
    {0x1C,    U8,      1,        0,     (void*)&OBD_ReqType_su8,   0,     1,     1,     1,       1,    },
    {0x1F,    U16,     2,        0,     &OBD_tisi_start_u16,       0,     1,     1,     1,       1,    }, 
    
    
    {0x21,    U16,     2,        0,     &OBD_DrvDist_MILOn_u16,    0,     1,     1,     1,       1,    },
    {0x2C,    U16,     1,        8,     &OBD_AMC_actValValve_u16,  0,     1,     1,     100,     255,  },
    {0x30,    U8,      1,        0,     &OBD_WUC_DTCClr_u8,        0,     1,     1,     1,       1,    },
    {0x31,    U16,     2,        0,     &OBD_DrvDist_DTCClr_u16,   0,     1,     1,     1,       1,    },
    {0x33,    U8,      1,        0,     &OBD_BaroPressure_u16,      0,     1,     1,     1,       1,    },
    
    {0x42,    U16,     2,        8,     &Vpwr_16,                  0,     1000,  1,     1,       1,    },
    {0x46,    S16,     1,        0,     &OBD_MAFS_ambAirTemp_s16,  40,    1,     1,     1,       1,    },
    {0x49,    U16,     1,        0,     &STR_Cmd_u16,              0,     1,     1,     100,     255,  },
    {0x4D,    U16,     2,        0,     &OBD_TimeMILOn_u16,        0,     1,     1,     1,       1,    },
    {0x4E,    U16,     2,        0,     &OBD_tiSinceDTCClr_u16,    0,     1,     1,     1,       1,    },
    {0x51,    U8,      1,        0, (void*)&OBD_Fueltype_su8,      0,     1,     1,     1,       1,    },
    {0x5A,    U16,     1,        0,     &STR_Cmd_u16,              0,     1,     1,     100,     255,  }, 
};

/**
Configuration structure for service 02
*/

PIDData02_St_t PidDataServ02_aSt[] =
{
// PidNo_u8  dataType Resp_leng Prici_dec Offset Uniconv_Nr Uniconv_Dr Tester_Nr Tester_Dr
    // Dont delete this line since 02 02 00 is mandatory
    {0x01,    U32,     4,         0,       0,     1,         1,         1,         1    },
    {0x02,    U16,     2,         0,       0,     1,         1,         1,         1    },
    {0x04,    S16,     1,         0,       0,     1,         1,         100,       255  },
    {0x05,    U16,     1,         0,       0,     1,         1,         1,         1    },
    {0x0B,    U16,     1,         0,       0,     1,         10,        1,         1    },
    {0x0C,    U16,     2,         0,       0,     1,         1,         1,         1    },
    {0x0D,    U16,     1,         0,       0,     1,         1,         1,         1    },
    {0x0F,    U16,     1,         0,        0,    1,         1,         1,         1    },
    {0x11,    U16,     1,         0,        0,    1,         1,         1,         1    }
};

/**
Configuration structure for service 06
*/
MIDData06_St_t MidDataServ06_aSt[] =
{
    {
         0xE1,                // MidNo_u8
         0x81,                // TidNo_u8
         U16,                 // dataType
         1,                   // Resp_leng
         0,                   // Prici_dec
         &OBD_EGR_error_u16,  // Signal_p
         40,                  // Offset
         1,                   // Uniconv_Nr
         1,                   // Uniconv_Dr
         1,                   // Tester_Nr
         1,                   // Tester_Dr
         0xB0,                // unit_scal
         0x8000,              // min_limit
         0x7FFF               // max_limit
    }

};

/**
Configuration structure for service 09
*/
PIDData09_St_t PidDataServ09_aSt[] =
{
    //Info_Type Variable   No.of_data_items  Length
    {0x02, &OBD_VIN[0],     01,             17  },
    {0x04, &OBD_CALID[0],   02,             16, },
    {0x06, &OBD_CVN_u32,    01,             4,  },
};

/**
Function pointers for Service 04
*/
void(* const Serv04_callback_aFptr[])() =
{
#if(TRUE == DIAG_CONF_FM_SUPPORTED)
    FM_TurnOffMI,         //  SERV04_CLEARMI_E,
    FM_ClrAllOBDFaults,   //  SERV04_CLEARFML2_CONFFAULTS_E,
    FM_ClrPndngOBDFaults, //  SERV04_CLEARFML2_PENDFAULTS_E,
    FM_ClrRdyMonFlags,    //  SERV04_CLEARFML1_RDY_E
//    ResetServ06Testres,   //  SERV04_CLEARFML1_TESTRES_E
    FM_ClrCommonData      //  SERV04_CLEARFML2_DURCTR_E
#endif
};

// ------------------------------------------------------------------------------------------------
// CAUTION Do not edit below this point

// Configuration sturcture entry for service01. This contains the pointer to the
// databuffer and size of the PID table.
OBDServ_Config_St_t OBDServ01_Config_St =
{
    &PidDataServ01_aSt[0],
    sizeof(PidDataServ01_aSt)/(sizeof(PidDataServ01_aSt[0]))
};

// Configuration sturcture entry for service02. This contains the pointer to the
// databuffer and size of the PID table.
OBDServ02_Config_St_t OBDServ02_Config_St =
{
    &PidDataServ02_aSt[0],
    sizeof(PidDataServ02_aSt)/(sizeof(PidDataServ02_aSt[0]))
};

// Configuration sturcture entry for service06. This contains the pointer to the
// databuffer and size of the MID table.
OBDServ06_Config_St_t OBDServ06_Config_St =
{
    &MidDataServ06_aSt[0],
    sizeof(MidDataServ06_aSt)/(sizeof(MidDataServ06_aSt[0]))
};

// Configuration sturcture entry for service09. This contains the pointer to the
// databuffer and size of the Info_Type table.
OBDServ09_Config_St_t OBDServ09_Config_St =
{
    &PidDataServ09_aSt[0],
    sizeof(PidDataServ09_aSt)/(sizeof(PidDataServ09_aSt[0]))
};
