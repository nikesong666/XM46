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


/****************************************************************************
    Variables
****************************************************************************/
static InvTypeDef           EmgInv;
static SetTimerTypeDef		Nor2EmgDelay;
static SetTimerTypeDef		Emg2NorDelay;
static SetTimerTypeDef		EmgWaring;
static tEmgInvCmd 			EmgInv_Cmd_Req;
static BYTE  				EmgInvRetryCnt = 0;
static DWORD				EmgInvFBKFaultTime = 0;
static DWORD				EmgInvCBFaultTime = 0; 
static DWORD				EmgInvFBKRetryCount = 0;
static DWORD				EmgInvFBKRetryTime = 0;
static DWORD				EmgInvDisconectTime = 0;

/*************************************************************************
**		Function																													**
*************************************************************************/
void EmgInvInit (void);
void ResetEmgInvFaults(void);
void EmgInvProcess (void);
void SetEmgInvRequest (tEmgInvCmd request);
bool EmgInvGetAlarms(tEmgInvAlarmsID id);
void EmgInvTimeManagement(void);
bool EmgPrewaring(void);
/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void UpdateEmgInv(void);
static void EmgInvLoadParameters (void);
//static void EmgInvCmdUpdate(tSFMId id);
static void EmgInvCircuitBreakerFaults(void);

