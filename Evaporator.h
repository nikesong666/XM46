
#ifndef _EVAPORATOR_H
#define _EVAPORATOR_H

#include "UserApp_Type.h"
#include "FaultDetection.h"


typedef enum
{
	EFM_STOP = 0,                   ///< Command the evaporator to stop
	EFM_EMER,//Emer
	EFM_NORMAL,//Normal                ///< Command the evaporator to run at high speed
	NUMBER_OF_EFM_SPEED      ///< Number of speed levels. Always last.
} tEvapSpeed;

typedef enum
{
	SFM1_CB = 0,
	SFM2_CB,
	SFM1_OT,
	SFM2_OT,
	SFM1_FBK_NORM,
	SFM1_FBK_EMG,
	SFM2_FBK_NORM,
	SFM2_FBK_EMG,
	INV_Flt,
	SFM1_NMOR_FBK_LOCK,
	SFM1_EMG_FBK_LOCK,
	SFM2_NMOR_FBK_LOCK,
	SFM2_EMG_FBK_LOCK,
	SFM1_ANY_FLT,
	SFM2_ANY_FLT,
	NUMBER_OF_EFM_ALM
} tEvapAlarmsID;

typedef enum
{
	SFM1 = 0,				
	SFM2,
	NUMBER_OF_SFM       
} tSFMId;

typedef enum
{
	NORM = 0,					
	EMER,
	NUMBER_OF_SPEED       
} tSPDId;

typedef struct
{
	OutputTypeDef			Command[NUMBER_OF_SPEED];   //0 Normal; 1 Emer
	InputTypeDef			Feedback[NUMBER_OF_SPEED];
	InputTypeDef			ConnectorFBK[NUMBER_OF_SPEED]; 
	InputTypeDef			NoConnectorFBK[NUMBER_OF_SPEED]; 
	InputTypeDef			CircuitBreaker;
	InputTypeDef			Thermostat ;
	FunctionalState			NewState[NUMBER_OF_SPEED];
	FunctionalState			RealDO[NUMBER_OF_SPEED];
} EvaporatorTypeDef;


extern void EvaporatorInit (void);
extern void ResetEvaporatorFaults(void);
extern void EvaporatorProcess (void);
extern void SetEvapSpeedRequest (tSFMId id,tEvapSpeed request);
extern bool EvapGetAlarms(tEvapAlarmsID id);
extern bool EvaporatorAllow_CM_AH_Run(tSFMId id);
extern void EvaporatorTimeManagement(void);
extern void EvaporatorSimRequest (tSFMId id,bool En, WORD Freq);
extern void EvaporatorGetInvCmd(tSFMId id,WORD * Freq,WORD * Comd);
extern WORD GetEvaporatorCmdFreq(tSFMId Id);



#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
