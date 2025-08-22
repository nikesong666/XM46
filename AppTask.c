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
#define PERIODIC_TASK_TIMER    10   //5ms tick

/****************************************************************************
    Variables
****************************************************************************/
volatile static bool taskEvery10ms = false;
volatile static bool taskEvery50ms = false;
volatile static bool taskEvery100ms = false;
volatile static bool taskEvery200ms = false;
volatile static bool taskEvery500ms = false;
volatile static bool taskEvery1sec = false;
volatile static bool taskEvery2sec = false;

/*************************************************************************
**		Function																													**
*************************************************************************/
void UserApp_PeriodicTask(void);
bool GetTaskEvery10msActive(void);
bool GetTaskEvery50msActive(void);
bool GetTaskEvery100msActive(void); 
bool GetTaskEvery200msActive(void); 
bool GetTaskEvery500msActive(void); 
bool GetTaskEvery1secActive(void); 
bool GetTaskEvery2secActive(void); 
void ClearTaskEvery10ms(void);
void ClearTaskEvery50ms(void);
void ClearTaskEvery100ms(void);
void ClearTaskEvery200ms(void);
void ClearTaskEvery500ms(void);
void ClearTaskEvery1sec(void);
void ClearTaskEvery2sec(void);

/*************************************************************************
* Function Name	:	UserApp_PeriodicTask
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void UserApp_PeriodicTask(void)
{
//	static BYTE counter10ms = 0;
	static BYTE counter50ms = 0;
	static BYTE counter100ms = 0;
	static BYTE counter200ms = 0;
	static BYTE counter500ms = 0;
	static BYTE counter1sec = 0;
	static WORD counter2sec = 0;

	// 10ms periodic task
//	if (counter10ms >= (10/PERIODIC_TASK_TIMER)-1)
//	{
//		counter10ms = 0;
//		taskEvery10ms = true;
//	}
//	else
//	{
//		counter10ms++;
//	}
	// 50ms periodic task
	if (counter50ms >= (50/PERIODIC_TASK_TIMER)-1)
	{
		counter50ms = 0;
		taskEvery50ms = true;
	}
	else
	{
		counter50ms++;
	}

	// 100ms periodic task
	if (counter100ms >= (100/PERIODIC_TASK_TIMER)-1)
	{
		counter100ms = 0;
		taskEvery100ms = true;
	}
	else
	{
		counter100ms++;
	}
	// 200ms periodic task
	if (counter200ms >= (200/PERIODIC_TASK_TIMER)-1)
	{
		counter200ms = 0;
		taskEvery200ms = true;
	}
	else
	{
		counter200ms++;
	}
	// 500ms periodic task
	if (counter500ms >= (500/PERIODIC_TASK_TIMER)-1)
	{
		counter500ms = 0;
		taskEvery500ms = true;
	}
	else
	{
		counter500ms++;
	}

	// 1sec periodic task
	if (counter1sec >= (1000/PERIODIC_TASK_TIMER)-1)
	{
		counter1sec = 0;
		taskEvery1sec = true;
	}
	else
	{
		counter1sec++;
	}

	// 2sec periodic task
	if (counter2sec >= (2000/PERIODIC_TASK_TIMER)-1)
	{
		counter2sec = 0;
		taskEvery2sec = true;
	}
	else
	{
		counter2sec++;
	}
}

/*************************************************************************
* Function Name	:	GetTaskEvery10msActive
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetTaskEvery10msActive(void) 
{
    return (taskEvery10ms);
}

/*************************************************************************
* Function Name	:	GetTaskEvery50msActive
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetTaskEvery50msActive(void) 
{
	return(taskEvery50ms);
}

/*************************************************************************
* Function Name	:	GetTaskEvery100msActive
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetTaskEvery100msActive(void) 
{
	return(taskEvery100ms);
}
/*************************************************************************
* Function Name	:	GetTaskEvery200msActive
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetTaskEvery200msActive(void) 
{
	return(taskEvery200ms);
}
/*************************************************************************
* Function Name	:	GetTaskEvery500msActive
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetTaskEvery500msActive(void) 
{
	return(taskEvery500ms);
}

/*************************************************************************
* Function Name	:	GetTaskEvery1secActive
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetTaskEvery1secActive(void) 
{
	return(taskEvery1sec);
}

/*************************************************************************
* Function Name	:	GetTaskEvery2secActive
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetTaskEvery2secActive(void) 
{
	return(taskEvery2sec);
}
/*************************************************************************
* Function Name	:	ClearTaskEvery10ms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ClearTaskEvery10ms(void)
{
	taskEvery10ms = false;
}

/*************************************************************************
* Function Name	:	ClearTaskEvery50ms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ClearTaskEvery50ms(void)
{
	taskEvery50ms = false;
}

/*************************************************************************
* Function Name	:	ClearTaskEvery100ms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ClearTaskEvery100ms(void)
{
	taskEvery100ms = false;
}
/*************************************************************************
* Function Name	:	ClearTaskEvery200ms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ClearTaskEvery200ms(void)
{
	taskEvery200ms = false;
}

/*************************************************************************
* Function Name	:	ClearTaskEvery500ms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ClearTaskEvery500ms(void)
{
	taskEvery500ms = false;
}

/*************************************************************************
* Function Name	:	ClearTaskEvery1sec
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ClearTaskEvery1sec(void)
{
	taskEvery1sec = false;
}

/*************************************************************************
* Function Name	:	ClearTaskEvery2sec
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ClearTaskEvery2sec(void)
{
	taskEvery2sec = false;
}

/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/