/*************************************************************************
* Function Name	:	EmgInvInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void EmgInvInit (void)
{


	EmgInvLoadParameters();

	EmgInv.NewState = DISABLE;
	EmgInv.Command.Output = DISABLE;
	ClearFaultCounters(&EmgInv.FaultFbk.Fault);
	ClearPermanetFaultCounters(&EmgInv.FaultFbk.PermanetFault);
	ClearFaultCounters(&EmgInv.CircuitBreaker.Fault);
	
	SetTimeout(&Nor2EmgDelay,  0);
    SetTimeout(&Emg2NorDelay,  0);
	SetTimeout(&EmgWaring,     (45*60*1000));		
}
/*************************************************************************
* Function Name	:	ResetEmgInvFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ResetEmgInvFaults (void)
{
	ClearFaultCounters(&EmgInv.RunFbk.Fault);
	ClearFaultCounters(&EmgInv.FaultFbk.Fault);
	ClearPermanetFaultCounters(&EmgInv.RunFbk.PermanetFault);
			
	ResetElementFault(&EmgInv.RunFbk,0);
	ResetElementFault(&EmgInv.FaultFbk,0);
}

/*************************************************************************
* Function Name	:	EmgInvProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void EmgInvProcess(void)
{
	EmgInvLoadParameters();

	switch (EmgInv_Cmd_Req)
	{
	case EMG_OFF:
	default:
		if(Expired(&Emg2NorDelay))
		{
			EmgInv.Command.Output = DISABLE;
		}
        SetTimeout( &Nor2EmgDelay, 5000);
		break;

	case EMG_ON:
        if(GetDigitalInput(DI_UNIT1_EFM1_FBK) && GetDigitalInput(DI_UNIT1_EFM1_FBK))
        {
            SetTimeout( &Nor2EmgDelay, 5000);
        }
		if(Expired(&Nor2EmgDelay))
		{
			EmgInv.Command.Output = ENABLE;		
		}
		break;
	}  
}

/*************************************************************************
* Function Name	:	SetEmgInvRequest
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetEmgInvRequest(tEmgInvCmd request)
{
	//EmgInvCmdUpdate(id);
	
	if (request >= NUMBER_OF_EMGINV_SPEED) 
	{
		request = EMG_OFF;
	}
	EmgInv_Cmd_Req = request;
}

/*************************************************************************
* Function Name	:	EmgInvGetAlarms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool EmgInvGetAlarms(tEmgInvAlarmsID id)
{
	switch (id)
	{
		case EMGINV_CB:
			return (EmgInv.CircuitBreaker.Fault.Event?(true):(false));	
		case INV_FB_Flt:
			return (EmgInv.RunFbk.Fault.Event?(true):(false));	
		case INV_FB_LOCK_FLT:
			return (EmgInv.RunFbk.PermanetFault.Event?(true):(false));	
		default:
			return false;
	}
}

/*************************************************************************
* Function Name	:	EmgInvGetAlarms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool EmgPrewaring(void)
{
	return(Expired(&EmgWaring));
}

/*************************************************************************
* Function Name	:	EmgInvTimeManagement
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void EmgInvTimeManagement(void)
{	
	FunctionalState Inb;
	
	UpdateEmgInv();	
		
	if(FaultReset()!=DISABLE)
	{
		ResetEmgInvFaults();
	}
	else
	{
		EmgInvCircuitBreakerFaults();
		
		if(EmgInv.CircuitBreaker.Input )
		{
			Inb = DISABLE;
		}
		else
		{
			Inb = ENABLE;
		}
		FBKFaultDetect(Inb, ENABLE, EmgInv.Command.Output, EmgInv.RealDO, &EmgInv.RunFbk, &EmgInv.NoRunFbk, EmgInvFBKFaultTime);
		SetElementPermanentFault(&EmgInv.RunFbk, EmgInvFBKRetryCount, EmgInvFBKRetryTime, 0);	
		UpdateTimer(&EmgInv.RunFbk.PermanetFault.Timer);
		
		if(!GetDigitalOutput(DO_EMGINV_START))
		{
			SetTimeout(&EmgWaring,     (45*60*1000));
		}
	}
	
}

/*************************************************************************
* Function Name	:	UpdateEmgInv
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void UpdateEmgInv(void)
{
	static bool Cmd = {false};
	EmgInv.CircuitBreaker.Input 	  = ((GetDigitalInput(DI_INV_CB)== true)?(ENABLE):(DISABLE));
	EmgInv.RunFbk.Input     = ((GetDigitalInput(DI_UNIT1_EMGINV_FLT)== false)?(ENABLE):(DISABLE));
	EmgInv.NoRunFbk.Input   = ((GetDigitalInput(DI_UNIT1_EMGINV_FBK)== true)?(DISABLE):(ENABLE));
	EmgInv.FaultFbk.Input   = ((GetDigitalInput(DI_UNIT1_EMGINV_FBK)== false)?(ENABLE):(DISABLE));  
	
	Cmd= EmgInv.Command.Output;
	
	if(EmgInv.RunFbk.Fault.Event && !EmgInv.RunFbk.PermanetFault.Event)
	{
		EmgInvRetryCnt++;
			
		if(EmgInvRetryCnt<EmgInvDisconectTime)
		{
			Cmd = false;
		}
		else
		{
			ResetElementFault(&EmgInv.RunFbk,0);	
			EmgInvRetryCnt = 0;
		}
	}
	else
	{	
		Cmd = EmgInv.Command.Output;
	}
	
	SetDigitalOutput(DO_EMGINV_START,  	 Cmd);	
	EmgInv.RealDO = ((GetDigitalOutput(DO_EMGINV_START)== true)? (ENABLE):(DISABLE));
		
}
/*************************************************************************
* Function Name	:	EmgInvLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void EmgInvLoadParameters(void)
{
	static bool ParmInited = false;

	if(ParamIsParamValueChange()||!ParmInited)
	{
		ParmInited = true;
	
		EmgInvFBKFaultTime = 30;   //INV feedback 
		EmgInvCBFaultTime = 10; 
		EmgInvFBKRetryCount = 3;
		EmgInvFBKRetryTime = 10;
		EmgInvDisconectTime = 10;
	}	
}

/*************************************************************************
* Function Name	:	EmgInvCircuitBreakerFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void EmgInvCircuitBreakerFaults(void)
{

	if(EmgInv.CircuitBreaker.Input == DISABLE )
	{
		SetElementFault(&EmgInv.CircuitBreaker, EmgInvCBFaultTime);
	}
	else
	{
		ResetElementFault(&EmgInv.CircuitBreaker,5);
	}
	
}

//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
