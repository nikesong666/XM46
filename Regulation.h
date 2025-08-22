#ifndef _REGULATION_H
#define _REGULATION_H

#include "UserApp_Type.h"

typedef enum
{
	HVAC_COOLING_UNIT = 0,           ///< HVAC compressor
	NUMBER_OF_POW_ELEMENTS          ///< Number of power elements. Always last.
} tPowerElementId;


typedef enum
{
	SDOWN_REGION = 0,
	DOWN_REGION,
	KEEP_REGION,
	UP_REGION,
	SUP_REGION 
} tRegion;

extern void RegulationInit (void);
extern void RegulationProcess (void);
extern void Process_ElementsPower (void);
extern BYTE GetElementPower(tPowerElementId id);
extern bool pcmonitor_regulation_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut);
extern bool Get_forcedSetpoint_Flag(void);
extern FLOAT Get_forcedSetpoint(void);

#endif
//}    
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
