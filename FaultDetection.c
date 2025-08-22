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


/*************************************************************************
**		Function																													**
*************************************************************************/
void ResetElementFault(InputTypeDef *Element,DWORD ResetSeconds);
void SetElementFault(InputTypeDef *Element,DWORD SetSeconds);
void SetElementPermanentFault(InputTypeDef *Element,DWORD SetCounter,DWORD LockFaultMinutes,DWORD LockFaultSeconds);
void SetElementPermanentFault_Switch(InputTypeDef *Element,DWORD SetCounter,DWORD LockFaultMinutes,DWORD LockFaultSeconds,WORD KeepFltSec);
void ClearFaultCounters(FaultTypeDef *Fault);
void ClearPermanetFaultCounters(PermanetFaultTypeDef *Fault);
void FBKFaultDetect (FunctionalState InhbVal,FunctionalState RefVal,FunctionalState Output,FunctionalState RealDO,InputTypeDef *FBK,InputTypeDef *NoFBK, DWORD Tick);
void SetAnalogFault(FaultTypeDef *Fault,DWORD SetSeconds);
void ResetAnalogFault(FaultTypeDef *Fault,DWORD ResetSeconds);

/*************************************************************************
* Function Name	:	ResetElementFault
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ResetElementFault(InputTypeDef *Element,DWORD ResetSeconds)
{
	// clean SET
	Element->Fault.Counter[SET] = 0;
		
	if( Element->Fault.Event)
	{
		Element->Fault.Counter[RESET]++;
	}
	if( Element->Fault.Counter[RESET] > ResetSeconds )
	{
		Element->Fault.Event					= DISABLE;
		Element->Fault.PreviousEvent	= DISABLE;
	}
}

/*************************************************************************
* Function Name	:	SetElementFault
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetElementFault(InputTypeDef *Element, DWORD SetSeconds)
{
	// clean RESET
	Element->Fault.Counter[RESET] = 0;
	
	if(!Element->Fault.Event)
	{
		Element->Fault.Counter[SET]++;
	}
		
	if( Element->Fault.Counter[SET] > SetSeconds )
	{
		Element->Fault.Event	= ENABLE;
	}
}

/*************************************************************************
* Function Name	:	SetElementPermanentFault
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetElementPermanentFault(InputTypeDef *Element,DWORD SetCounter,DWORD LockFaultMinutes,DWORD LockFaultSeconds)
{
	
	if(Element->Fault.Event & !Element->Fault.PreviousEvent)
	{

		Element->PermanetFault.Counter++;
		if( Element->PermanetFault.Counter >= SetCounter )
		{
			Element->PermanetFault.Event	= ENABLE;
		}

	}
	Element->Fault.PreviousEvent = Element->Fault.Event;
	if( Element->PermanetFault.Timer.State == DISABLE && (Element->PermanetFault.Event!= ENABLE))
	{
		Element->PermanetFault.Counter = 0;
	}
	
	if( Element->PermanetFault.Counter == 0 )
	{
		InitTimer(&Element->PermanetFault.Timer,LockFaultMinutes,LockFaultSeconds);
		
	}
}
/*************************************************************************
* Function Name	:	ClearFaultCounters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ClearFaultCounters(FaultTypeDef *Fault)
{
	// Clear the SET counter
	Fault->Counter[SET] = 0;
	// Clear the RESET counter
	Fault->Counter[RESET] = 0;
}

/*************************************************************************
* Function Name	:	ClearPermanetFaultCounters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ClearPermanetFaultCounters(PermanetFaultTypeDef *Fault)
{
	Fault->Counter = 0;
	Fault->Event = DISABLE;
}

/*************************************************************************
* Function Name	:	FBKFaultDetect
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void FBKFaultDetect (	FunctionalState InhbVal,
											FunctionalState RefVal,  
											FunctionalState Output,
											FunctionalState RealDO,	 
											InputTypeDef 	 *FBK,
											InputTypeDef 	 *NoFBK, 
											DWORD Tick)
{
	{
		if ((InhbVal)||(Output == DISABLE))
		{
			ResetElementFault(FBK, 0);
			ResetElementFault(NoFBK, 0);
		}	
		else
		{
			if(RealDO)
			{	
				ClearFaultCounters(&(NoFBK->Fault));
				
				if(RefVal && !FBK->Input)			
				{                                               
					if(	FBK->Fault.Counter[RESET] < 5) 
					{
						SetElementFault(FBK, Tick);
					}
				}
				else if(FBK->Fault.Counter[SET] < Tick)
				{
					ResetElementFault(FBK, Tick);
				}
			}
			else
			{
				ClearFaultCounters(&(FBK->Fault));
				if(FBK->Input)
				{
					if(	NoFBK->Fault.Counter[RESET] < 5) 
					{
						SetElementFault(NoFBK, Tick);
					}
				}
				else
				{                                               
					if(	NoFBK->Fault.Counter[SET] < 5) 
					{
						ResetElementFault(NoFBK, Tick);
					}
				}
			}
		}
	}
}

/*************************************************************************
* Function Name	:	FBKFaultDetect_Retry
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void FBKFaultDetect_Retry (FunctionalState InhbVal, 
													 FunctionalState RefVal,  
													 FunctionalState Output,
													 FunctionalState RealDO,	 
													 InputTypeDef 	 *FBK,
													 InputTypeDef 	 *NoFBK )
{

}

/*************************************************************************
* Function Name	:	SetAnalogFault
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetAnalogFault(FaultTypeDef *Fault,DWORD SetSeconds)
{
	// Reset the RESET counter
	Fault->Counter[RESET]	= 0;

	// Wait the enaught seconds to Set the Fault Event
	if( Fault->Counter[SET]++ > SetSeconds )
	{
		// Activate the Fault
		Fault->Event	= ENABLE;
	}
}

/*************************************************************************
* Function Name	:	ResetAnalogFault
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ResetAnalogFault(FaultTypeDef *Fault,DWORD ResetSeconds)
{
	// Reset the SET Counter
	Fault->Counter[SET] = 0;
	// Wait the enaught seconds to Reset the Fault Event
	if( Fault->Counter[RESET]++ > ResetSeconds )
		{
		// Deactivate the Fault
		Fault->Event	= DISABLE;
		}
}




/*******************(C)COPYRIGHT 2022 MERAK WX.		 *****END OF FILE****/


