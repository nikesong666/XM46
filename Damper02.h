
#ifndef _DAMPER02_H
#define _DAMPER02_H

#include "UserApp_Type.h"

typedef enum
{
	RETURN_DAMPER_1 = 0,      ///< Fresh air damper			
	RETURN_DAMPER_2,
	RETURN_DAMPER_3,
	RETURN_DAMPER_4,
	FRESH_DAMPER_1,
	FRESH_DAMPER_2,	
	EXHAUST_DAMPER,
	NUMBER_OF_DI_DAMPERS           ///< Number of outputs. Always last.
} tDIDamperTypes;

typedef struct
{
	bool Simulated;
	BYTE PreRequestDamperPosition;
	BYTE RequestDamperPosition;
	BYTE ActualPosition;
	FLOAT CurrentPosition;
} tDIDamperPostion;

typedef struct
{
	bool RAD1_open_fault;
	bool RAD2_open_fault;
	bool RAD1_close_fault;
	bool RAD2_close_fault;
	bool RAD3_open_fault;
	bool RAD4_open_fault;
	bool RAD3_close_fault;
	bool RAD4_close_fault;
	bool FAD1_open_fault;
	bool FAD1_close_fault;
	bool FAD2_open_fault;
	bool FAD2_close_fault;
	bool EXAD_open_fault;
	bool EXAD_close_fault;	
} tDIDamperAlarms;

typedef enum
{
	RAD1_FT = 0,      
	RAD2_FT, 
	RAD3_FT, 
	RAD4_FT,
	FAD1_FT, 
	FAD2_FT,
	EXAD_FT,
	NUMBER_OF_DI_DAMPER_ALARM,
} tDIDamperAlarmId;

typedef struct
{
	DWORD TimeoutOpen;
	DWORD TimeoutClose;
	DWORD	TimeoutChange;
	bool 	feedbackSelectedPositionLevel;			 
} tDIDamperConfig;

typedef struct
{
	bool outputOpen;
	bool outputClose;
} tDIDamperOutputs;

typedef struct
{
	SetTimerTypeDef 	timerMoving;
	bool	   					positionChangeRequested;
} tDIDamperControl;

extern void DIDamperInit (void);
extern void DIDamperProcess (void);
extern void DIDamperCalibration(void);
extern void DIDamperUpdateDamperActualPosition(tDIDamperTypes DamperType);
extern void DIDamperSetPosition (tDIDamperTypes DamperType,BYTE position);
extern void DIDamperSetPositionSimulation (tDIDamperTypes DamperType,bool Simulate,BYTE Position);
extern void DIDamperCalculateActualPosition(tDIDamperTypes DamperType);
extern BYTE DIDamperGetActualPosition(tDIDamperTypes DamperType);	
extern BYTE DIDamperGetDemandPosition(tDIDamperTypes DamperType);
extern DWORD DIDamperGetChangeCount(tDIDamperTypes DamperType);
extern bool DIDamperGetAlarms(tDIDamperAlarmId Id);
extern void DIDamperStartCalibration(void);
extern void DIDamperPeriodicTask (void);
//extern BYTE DIDamperGetOpenPecent(void);


#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
