/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <string.h>
#include <stdlib.h>
#include "UserApp_Include.h"

/*************************************************************************
**		Definition,Const																									**
*************************************************************************/

/*************************************************************************
**		Variable																													**
*************************************************************************/
static bool             		AcFail = false;
static AcDetectionTypeDef       AcFailDetection;
static DWORD					AcFaultTime;
static DWORD					AcRecovTime;

/*************************************************************************
**		Function																													**
*************************************************************************/
void ACDetectionInit (void);
void ACDetectionProcess (void);
void ACDetectionTimeManagement(void);
void UpdateACDetection(void);
void ResetACDetectionFaults(void);

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void ACDetectionLoadParameters (void);

/*************************************************************************
* Function Name	:	ACDetectionInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ACDetectionInit (void)
{	
	AcFail = false;

	ACDetectionLoadParameters();
	
	ResetACDetectionFaults();

}
/*************************************************************************
* Function Name	:	ACDetectionProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ACDetectionProcess (void)
{
	ACDetectionLoadParameters();
}

/*************************************************************************
* Function Name	:	ACDetectionTimeManagement
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ACDetectionTimeManagement(void)
{
	UpdateACDetection();
	if (AcFailDetection.Breaker == ENABLE && AcFailDetection.Acd_In==DISABLE)
	{
		SetAnalogFault(&AcFailDetection.Posible_Fault, AcFaultTime);
		SetAnalogFault(&AcFailDetection.Cofirm_Fault,  AcFaultTime*2);	
	}
	else
	{
		ResetAnalogFault(&AcFailDetection.Posible_Fault, AcRecovTime);
		ResetAnalogFault(&AcFailDetection.Cofirm_Fault,  AcRecovTime*2);	
	}
}
/*************************************************************************
* Function Name	:	UpdateACDetection
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void UpdateACDetection(void)
{
	AcFailDetection.Breaker = ENABLE;//GetDigitalInput(DI_MAIN_PWR_CB)?(ENABLE):(DISABLE);
	AcFailDetection.Acd_In  = (GetDigitalInput(DI_ACD_FBK) && 
													   GetDigitalInput(DI_ACD_CB)  && 
														 GetDigitalInput(DI_MAIN_PWR_CB))?(ENABLE):(DISABLE);
}
/*************************************************************************
* Function Name	:	ResetACDetectionFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ResetACDetectionFaults(void)
{
	ClearFaultCounters(&AcFailDetection.Posible_Fault);
	ClearFaultCounters(&AcFailDetection.Cofirm_Fault);
	ResetAnalogFault(&AcFailDetection.Posible_Fault, 0);
	ResetAnalogFault(&AcFailDetection.Cofirm_Fault,  0);
}

/*************************************************************************
* Function Name	:	ACDPossibleLost
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool ACDPossibleLost (void)
{
	return (AcFailDetection.Posible_Fault.Event);
}


/*************************************************************************
* Function Name	:	ACDLost
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool ACDLost (void)
{
	return (AcFailDetection.Cofirm_Fault.Event);
}

/*************************************************************************
* Function Name	:	ACDetectionLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ACDetectionLoadParameters (void)
{
	static bool ParmInited = false;

	if(ParamIsParamValueChange()||!ParmInited)
	{
		ParmInited = true;
		AcFaultTime = 5;
		AcRecovTime = 5;
	}
	
}
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
