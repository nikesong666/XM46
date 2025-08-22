
#ifndef _MBM_H
#define _MBM_H

#include "UserApp_Type.h"

#define  MODBUS_CFG_BUF_SIZE				255           /* Maximum outgoing message size.                     */
#define  MODBUS_CFG_RTU_EN					0          /* Modbus RTU   is supported when DEF_ENABLED         */

#define  MODBUS_FC01                1        
#define  MODBUS_FC02                2				
#define  MODBUS_FC03                3
#define  MODBUS_FC04                4
#define  MODBUS_FC05                5
#define  MODBUS_FC06                6
#define  MODBUS_FC08                8
#define  MODBUS_FC15                15
#define  MODBUS_FC16                16
#define  MODBUS_FC41                0x41


#define CM1_INV_ID					(0x1)
#define CM2_INV_ID					(0x2)
#define EXV1_ID						(0x5)
#define EXV2_ID						(0x6)
#define AIRQULITY_ID				(0x3)
#define PWRMETER_ID					(0x4)	
#define CBM_ID						(0x9)	


//Inverter
#define INVERTER_RD_NUM					  (9)
#define INVERTER_RD_STA_ADDR			(0x0000)
#define INVERTER_WR_NUM					  (1)
#define INVERTER_WR_STA_ADDR			(0x0001)

//EXV
#define EXV_RD_NUM						  (7)
#define EXV_RD_STA_ADDR					(110-1)

//AirQulity
#define AQ_RD_NUM						    (7)
#define AQ_RD_STA_ADDR					(0x02)

//PwrMeter
#define PWRMETER_RD_NUM					(12)
#define PWRMETER_RD_STA_ADDR			(0x5000)

//CBM
#define CBM_RD_NUM						  (10)
#define CBM_RD_STA_ADDR					(0x61)


typedef enum
{
	CM1_INV = 0,
	CM2_INV,
	EXV1,
	EXV2,
	AIRQ,
	PwrMeter,
	CBM,
	NUM_DEV
}tMBID;

extern void MbmModbusInit(void);
extern void MbmProcess_200ms(void);
extern void MbmCommuTimeManagement(void);
extern void SetInvCmd(BYTE ID, bool Cmd, SHORT Feq);
extern bool IsMBM_Flt(tMBID ID);
extern bool IsMBM_Comuok(tMBID ID);
extern bool IsMBM_NoACD(void);
extern bool MbmMsgReader(uint8_t *MsgIn, int sizeIn);
extern bool MbmMsgWriter(uint8_t *MsgOut, int* sizeOut);
extern BYTE MbmGetNoActiveStatus(void);
extern bool MbmGetInvCommsErrLock(tMBID ID);

#endif
/***************************************************************************/
/*    End of file */
/***************************************************************************/

