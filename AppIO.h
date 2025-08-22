#ifndef _AppIO_H
#define _AppIO_H

#include "UserApp_Type.h"
#include "drv_dio.h"

#define NUMBER_OF_DIGITAL_INPUT_BYTES					(8)
#define NUMBER_OF_DIGITAL_OUTPUT_BYTES					(6)

typedef enum
{
	///< MCM K1
	DI_CAR_ID1 = 0,
	DI_CAR_ID2,
	DI_CAR_ID3,
	DI_INV_CB,
	DI_SALVE_ACTIVE,
	DI_OTHEF_M35_ALIVE,
	

	///< MCM K2
	///< I10~I17
	DI_UNIT1_CM1_CB,
	DI_UNIT1_CM2_CB,
	DI_UNIT1_EFM1_CB,
	DI_UNIT1_EFM2_CB,
	DI_UNIT1_CFM1_CB,
	DI_UNIT1_CFM2_CB,
	DI_UNIT1_CM1_FBK,
	DI_UNIT1_CM2_FBK,

	///< I20~I27
	DI_UNIT1_EFM1_FBK,
	DI_UNIT1_CFM1_FBK,
	DI_UNIT1_CFM2_FBK,
	DI_UNIT1_EFM2_FBK,
	DI_UNIT1_EFM2_EMG_FBK,
	DI_ACD_CB,
  DI_AIR_PURE_FBK,

	///< K3
	///< I110~I117
	DI_UNIT1_EFM1_EMG_FBK,
	DI_MAIN_PWR_CB,
	DI_SALVE_FBK,
	DI_UNIT1_EXH_EMG_CB,
	DI_UNIT1_HP1,
	DI_UNIT1_HP2,
	DI_UNIT1_LP1,
	DI_UNIT1_LP2,
	///< I120~I127
	DI_UNIT1_INV1_FAULT,
	DI_UNIT1_INV2_FAULT,
	DI_UNIT1_EXH_CB,
	DI_UNIT1_EMGINV_FBK,
	DI_UNIT1_EMGINV_FLT,
	DI_UNIT1_EXH_FBK,
	//DI_UNIT1_EXH_EMG_FBK,
	DI_EXH_DMP_OPN_FBK,
	///< I130~I137
	DI_FRESH_DMP1_OPN_FBK,
	DI_FRESH_DMP2_OPN_FBK,
	DI_RET_DMP1_OPN_FBK,
	DI_RET_DMP2_OPN_FBK,
	DI_RET_DMP3_OPN_FBK,
	DI_RET_DMP4_OPN_FBK,	
	DI_ACD_FBK,
	DI_UNIT1_EXH_EMG_FBK,
	
	DI_NUMBER_OF_INPUTS
}tDigitalInputs;

typedef enum
{
	///< MCM-K2
	///< K10~K15
	DO_UNIT1_INV1_START = 0,
	DO_UNIT1_INV2_START,
	DO_UNIT1_CM1,
	DO_UNIT1_CM2,
	DO_EMGINV_START,

	///< K20~K25
	DO_UNIT1_AIR_PURGE ,
	DO_UNIT1_SALVE,

	///< EXIO 1
	///< K110~K127  
	DO_UNIT1_CFM2,
	DO_EXH_DMP_OPN,
	DO_EXFM_EMER,
	DO_EXFM,
	DO_UNIT1_CFM1,
	DO_EXH_DMP_CLS,
	DO_FAD_OPN,
	DO_FAD_CLS,
	//K120 K127
	DO_UNIT1_EFM1,
	DO_UNIT1_EFM1_EMER,
	DO_UNIT1_EFM2,
	DO_UNIT1_EFM2_EMER,
	DO_RAD_OPN,
	DO_RAD_CLS,
	DO_UNIT2_EFM1,
	DO_UNIT2_EFM2,

	DO_NUMBER_OF_OUTPUTS
}tDigitalOutputs;


//==========================================


typedef enum
{
	///< K2 
	AI_UNIT1_FAT = 0,
	AI_UNIT1_RAT1,
	AI_UNIT1_RAT2,
	AI_UNIT1_HP1,
	AI_UNIT1_HP2,
	AI_UNIT1_LP1,
	AI_UNIT1_LP2,
	AI_UNIT1_SAT1,
	AI_UNIT1_SAT2,

	NUMBER_OF_ANALOG_INPUT
}tAnalogInputs;


typedef enum
{
	AO_RETURN_DAMPER1 = 0,
	AO_RETURN_DAMPER2,
	NUMBER_OF_ANALOG_OUTPUT
}tAnalogOutputs;



extern void AppIOProcess(void);
extern bool GetDigitalInput(tDigitalInputs id);
extern BYTE GetDigitalInputs(BYTE byteNum);
extern bool GetDigitalOutput(tDigitalOutputs id);
extern BYTE GetDigitalRealOutputs(BYTE byteNum);
extern void SetDigitalOutput(tDigitalOutputs id, bool value);
extern WORD GetAnalogInput(tAnalogInputs id);
extern WORD GetAnalogOutput(tAnalogOutputs id);
extern void SetAnalogOutput(tAnalogOutputs id, FLOAT value);
extern bool pcmonitor_din_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);
extern bool pcmonitor_dout_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);
extern bool pcmonitor_damper_door_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);
extern bool pcmonitor_simulate_recvfromtcms_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);
extern bool pcmonitor_simulate_sendtotcms_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);
extern bool pcmonitor_tcms_info_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);

#endif
/***************************************************************************/
/** @} */ /*    End of file */
/***************************************************************************/

