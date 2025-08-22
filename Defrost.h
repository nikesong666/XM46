
#ifndef _DEFROST_H
#define _DEFROST_H

#include "UserApp_Type.h"

typedef enum
{
	UNIT1 = 0,             
	UNIT2,                  
	NUMBER_OF_DEFROST        
} tDefrostId;
 
typedef struct
{
	bool Defrost_EnableStartUp;
	bool Defrost_StartRunFlag;
	bool FirstEnterDefrostFlag;
	FLOAT Defrost_A_Value;
	FLOAT Defrost_B_Value;
} tDefrostControl;

typedef struct
{
	SetTimerTypeDef Defrost_StartUp_Delay;
	SetTimerTypeDef Defrost_EndUp_Delay;
	SetTimerTypeDef Defrost_StartTime;
	SetTimerTypeDef Defrost_StopTime;
	SetTimerTypeDef Defrost_EnterTime;
	SetTimerTypeDef Defrost_ExitTime;
	SetTimerTypeDef Defrost_EfmCfm_ReStart;
} tDefrostConfig;


extern void DefrostInit(void);
extern bool GetDefrostUnitMinValue(tDefrostId Id, FLOAT * Def);
extern bool GetDefrostUnitMaxValue(tDefrostId Id, FLOAT * Def);
extern void DefrostProcess (void);
extern bool GetDefrostDefrost_EfmCfm_ReStart(tDefrostId Id);
extern bool GetDefrostUnitEnableStartUp(tDefrostId Id);
extern bool GetDefrostUnitStartRun(tDefrostId Id);


#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
