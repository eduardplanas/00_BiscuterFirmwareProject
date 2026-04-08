/***************************************************************************************************
 *    FILENAME    :  fm_conf.c
 *
 *    DESCRIPTION : Contains the configuration data for the fault management
 *                  Level 1 and 2. Application user should configure this
 *                  file prior to the compilation
 *
 *    $Id         : $
 *
 ***************************************************************************************************
 * Revision history
 *
 * Ver Author       Date       Description
 * 1   Sloki          25/09/2008
 ***************************************************************************************************
 */

/*
 **************************************************************************************************
 *    Includes
 **************************************************************************************************
 */
#include "fm.h"
#include "fm_level1.h"
#include "fm_conf.h"

//#ifndef (TOTAL_FRZFRM_MANUF_E)
//	#error ***Enum table for freezeframe must have TOTAL_FRZFRM_MANUF_E ***
//#endif
//
//#ifndef (NUM_OF_FAULTPATHS1_E)
//	#error ***Enum table for faultpaths must have TOTAL_FRZFRM_MANUF_E ***
//#endif

#if (TOTAL_FRZFRM_MANUF_E != NUM_OF_FAULTPATHS_E)
#error ***Both Freezeframe Enum entries and Total Faultpath entries should match.***
#endif


/*
 **************************************************************************************************
 *    Variables
 **************************************************************************************************
*/


/*
 **************************************************************************************************
 *    "CONFIGURATION DATA TO BE FILLED BY APPLICATION USER"
 *                    FAULT ENTRY CONFIGURATION
 **************************************************************************************************
 */

const FM_APPL_FLTCONF_St_t APPL_FAULTCONF_aSt[NUM_OF_FAULTPATHS_E] =
{
	/*
		FM configuration
	*/
	/***************************************************************************************/
	/*                                                                                                                             */
	// DTC 1: Lost communication with drive motor control module
	{
		// Fault Path 
		FM_LOST_COMM_DRIVE_MOTOR_CONTROL,//FM_FP_TEST1_E,
		// Data for debounce table  
		{5,-5,0,10},
		{2, 3, 40},
		//Fault priority
		FM_PRIO_3_E,
		//Readiness group supported
		RDY_EGR_GRP,
		//Functional unit
		FM_FUN_NW_E,
		//Error mask
		FM_ALL_ERR,
		//Flag to indicate its OBD relavent
		TRUE,
		//Flag to indicate GPL activation required or not
		FALSE,
	},

	// DTC 2: Lost communication with battery
	{
		FM_LOST_COMM_BATTERY,//FM_FP_TEST2_E,
		{5,-5,0,10},
		{2, 3, 40},
		FM_PRIO_3_E,
		RDY_EGR_GRP,
		FM_FUN_NW_E,
		FM_MAX_ERR,
		TRUE,
		FALSE,
	},

	// DTC 3: throttle position system performance
	{
		FM_THROTTLE_POS_FAULT,//FM_FP_TEST3_E,
		{5,-5,0,10},
		{2, 3, 40},
		FM_PRIO_3_E,
		RDY_EGR_GRP,
		FM_FUN_NW_E,
		FM_MAX_ERR,
		TRUE,
		FALSE,
	},

	//DTC 4: engine coolant overtemp
	 {
		FM_ENG_COOLANT_OVERTEMP,//FM_FP_TEST4_E,
		{5,-5,0,10},
		{2, 3, 40},
		FM_PRIO_3_E,
		RDY_EGR_GRP,
		FM_FUN_NW_E,
		FM_MAX_ERR,
		TRUE,
		FALSE,
	},

	// DTC 5: control module internal performance
	{
		FM_CONTROL_MODULE_INTERNAL_FAULT,//FM_FP_TEST5_E,
		{5,-5,0,10},
		{2, 3, 40},
		FM_PRIO_3_E,
		RDY_EGR_GRP,
		FM_FUN_NW_E,
		FM_MAX_ERR,
		TRUE,
		FALSE,
	},

	// DTC 6: battery energy control module A mosfets
	{
		FM_BATT_ENERGY_CONTROL_A_FAULT,//FM_FP_TEST6_E,
		{5,-5,0,10},
		{2, 3, 40},
		FM_PRIO_3_E,
		RDY_EGR_GRP,
		FM_FUN_NW_E,
		FM_MAX_ERR,
		TRUE,
		FALSE,
	},

	 // DTC 7: Dummy DTC
	 {
		 FM_FP_TEST7_E,
		 {3,-3,0,10},
		 {0, 0, 30},
		 FM_PRIO_3_E,
		 RDY_EGR_GRP,
		 FM_FUN_NW_E,
		 FM_MAX_ERR,
		 FALSE,
		 FALSE,
	 },

	 // DTC 8: Dummy DTC
	{
		FM_FP_TEST8_E,
		{3,-3,0,10},
		{0, 0, 30},
		FM_PRIO_3_E,
		RDY_EGR_GRP,
		FM_FUN_NW_E,
		FM_MAX_ERR,
		FALSE,
		FALSE,
	},

	 // DTC 9: Dummy DTC
	 {
		FM_FP_TEST9_E,
		{3,-3,0,10},
		{0, 0, 30},
		FM_PRIO_3_E,
		RDY_EGR_GRP,
		FM_FUN_NW_E,
		FM_MAX_ERR,
		FALSE,
		FALSE,
	 },

	// DTC 10: Dummy DTC
	{
		FM_FP_TEST10_E,
		{3,-3,0,10},
		{0, 0, 30},
		FM_PRIO_3_E,
		RDY_EGR_GRP,
		FM_FUN_NW_E,
		FM_MAX_ERR,
		FALSE,
		FALSE,
	},
};

uint16_t RPM_N_u16 = 0;
