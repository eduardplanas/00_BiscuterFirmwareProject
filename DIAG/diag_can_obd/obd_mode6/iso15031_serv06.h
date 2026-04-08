/***************************************************************************************************
 *    FILENAME    : iso15031_serv06.h
 *
 *    DESCRIPTION : This file contains the EOBD Service06 function prototypes. 
 *
 *    AUTHOR      :
 *
 *    $Id         : $    
 *
 ***************************************************************************************************
 */
#ifndef _ISO15031_SERV06_H
#define _ISO15031_SERV06_H
 /*
 **************************************************************************************************
 *    Includes
 **************************************************************************************************
 */
#include "obd_session.h"
/*
 **************************************************************************************************
 *    Enums
 **************************************************************************************************
 */
// Enums for EGR valve and EGR offset.
typedef enum
{
    MID_EGRVALVE_E = 0,
    MID_EGROFFSET_E,
    MAX_MID_E
}Mid_En_t;

 /*
 **************************************************************************************************
 *    Functions Prototype
 **************************************************************************************************
 */
extern SINT8 serv06_getsupMid(Serv_databuf_St_t* , UINT8 ,UINT8);
extern OBD_Serv_resptype_En_t iso15031_serv06(Serv_databuf_St_t* );
extern UINT8 serv06_getdata(Serv_databuf_St_t*, UINT8);
extern UINT8 serv06_getmaxMid(void);
extern SINT8 serv06_getindex(UINT8);
extern void  serv06_clr_rslt();
extern void  serv06_reportrslt(Mid_En_t);
extern void  serv06_storerslt(UINT32 ,UINT8);
extern void  serv06_init();

#endif
