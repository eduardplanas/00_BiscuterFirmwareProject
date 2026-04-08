/***************************************************************************************************
 *    FILENAME    : iso15031_serv02.h
 *
 *    DESCRIPTION : This file has the definition for all the configuration items.
 *
 *    AUTHOR      :
 *
 *    $Id         : $    
 *
 ***************************************************************************************************
 */
#ifndef _ISO15031_SERV02_H
#define _ISO15031_SERV02_H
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
extern UINT8 serv02_getsuppid(Serv_databuf_St_t* , UINT8 ,UINT8 );
extern OBD_Serv_resptype_En_t iso15031_serv02(Serv_databuf_St_t* );
extern UINT8 serv02_getdata(Serv_databuf_St_t*, UINT8);
extern UINT8 serv02_getmaxpid(void);
extern SINT8 serv02_getindex(UINT8);  

#endif
