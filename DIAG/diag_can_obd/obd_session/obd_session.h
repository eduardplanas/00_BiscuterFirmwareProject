/***************************************************************************************************
 *    FILENAME    : service_distributer.h
 *
 *    DESCRIPTION : This file contains the EOBD Service distibuter structures
 *                  and other declarations.
 *
 *    AUTHOR      :
 *
 *    $Id         : $
 *
 ***************************************************************************************************
 */
#ifndef _SERVICE_DISTRIBUTER_H
#define _SERVICE_DISTRIBUTER_H
/*
 **************************************************************************************************
 *    Includes
 **************************************************************************************************
 */

// #include "diag_typedefs.h"
#include "app_typedef.h"
#include "diag_sys_conf.h"
#if(TRUE == DIAG_CONF_CANTP_SUPPORTED)
	#include "i15765.h"
#endif
/*
 **************************************************************************************************
 *    Defines
 **************************************************************************************************
 */
// Index for SID starting place in the received data buffer
#define SID_INDEX  0
// Index for PID starting place in the received data buffer
#define PID_INDEX  SID_INDEX+1
//
//#define RESPCODE_INDEX 0

/*
 **************************************************************************************************
 *    Enum
 **************************************************************************************************
 */
typedef enum
{
    OBD_SERV_RESP_UNKNOWN_E = 0, // Unkown response
    OBD_SERV_RESP_POS_E ,        // Positive response
    OBD_SERV_RESP_NEG_E,         // Negative response
    OBD_SERV_RESP_NORESP_E,      // No response
    OBD_SERV_RESP_WAITPEND_E     // Wait response
}OBD_Serv_resptype_En_t;
/*
 **************************************************************************************************
 *    Structures
 **************************************************************************************************
 */
/**
Prototype for structure passed to the services
*/
#pragma pack 4		/*#pragma pack(push, 4)*/
typedef struct
{
	UINT8* RxBuff_pu8;       // Pointer to the RX data buffer
	UINT8* TxBuff_pu8;       // Pointer to the TX data buffer
    UINT16 numbytes_req_u16;  // Number of bytes in the request. Filled by the network layer (copy of bufferlength_u16)
    UINT16 numbytes_resp_u16; // Number of bytes in the response. Filled by the calling service
}Serv_databuf_St_t;
#pragma pack           /*#pragma pack(pop*/

/**
     Service distributer table
*/
typedef const struct
{
    UINT8  sid_u8;                     // Service identifier
    void (*ServiceInit_Fptr_t) (void); // Call back function to the init function called from service distributer init
    OBD_Serv_resptype_En_t (*Service_Fptr_t) (Serv_databuf_St_t*);// Call back function to for the service
    // Note additional entries can be added to this structure to cater to other diagnostic protocol

}ServiceDistOBD_St_t;

/*
**************************************************************************************************
*    Functions Prototypes
**************************************************************************************************
*/
extern void ServDistOBD_init (void);
extern void obd_session_proc_5ms(void);

#endif
