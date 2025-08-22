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
static FaultTypeDef     	Redundancy_Alm;
//======================================================================

/*************************************************************************
**		Function																													**
*************************************************************************/
void Redundancy_Init(void);
void Redundancy_Process(void);
/*************************************************************************
* Function Name	:	Redundancy_Init
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void Redundancy_Init(void)
{
	ClearFaultCounters(&Redundancy_Alm);
}
/*************************************************************************
* Function Name	:	Redundancy_Process
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void Redundancy_Process(void)
{
    static bool Prev_Salve_Active = false;
    static bool Out_Active = true;
    bool Salve_Active =  GetDigitalInput(DI_OTHEF_M35_ALIVE);
    tMode CurMode = ModesGetMode();

    if(Salve_Active == Prev_Salve_Active)
    {
        SetAnalogFault(&Redundancy_Alm, 30);
    }
    else
    {
        ResetAnalogFault(&Redundancy_Alm, 0);
        Redundancy_Alm.Event = DISABLE;
    }

    if(Redundancy_Alm.Event)
    {
        if (CurMode==MODE_EMER_VENT || MODE_OFF==CurMode || MODE_FIRE_INSIDE==CurMode || MODE_FIRE_OUTSIDE==CurMode)
        {
            SetDigitalOutput(DO_UNIT2_EFM1, false);
            SetDigitalOutput(DO_UNIT2_EFM2, false);
        }
        else
        {
            SetDigitalOutput(DO_UNIT2_EFM1, true);
            SetDigitalOutput(DO_UNIT2_EFM2, true);
        }
    }
    else
    {
        SetDigitalOutput(DO_UNIT2_EFM1, false);
        SetDigitalOutput(DO_UNIT2_EFM2, false);
    }
    
    Prev_Salve_Active = Salve_Active;
		Out_Active = !Out_Active;
    SetDigitalOutput(DO_UNIT1_SALVE, Out_Active);
}




