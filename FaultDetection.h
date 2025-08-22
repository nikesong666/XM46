
#ifndef _FAULTDETECTION_H
#define _FAULTDETECTION_H


#include "UserApp_Type.h"

#define	CONNECT		ENABLE
#define	DISCONNECT	DISABLE


typedef enum 
{
	COMPRESSOR_FEEDBACK						=	 0,
	COMPRESSOR_NOFEEDBACK					=	 1,
	COMPRESSOR_CIRCUITBREAKER			=	 2,
	COMPRESSOR_LOWPRESSURESWITCH	=	 3,
	COMPRESSOR_HIGHPRESSURESWITCH	=	 4,
//	COMPRESSOR_CRANKCASE				=	 5,
	COMPRESSOR_NO_CRANKCASE				=	 6,
	COMPRESSOR_CRANKCASE_CB				=	 7,
	CONDENSER_FEEDBACK						=	 8,
	CONDENSER_NOFEEDBACK					=	 9,
	CONDENSER_CIRCUITBREAKER			=	10,
	CONDENSER_KLIXON							=	11,
	CONDENSER_ANTIFREEZE					=	12,
	EVAPORATOR_FEEDBACK						=	13,
	EVAPORATOR_NOFEEDBACK					=	14,
	EVAPORATOR_CIRCUITBREAKER			=	15,
	EVAPORATOR_KLIXON							=	16,
	HEATER_FEEDBACK								=	17,
	HEATER_NOFEEDBACK							=	18,
	HEATER_CIRCUITBREAKER					=	19,
	HEATER_KLIXON									=	20,
	DAMPER_FEEDBACK								=	21,
	DAMPER_NOFEEDBACK							=	22,
	EXHAUST_AIRFLOW								=	23,
	EXHAUST_CIRCUITBREAKER				=	24,
	POWERSUPPLY_AUTOMODE					=	23,
	POWERSUPPLY_MANUALMODE				=	24,
	POWERSUPPLY_BS1								=	25,
	POWERSUPPLY_BN1								=	26,
	POWERSUPPLY_DAMPERS						=	27,
	POWERSUPPLY_TRANSFORMER				=	28,
	POWERSUPPLY_CONTROLLER_FAULTY	=	29,
	PRESSUREWAVES_TRAINLINE_FK		=	30,
	PRESSUREWAVES_TRAINLINE_NOFK	=	31,
	FRESHFAN_FEEDBACK							=	32,
	FRESHFAN_BREAKER							= 33, 
	FRESHFAN_KLIXON								= 34, 
	EVAPORATOR_FBK_STAR						= 35, 
	EVAPORATOR_FBK_DELTA					= 36, 
	EVAPORATOR_NOFBK_STAR					= 37, 
	EVAPORATOR_NOFBK_DELTA				= 38, 	
	EVAPORATOR_SPEED_SELECT				= 39, 

}InputElementsTypeDef;

typedef enum 
{ 			
	HVAC_FAULT	= 0,
	MVB_FAULT,
	NUMBER_TYPE_FAULT,
}SystemFaultTypeDef ;


typedef struct
{
	DWORD									Counter[2];
	FunctionalState				Event;
	FunctionalState				PreviousEvent;

} FaultTypeDef;
	
typedef struct
{
	DWORD						Counter;
	TimerTypeDef				Timer;
	FunctionalState				Event;
} PermanetFaultTypeDef;
	
typedef struct
{
	FunctionalState			Input;
	FaultTypeDef				Fault;
	PermanetFaultTypeDef		PermanetFault;
}InputTypeDef;


typedef struct
{
	FunctionalState 		Output;
	TimingTypeDef			Timing;
}OutputTypeDef;	
	

typedef struct
{
	FLOAT									Value;				// Valor real del sensor
	FLOAT									Gain;				// Ganancia del sensor
	FLOAT									Offset;				// Ajuste de offset del sensor
	FaultTypeDef					Fault;			// Averia del sensor
	FLOAT									FaultValue;			// Valor en caso de fallo de la sensor
	FunctionalState				Remote;				// Simulacion
	FLOAT									RemoteValue;		// Valor Simulado de la sensor
} AnalogSensorTypeDef;
						

extern void ResetElementFault(InputTypeDef *Element,DWORD ResetSeconds);
extern void SetElementFault(InputTypeDef *Element,DWORD SetSeconds);
extern void SetElementPermanentFault(InputTypeDef *Element,DWORD SetCounter,DWORD LockFaultMinutes,DWORD LockFaultSeconds);
extern void ClearFaultCounters(FaultTypeDef *Fault);
extern void ClearPermanetFaultCounters(PermanetFaultTypeDef *Fault);
extern void FBKFaultDetect (FunctionalState InhbVal,FunctionalState RefVal,FunctionalState Output,FunctionalState RealDO,InputTypeDef *FBK,InputTypeDef *NoFBK, DWORD Tick);
extern void FBKFaultDetect_Retry(FunctionalState InhbVal,FunctionalState RefVal,FunctionalState Output,FunctionalState RealDO,InputTypeDef *FBK,InputTypeDef *NoFBK);
extern void SetAnalogFault(FaultTypeDef *Fault,DWORD SetSeconds);
extern void ResetAnalogFault(FaultTypeDef *Fault,DWORD ResetSeconds);


#endif 
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/



