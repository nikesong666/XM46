/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include "drv_led.h"
#include "UserApp_Include.h"

/*************************************************************************
**		Function																													**
*************************************************************************/
void UserApp_Main(void);

/*************************************************************************
* Function Name	:	UserApp_Main
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void UserApp_Main(void)
{
	static bool InitOnceFlag = false;
	static bool LED_OK_Blink = false;
	static WORD uappStartDelay = 700;		///<  N * 10ms 
	
	extern int ftpd_start(void);
	
	//识别DI，车辆识别码
	if(uappStartDelay > 0)
	{
		AppIOProcess();
		uappStartDelay--;
		Master_PLC_Process();
		return;
	}

	if(InitOnceFlag == false)
	{
		InitOnceFlag = true;
		
		CarTypeInit();
		///< ftp func start;
		ftpd_start();	
		AppIOProcess();		
		CarTypeProcess();
		if(Get_PLC_Type())
		{
			init_Can_Comm(0);
			SetHMIAddr(1);
			MVBInit();
		}
		else
		{
			init_Can_Comm(1);
			SetHMIAddr(2);	
			//MVBInit();
		}

		App_Init();
	}
	
	CarTypeProcess();
	
	// 10ms process
	AppIOProcess();
	HMIProcess();

	if(GetTaskEvery50msActive())
	{
		ClearTaskEvery50ms();
		MVBPeriodicTask50ms();	
	}
	
	if(GetTaskEvery100msActive())
	{
		ClearTaskEvery100ms();
		if(Get_PLC_Type())
    	{
			MVBInterfaceProcess();
		}
		App_Process_100ms();	
	}
	if(GetTaskEvery200msActive())
	{
		ClearTaskEvery200ms();
	}
	if(GetTaskEvery500msActive())
	{
		ClearTaskEvery500ms();
		LED_OK_Blink = !LED_OK_Blink;
		if(LED_OK_Blink)
		{
			hw_drv_set_led_ctl("OK",LED_RUN_MODE_ON, 0);
		}
		else
		{
			hw_drv_set_led_ctl("OK",LED_RUN_MODE_OFF, 0);
		}
	}

	if(GetTaskEvery1secActive())
	{
		ClearTaskEvery1sec();
		MVBPeriodicTask();
		App_Process_1s();
	}
	
	if(GetTaskEvery2secActive())
	{
		ClearTaskEvery2sec();
	}
}

//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/



