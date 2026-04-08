/***************************************************************************************************
 *    FILENAME    :  fmdtc_conf.c
 *
 *    DESCRIPTION : File contains the configuration table for DTC values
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

#include "fmdtc_conf.h"
#if (TRUE == FM_UDS_SUPPORTED)

/*
 **************************************************************************************************
 *    "CONFIGURATION DATA TO BE FILLED BY APPLICATION USER"
 *     Mapping of the DTC to Fault Paths for each Error types
 **************************************************************************************************
 */
const uint32_t DTCMappingTable_UDS_aSt[NUM_OF_FAULTPATHS_E][MAX_NUM_ERROR_TYPES - 1] =
{
/*    Fault         Error           DTC Value
      Labels,       type,           (24bit)
*/
//   MAX_ERR,     MIN_ERR,   SIG_ERR,   NPL_ERR,   FER_ERR     			/* Index - DTC Name			*/
    {0x0000      ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	00 - FM_FP_TEST1_E		*/
    {0x0000      ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	01 - FM_FP_TEST2_E  	*/
    {0x0000      ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	02 - FM_FP_TEST3_E   	*/
    {0x0000      ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	03 - FM_FP_TEST4_E  	*/
    {0x0000      ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	04 - FM_FP_TEST5_E   	*/
    {0x0000      ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	05 - FM_FP_TEST6_E      */
    {0xC40181    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	06 - FM_FP_TEST7_E      */
    {0xC42481    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	07 - FM_FP_TEST8_E      */
    {0xC40281    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	08 - FM_FP_TEST9_E      */
    {0xD30908    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	09 - FM_FP_TEST10_E     */

/* Note addition of DTC will require removing Default DTC masking */

};

#endif

#if (TRUE == FM_OBD_SUPPORTED)

 const uint16_t  DTCMappingTable_OBD_aSt[NUM_OF_FAULTPATHS_E][MAX_NUM_ERROR_TYPES-1] =
{
/*    Fault         Error           DTC Value
      Labels,       type,           (24bit)
*/
//   MAX_ERR,     MIN_ERR,   SIG_ERR,   NPL_ERR,   FER_ERR     			/* Index - DTC Name					*/
    {0xC110    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	00 - U0110: Lost communication with drive motor control module */
    {0xC111    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	01 - U0111: Lost communication with battery  	               */
    {0x0120    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	02 - P0120: Throttle position system performance   	           */
    {0x1258    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	03 - P1258: Engine coolant over temperature  	               */
    {0x0606    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	04 - P0606: control module internal performance            	   */
    {0x1122    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	05 - P1122: battery energy control module A mosfets            */
    {0x0000    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	06 - FM_FP_TEST7_E          	*/
    {0x0000    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	07 - FM_FP_TEST8_E             	*/
    {0x0000    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	08 - FM_FP_TEST9_E              */
    {0x0000    ,0x0000    ,0x0000    ,0x0000    ,0x0000    },			/*	09 - FM_FP_TEST10_E         	*/

/* Note addition of DTC will require removing Default DTC masking */

};

#endif
