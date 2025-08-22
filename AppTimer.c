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
#define  U32_MAX_VALUE      0xFFFFFFFF
#define  U8_MAX_TIMES       32


/*************************************************************************
**		Variable																													**
*************************************************************************/


/*************************************************************************
**		Function																													**
*************************************************************************/
void InitTimer(TimerTypeDef *Timer,BYTE Minutes,BYTE Seconds);
void UpdateTimer(TimerTypeDef *Timer);
bool TimeOutExpired(TimerTypeDef *Timer);
void DelayUs(unsigned long us);
extern void SetTimeout(SetTimerTypeDef *sTimer,DWORD timeout);
extern DWORD GetTimeout(SetTimerTypeDef *sTimer);
extern bool Expired(SetTimerTypeDef *sTimer);
/*************************************************************************
* Function Name	:	UpdateTimer
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void UpdateTimer(TimerTypeDef *Timer)
{
	if (Timer->State == ENABLE)
	{
		if ((Timer->Seconds == 0) && (Timer->Minutes == 0 ))
		{
			Timer->State = DISABLE;
		}
		else
		{
			Timer->Seconds--;
			switch (Timer->Seconds)
			{
				case 0:
					if (Timer->Minutes == 0)
					{
						Timer->State = DISABLE;
					}
					break;
				case 0xFF:
					Timer->Seconds=59;
					Timer->Minutes--;
					break;

				default:

					break;
			}
		}
	}
}

/*************************************************************************
* Function Name	:	InitTimer
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void InitTimer(TimerTypeDef *Timer,BYTE Minutes,BYTE Seconds)
{
	Timer->Minutes = Minutes;
	Timer->Seconds = Seconds;
	Timer->State = ENABLE;
	
	if((Minutes == 0 ) & ( Seconds == 0 ))
	{
		Timer->State = DISABLE;
	}
}

/*************************************************************************
* Function Name	:	TimeOutExpired
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool TimeOutExpired(TimerTypeDef *Timer)
{
		return false;
}

/*************************************************************************
* Function Name	:	DelayUs
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DelayUs(unsigned long us)
{
	while (us--)
	{
		__nop();
	}
}

/*************************************************************************
* Function Name	:	SetTimeout
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetTimeout(SetTimerTypeDef *sTimer,DWORD u32cnt)
{
	sTimer->baseLine = rt_tick_get();
	sTimer->TimeOut = u32cnt;

	return;	
}
/*************************************************************************
* Function Name	:	GetTimeout
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
DWORD GetTimeout(SetTimerTypeDef *sTimer)
{
	DWORD u32Ticks = 0;

	u32Ticks = rt_tick_get();

	if (u32Ticks >= sTimer->baseLine)
	{
		u32Ticks = u32Ticks - sTimer->baseLine;
		if(sTimer->TimeOut >= u32Ticks)
		{
			u32Ticks = sTimer->TimeOut - u32Ticks;
		}
		else
		{
			u32Ticks = 0;
		}
	}
	else
	{
		u32Ticks = (U32_MAX_VALUE - sTimer->baseLine) + u32Ticks;
		if(sTimer->TimeOut >= u32Ticks)
		{
			u32Ticks = sTimer->TimeOut - u32Ticks;
		}
		else
		{
			u32Ticks = 0;
		}
	}

	return (u32Ticks);	
}
/*************************************************************************
* Function Name	:	Expired
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool Expired(SetTimerTypeDef *sTimer)
{
	DWORD u32Ticks = 0;

	u32Ticks = rt_tick_get();

	if(u32Ticks >= u32Ticks - sTimer->baseLine)
	{
		u32Ticks = u32Ticks - sTimer->baseLine;
	}
	else
	{
		u32Ticks = (U32_MAX_VALUE - sTimer->baseLine) + u32Ticks;
	}

	if(u32Ticks >= sTimer->TimeOut)
	{
		return (true);
	}
	else
	{
		return (false);	
	}
}

/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
