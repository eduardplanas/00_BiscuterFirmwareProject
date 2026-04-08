/***************************************************************************************************
 *    FILENAME    : iso15031_serv01.h
 *
 *    DESCRIPTION : This file has the definition for all the configuration items.
 *
 *    AUTHOR      :
 *
 *    $Id         : $    
 *
 ***************************************************************************************************
 */
#ifndef _ISO15031_SERV01_H
#define _ISO15031_SERV01_H
/*
 **************************************************************************************************
 *    Includes
 **************************************************************************************************
 */
#include "obd_session.h"

/*
 **************************************************************************************************
 *    Function prototypes
 **************************************************************************************************
 */
extern UINT8 serv01_getsuppid(Serv_databuf_St_t* databuffer_pu8,UINT8 pid_au8,UINT8 maxpid_u8);
extern OBD_Serv_resptype_En_t iso15031_serv01(Serv_databuf_St_t* );
extern UINT8  serv01_getdata(Serv_databuf_St_t*, UINT8);
extern UINT8  serv01_getmaxpid(void);
extern SINT8 serv01_getindex(UINT8 );

#endif
