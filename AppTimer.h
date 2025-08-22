#ifndef _APPTIMER_H
#define _APPTIMER_H

#include <rthw.h>
#include "UserApp_Type.h"

#define	SECONDSINONEMINUTE	60

typedef enum
{
	OFF = 0,
	ON = 0xFF
}DiagnosisState;

typedef struct
{
	BYTE 				Minutes;
	BYTE 				Seconds;
	FunctionalState	State;
}TimerTypeDef;

typedef struct
{
	DWORD baseLine;
	DWORD	TimeOut;          
}SetTimerTypeDef;


typedef struct
{
	TimerTypeDef				StandStill;
	TimerTypeDef				Running;
}TimingTypeDef;


extern void UpdateTimer(TimerTypeDef *Timer);
extern void InitTimer(TimerTypeDef *Timer,BYTE Minutes,BYTE Seconds);
extern bool TimeOutExpired(TimerTypeDef *Timer);
extern void DelayUs(unsigned long us);
extern void SetTimeout(SetTimerTypeDef *Timer,DWORD timeout);
extern DWORD GetTimeout(SetTimerTypeDef *Timer);
extern bool Expired (SetTimerTypeDef *Timer);

#endif
/***************************************************************************/
/** @} */ /*    End of file */
/***************************************************************************/
