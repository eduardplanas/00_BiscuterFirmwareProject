/***************************************************************************************************
 *    FILENAME    : iso15031_serv09.h
 *
 *    DESCRIPTION : This file contains the EOBD Service functions  
 *
 *    AUTHOR      :
 *
 *    $Id         : $    
 *
 ***************************************************************************************************
 */
#ifndef _ISO15031_SERV09_H
#define _ISO15031_SERV09_H
 /*
 **************************************************************************************************
 *    Includes
 **************************************************************************************************
 */
 
#include "obd_session.h"

 /*
 **************************************************************************************************
 *    Functions Prototype
 **************************************************************************************************
 */
extern SINT8 serv09_getsuppid(Serv_databuf_St_t* ,UINT8 ,UINT8 );
extern OBD_Serv_resptype_En_t iso15031_serv09(Serv_databuf_St_t* );
extern UINT8  serv09_getdata(Serv_databuf_St_t*, UINT8);
extern UINT8  serv09_getmaxpid(void);
extern SINT8  serv09_getindex(UINT8); 

#endif
