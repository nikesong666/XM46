#ifndef _ACDETECTION_H
#define _ACDETECTION_H

#include "UserApp_Type.h"
#include "FaultDetection.h"

typedef struct
{
	FunctionalState	Breaker;
	FunctionalState	Acd_In;
	FaultTypeDef	Posible_Fault;
	FaultTypeDef	Cofirm_Fault;

	
}AcDetectionTypeDef;


extern void ACDetectionInit (void);
extern void ACDetectionProcess (void);
extern void ACDetectionTimeManagement(void);
extern void UpdateACDetection(void);
extern void ResetACDetectionFaults(void);
extern bool ACDPossibleLost(void);
extern bool ACDLost(void);


#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
