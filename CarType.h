#ifndef _CARTYPE_H
#define _CARTYPE_H

#include "UserApp_Type.h"

typedef enum sCarType
{
	CAR_INVALID = 0, 
	MC1,  
	MP1,    
	MP2,
	MC2,
	NUMBER_OF_CAR_TYPES        
} tCarType;

typedef enum
{
	KLM1= 0,    
	KLM2,  
	KLM3,  
	KLM4,   
	NUMBER_OF_KLM   
} tKLM;


extern void CarTypeInit(void);
extern void CarTypeProcess(void);
extern tCarType GetCarNumber(void);
extern void Master_PLC_Process(void);
extern BYTE CarTypeGetKLM(tCarType cartype);
extern bool Get_PLC_Type(void);

#endif
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
