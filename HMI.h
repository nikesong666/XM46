
#ifndef _HMI_H
#define _HMI_H

#include "UserApp_Type.h"

#define HMI_CTRL_ADDR			(6)
#define HMI_CMD_ADDR			(7)
#define HMI_UIC_OFFSET_TADDR	(8)
#define HMI_SETPONIT_ADDR		(9)

#define HMI_FAD_UNIT1_ADDR		(27)
#define HMI_FAD_UNIT2_ADDR		(28)
#define HMI_FAD_FORCE_ADDR		(29)



extern void HMIInit(void);
extern void SetHMIAddr(WORD addr);
extern void HMIProcess(void);
extern BYTE Get_Bool_Tab(BYTE index);
extern WORD Get_Reg_Tab(BYTE index);
extern void Set_Bool_Tab(BYTE index, bool val);
extern bool GetForceDo (BYTE index);
extern bool GetForceCmdTbl(BYTE index);
extern bool Process_DataFromT232(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut);


#endif

/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
