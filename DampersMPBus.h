
#ifndef _DAMPERSMPBUS_H
#define _DAMPERSMPBUS_H

#include "UserApp_Type.h"

#define ONETHIRD_PECEND (33)
#define TWOTHIRD_PECEND (66)
#define THREETHIRD_PECEND (100)

typedef enum
{
	FRESH_MP11_DAMPER = 0, 
	FRESH_MP12_DAMPER,
	FRESH_MP13_DAMPER,
	FRESH_MP14_DAMPER,
	FRESH_MP21_DAMPER,  
	FRESH_MP22_DAMPER,
	FRESH_MP23_DAMPER,
	FRESH_MP24_DAMPER,
	NUMBER_OF_MP_DAMPERS
} tMpDamperTypes;

typedef enum
{
	UNIT1_FRESH_DAMPER = 0, 
	UNIT2_FRESH_DAMPER,
	NUMBER_OF_UNIT_FRESH_DAMPERS
} tUnitMpDamper;

typedef struct
{
	bool FreshDamper11_fault;
	bool FreshDamper12_fault;
	bool FreshDamper13_fault;
	bool FreshDamper14_fault;
	bool FreshDamper21_fault;
	bool FreshDamper22_fault;
	bool FreshDamper23_fault;
	bool FreshDamper24_fault;
} tMpDamperAlarms;

typedef enum
{
	FD11_FT = 0,      
	FD12_FT, 
	FD13_FT, 
	FD14_FT,
	FD21_FT,   
	FD22_FT, 
	FD23_FT, 
	FD24_FT,
	NUMBER_OF_MPDAMPER_ALARM,
} tMpDamperAlarmId;

extern void MpDamperInit (void);
extern void MpDamperProcess (void);
extern void MpDamperSetPosition(tMpDamperTypes DamperType, BYTE position);
extern void MpDamperSetSimulation(tMpDamperTypes DamperType, bool status,BYTE position);
extern BYTE MpDamperGetDemandPosition(tMpDamperTypes DamperType);
extern BYTE MpDamperGetActualPosition(tMpDamperTypes DamperType);
extern BYTE MpDamperRegulate(tMpDamperTypes DamperType);
extern bool MpDamperGetAlarms(tMpDamperAlarmId Id);
extern DWORD MpDamperGetChangeCount(tUnitMpDamper UnitDamper);
extern BYTE MpDamperGetOpenPecent(BYTE i);


#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
