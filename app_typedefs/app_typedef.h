/***************************************************************************************************
 *    FILENAME    : app_typedefs.h
 *
 *    DESCRIPTION : File declares type definitions for Diagnostic stacks. 
 *
 *    $Id         : $    
 *
 ***************************************************************************************************
 * Revision history
 * 
 * Ver Author       Date        Description
 * 1   Sloki             25/09/2017
 ***************************************************************************************************
*/

#ifndef _APP_TYPEDEFS_H_
#define _APP_TYPEDEFS_H_
/************************** PRE-PROCESSOR DIRECTIVES *************************/

#include <stdint.h>
#include <stdbool.h>
//#include "vcu_conf.h"
#include"r_cg_macrodriver.h"


#ifndef __TYPEDEF__
    // typedef unsigned char         bool;
    // typedef signed char           int8_t;
    // typedef unsigned char         uint8_t;
    // typedef signed short          int16_t;
    // typedef unsigned short        uint16_t;
    // typedef signed long           int32_t;
    // typedef unsigned long         uint32_t;
    // typedef signed long long      int64_t;
    // typedef unsigned long long    uint64_t;
    // typedef unsigned short        MD_STATUS;
    #define __TYPEDEF__
#endif

// typedef		int8_t			SINT8;
// typedef		uint8_t	        UINT8;  
// typedef		uint16_t	    UINT16;
// typedef		int16_t			SINT16;
// typedef		uint32_t        UINT32;
// typedef		int32_t 		SINT32;
// //typedef     	uint64_t        	UINT64;
// typedef unsigned char         bool; 

//#define 	NULL		0
#ifndef NULL
	#define NULL 0L
#endif /* NULL */

/**/

// typedef unsigned long long  U6;

#define MASK_1BIT   (0x01)
#define MASK_2BIT   (0x03)
#define MASK_3BIT   (0x07)
#define MASK_4BIT   (0x0F)
#define MASK_5BIT   (0x1F)
#define MASK_6BIT   (0x3F)
#define MASK_7BIT   (0x7F)
#define MASK_8BIT   (0xFF)

#define SHIFT_1BIT   (0x01)
#define SHIFT_2BIT   (0x02)
#define SHIFT_3BIT   (0x03)
#define SHIFT_4BIT   (0x04)
#define SHIFT_5BIT   (0x05)
#define SHIFT_6BIT   (0x06)
#define SHIFT_7BIT   (0x07)
#define SHIFT_8BIT   (0x08)




#define ZERO                (0U)
#define ONE                 (1U)
#define TWO                 (2U)
#define THREE               (3U)
#define FOUR                (4U)
#define FIVE                (5U)
#define SIX                 (6U)
#define SEVEN               (7U)
#define EIGHT               (8U)
#define NINE                (9U)
#define TEN                 (10U)
#define FOURTY              (40U) 
#endif


#define _1000MS 1000
#define _2000MS 2000
#define _3000MS 3000
#define _4000MS 4000
#define _5000MS 5000
/* *****************************************************************************
 End of File
 */



