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
static tSelectorMode SelectorCode;   ///< Storage for selector code

/*************************************************************************
**		Function																													**
*************************************************************************/
void SelectorModeInit(void);
void SelectorModeProcess(void);
tSelectorMode GetSelectorMode(void);

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/


/*************************************************************************
* Function Name	:	RegulationInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SelectorModeInit(void)
{
    SelectorCode = CODE_INVALID;
}
/*************************************************************************
* Function Name	:	SelectorModeProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SelectorModeProcess(void)
{
	tSelectorMode	code = CODE_INVALID;

	if(Get_Reg_Tab(HMI_CTRL_ADDR))
	{
		code = CODE_LOCAL;
	}
	else
	{
		code = CODE_TCMS;
	}

	SelectorCode = code;

}

/*************************************************************************
* Function Name	:	GetSelectorMode
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
tSelectorMode GetSelectorMode(void)
{
    return SelectorCode;
}

/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
