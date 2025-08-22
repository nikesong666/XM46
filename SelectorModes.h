#ifndef _SELECTORMODES_H
#define _SELECTORMODES_H

#include "UserApp_Type.h"


typedef enum
{
	CODE_OFF,  
	CODE_LOCAL,
	CODE_TCMS,
	CODE_INVALID
} tSelectorMode;

extern void SelectorModeInit(void);
extern void SelectorModeProcess(void);
extern tSelectorMode GetSelectorMode(void);


#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
