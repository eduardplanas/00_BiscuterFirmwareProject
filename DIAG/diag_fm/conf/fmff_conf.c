/***************************************************************************************************
 *    FILENAME    :  fmff_conf.c
 *
 *    DESCRIPTION : File contains the configuration table for freeze frames.
 *
 *    $Id         : $
 *
 ***************************************************************************************************
 * Revision history
 *
 * Ver Author       Date       Description
 * 1   Sloki          25/09/2018
 ***************************************************************************************************
 */

#include "fmff_conf.h"
#include "uds_DID_conf.h"
#include "diag_adapt.h"
#include <stdlib.h>
#include "fm_conf.h"
/*
 **************************************************************************************************
 *    "CONFIGURATION DATA TO BE FILLED BY APPLICATION USER"
 *     FREEZE FRAME CONFIGURATION
 **************************************************************************************************
 */
/******************* GLOBAL VARIABLE DECLARATION *****************/

/*
 **************************************************************************************************
	The Freeze frame table for OEM specific faults.
 **************************************************************************************************
*/

#if (TRUE == FM_UDS_SUPPORTED)

const uint16_t FM_Global_Snapshot_UDS_au16[FMFF_CONF_UDS_GLBSS_ENTRIES] = {GLOBAL_FF_DID_1, GLOBAL_FF_DID_2};
const uint16_t FM_FrzFrm_Local01_UDS_au16[FMFF_CONF_UDS_LOCAL_01_ENTRIES] ={SAMPLE_DID_3, SAMPLE_DID_4, SAMPLE_DID_5, SAMPLE_DID_6};
const uint16_t FM_FrzFrm_Local02_UDS_au16[FMFF_CONF_UDS_LOCAL_02_ENTRIES] ={SAMPLE_DID_2};  


const FM_FrzFrmMasterConfig_UDS_St_t FM_FrzFrmMasterConfig_UDS_aSt[NUM_OF_FAULTPATHS_E] =
{
	{FM_LOST_COMM_DRIVE_MOTOR_CONTROL,		NULL,	   							NULL  },
	{FM_LOST_COMM_BATTERY,		        	NULL,    							NULL  },
	{FM_THROTTLE_POS_FAULT,             	NULL,     							NULL  },
	{FM_ENG_COOLANT_OVERTEMP,		        NULL,    							NULL  },
	{FM_CONTROL_MODULE_INTERNAL_FAULT,      NULL,     							NULL  },
	{FM_BATT_ENERGY_CONTROL_A_FAULT,	    NULL,   							NULL  },
	{FM_FP_TEST7_E,	        				FM_FrzFrm_Local01_UDS_au16,     	FMFF_CONF_UDS_LOCAL_07_ENTRIES  },
	{FM_FP_TEST8_E,             			FM_FrzFrm_Local01_UDS_au16,         FMFF_CONF_UDS_LOCAL_08_ENTRIES  },
	{FM_FP_TEST9_E,	            			FM_FrzFrm_Local01_UDS_au16,         FMFF_CONF_UDS_LOCAL_09_ENTRIES  },
	{FM_FP_TEST10_E,            			FM_FrzFrm_Local01_UDS_au16,        	FMFF_CONF_UDS_LOCAL_10_ENTRIES  },
};


#endif

#if (TRUE == FM_OBD_SUPPORTED)

const FM_FrzFrm_OBD_Data_St_t FM_Global_Snapshot_OBD_aSt[FMFF_CONF_OBD_GLBSS_ENTRIES] = 
{    
  {0x01,		(uint8_t*) (MILStatus_au8	                ), 		4,      NULL},
  {0x0C,		(uint8_t*) (ENGINE_Speed_au8				), 		2,      NULL},
  {0x0D,		(uint8_t*) (VEHICLE_Speed_au8				), 		1,      NULL},
  {0x05,		(uint8_t*) (ENGINE_Coolant_Temp_au8		    ), 		1,      NULL},
  {0x11,		(uint8_t*) (Throttle_Position_au8			), 		1,      NULL},
};

const FM_FrzFrm_OBD_Data_St_t  FM_FrzFrm_Specific01_OBD_aSt[FMFF_CONF_OBD_SPECIFIC_01_ENTRIES] =
{
	{0x03,	    (uint8_t*) (CNTRL_MODULE_Config_Type_au8),  		1,      NULL},
};

const FM_FrzFrm_OBD_Data_St_t  FM_FrzFrm_Specific03_OBD_aSt[FMFF_CONF_OBD_SPECIFIC_03_ENTRIES] =
{
	{0x0C,	    (uint8_t*) (CNTRL_MODULE_Config_Type_au8),  		1,      NULL},
	{0x0D,	    (uint8_t*) (CNTRL_MODULE_Config_Type_au8),  		1,      NULL},
	{0x0E,	    (uint8_t*) (CNTRL_MODULE_Config_Type_au8),  		1,      NULL},
};

const FM_FrzFrmMasterConfig_OBD_St_t	FM_FrzFrmMasterConfig_OBD_aSt[NUM_OF_FAULTPATHS_E] = 
{
	{FM_LOST_COMM_DRIVE_MOTOR_CONTROL,			FM_FrzFrm_Specific01_OBD_aSt,	           	    FMFF_CONF_OBD_SPECIFIC_01_ENTRIES  },
	{FM_LOST_COMM_BATTERY,		        		NULL,    			                            FMFF_CONF_OBD_SPECIFIC_02_ENTRIES  },
	{FM_THROTTLE_POS_FAULT,             		FM_FrzFrm_Specific03_OBD_aSt,     			    FMFF_CONF_OBD_SPECIFIC_03_ENTRIES  },
	{FM_ENG_COOLANT_OVERTEMP,		        	NULL,    			                            FMFF_CONF_OBD_SPECIFIC_04_ENTRIES  },
	{FM_CONTROL_MODULE_INTERNAL_FAULT,          NULL,     			                            FMFF_CONF_OBD_SPECIFIC_05_ENTRIES  },
	{FM_BATT_ENERGY_CONTROL_A_FAULT,	        NULL,            			                    FMFF_CONF_OBD_SPECIFIC_06_ENTRIES  },
	{FM_FP_TEST7_E,	        					NULL,     			                            FMFF_CONF_OBD_SPECIFIC_07_ENTRIES  },
	{FM_FP_TEST8_E,             				NULL,               	                        FMFF_CONF_OBD_SPECIFIC_08_ENTRIES  },
	{FM_FP_TEST9_E,	            				NULL,                		                    FMFF_CONF_OBD_SPECIFIC_09_ENTRIES  },
	{FM_FP_TEST10_E,            				NULL,           			                    FMFF_CONF_OBD_SPECIFIC_10_ENTRIES  },
	
};
#endif