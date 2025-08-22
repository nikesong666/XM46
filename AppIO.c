/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include "uApp.h"
#include <string.h>
#include <stdlib.h>
#include "UserApp_Include.h"

/*************************************************************************
**		Definition,Const																									**
*************************************************************************/
#define	GETANALOGCHANNEL(CHANNEL)				MRK_##CHANNEL

#define PCACTIVITY_TIMEOUT        30000       // 30 seconds

typedef enum
{
	///< K1
	MCM_K1_DI_10 = 0,
	MCM_K1_DI_11,
	MCM_K1_DI_12,
	MCM_K1_DI_13,
	MCM_K1_DI_14,
	MCM_K1_DI_15,
	MCM_K1_DI_16,
	MCM_K1_DI_17,

	///< K2
	MCM_K2_DI_10,
	MCM_K2_DI_11,
	MCM_K2_DI_12,
	MCM_K2_DI_13,
	MCM_K2_DI_14,
	MCM_K2_DI_15,
	MCM_K2_DI_16,
	MCM_K2_DI_17,
	MCM_K2_DI_20,
	MCM_K2_DI_21,
	MCM_K2_DI_22,
	MCM_K2_DI_23,
	MCM_K2_DI_24,
	MCM_K2_DI_25,
	MCM_K2_DI_26,
	MCM_K2_DI_27,
	
	///< K3
	MCM_K3_DI_110,
	MCM_K3_DI_111,
	MCM_K3_DI_112,
	MCM_K3_DI_113,
	MCM_K3_DI_114,
	MCM_K3_DI_115,
	MCM_K3_DI_116,
	MCM_K3_DI_117,
	MCM_K3_DI_120,
	MCM_K3_DI_121,
	MCM_K3_DI_122,
	MCM_K3_DI_123,
	MCM_K3_DI_124,
	MCM_K3_DI_125,
	MCM_K3_DI_126,
	MCM_K3_DI_127,
	MCM_K3_DI_130,
	MCM_K3_DI_131,
	MCM_K3_DI_132,
	MCM_K3_DI_133,
	MCM_K3_DI_134,
	MCM_K3_DI_135,
	MCM_K3_DI_136,
	MCM_K3_DI_137,	
	
	NUMBER_OF_MCM_DI_ID
}tMcmDigitalInputIdDef;

typedef enum
{
	///< K2
	MCM_K2_DO_10 = 0,
	MCM_K2_DO_11,
	MCM_K2_DO_12,
	MCM_K2_DO_13,
	MCM_K2_DO_14,
	MCM_K2_DO_15,
	MCM_K2_DO_16,
	MCM_K2_DO_17,

	MCM_K2_DO_20,
	MCM_K2_DO_21,
	MCM_K2_DO_22,
	MCM_K2_DO_23,
	MCM_K2_DO_24,
	MCM_K2_DO_25,
	MCM_K2_DO_26,
	MCM_K2_DO_27,

	///< K3
	MCM_K3_DO_110,
	MCM_K3_DO_111,
	MCM_K3_DO_112,
	MCM_K3_DO_113,
	MCM_K3_DO_114,
	MCM_K3_DO_115,
	MCM_K3_DO_116,
	MCM_K3_DO_117,
	MCM_K3_DO_120,
	MCM_K3_DO_121,
	MCM_K3_DO_122,
	MCM_K3_DO_123,
	MCM_K3_DO_124,
	MCM_K3_DO_125,
	MCM_K3_DO_126,
	MCM_K3_DO_127,
	
	MCM_K4_DO_210,
	
	NUMBER_OF_MCM_DO_ID
}tMcmDigitalOutputIdDef;

typedef enum
{
	///< K2
	MCM_K2_ANALOG_IN_010 = 0,
	MCM_K2_ANALOG_IN_011,
	MCM_K2_ANALOG_IN_012,
	MCM_K2_ANALOG_IN_020,
	MCM_K2_ANALOG_IN_021,
	MCM_K2_ANALOG_IN_022,
	MCM_K2_ANALOG_IN_023,
	MCM_K2_ANALOG_IN_120,
	MCM_K2_ANALOG_IN_121,
	NUMBER_OF_MCM_ANALOG_IN_ID,
}tMcmAnalogInputIdDef;

typedef enum
{
	MCM_ANALOG_OUT_00 = 0,
	MCM_ANALOG_OUT_01,
	NUMBER_OF_MCM_ANALOG_OUT_ID
}tMcmAnalogOutputIdDef;

typedef struct
{
	UCHAR Sim_Input;
	UCHAR SimEn_Input[NUMBER_OF_DIGITAL_INPUT_BYTES];	// mascaras (bit a bit) de las entradas digitales
	UCHAR SimVal_Input[NUMBER_OF_DIGITAL_INPUT_BYTES];		// valores de las entradas digitales (bit a bit)
	UCHAR Sim_Output;
	UCHAR SimEn_Output[NUMBER_OF_DIGITAL_OUTPUT_BYTES];		// mascaras (bit a bit) de las salidas digitales
	UCHAR SimVal_Output[NUMBER_OF_DIGITAL_OUTPUT_BYTES];		// valores de las salidas digitales (bit a bit)
}tSimDigtal;
typedef struct
{
	tMcmDigitalInputIdDef portId;
}tDigitalInputConfig;

typedef struct
{
	tMcmDigitalOutputIdDef portId;
}tDigitalOutputConfig;

typedef struct
{
	tMcmAnalogInputIdDef channelId;
	int16_t*						 value;
}tAnalogInputConfig;

typedef struct
{
	tMcmAnalogOutputIdDef channelId;
}tAnalogOutputConfig;


static const tDigitalInputConfig DigitalInputsConfig[DI_NUMBER_OF_INPUTS] = 
{
	///< MCM-K1
	/* DI_CAR_ID1		 					*/	{ MCM_K1_DI_10 },
	/* DI_CAR_ID2			 				*/	{ MCM_K1_DI_11 },
	/* DI_CAR_ID3			 				*/	{ MCM_K1_DI_12 },
	/* DI_INV_CB			 				*/	{ MCM_K1_DI_16 },
	/* DI_SALVE_ACTIVE			 			*/	{ MCM_K1_DI_15 },
	/*DI_OTHEF_M35_ALIVE*/					{ MCM_K1_DI_17 },

	///< MCM-K2
	//I10~I17
	/* DI_UNIT1_CM1_CB						*/	{ MCM_K2_DI_10 },
	/* DI_UNIT1_CM2_CB						*/	{ MCM_K2_DI_11 },
	/* DI_UNIT1_EFM1_CB						*/	{ MCM_K2_DI_12 },
	/* DI_UNIT1_EFM2_CB						*/	{ MCM_K2_DI_13 },
	/* DI_UNIT1_CFM1_CB						*/	{ MCM_K2_DI_14 },
	/* DI_UNIT1_CFM2_CB						*/	{ MCM_K2_DI_15 },
	/* DI_UNIT1_CM1_FBK						*/	{ MCM_K2_DI_16 },
	/* DI_UNIT1_CM2_FBK						*/	{ MCM_K2_DI_17 },
	//I20~I27
	/* DI_UNIT1_EFM1_FBK					*/	{ MCM_K2_DI_20 },
	/* DI_UNIT1_CFM1_FBK					*/	{ MCM_K2_DI_21 },
	/* DI_UNIT1_CFM2_FBK					*/	{ MCM_K2_DI_22 },
	/* DI_UNIT1_EFM2_FBK					*/	{ MCM_K2_DI_23 },
	/* DI_UNIT1_EFM2_EMG_FBK      */	{ MCM_K2_DI_24 },
	/* DI_ACD_CB							    */	{ MCM_K2_DI_26 },
	/* DI_AIR_PURE_FBK 						*/	{ MCM_K2_DI_27 },
	
	///K3
	//I110~I117
	/* DI_UNIT1_EFM1_EMG_FBK		*/	{ MCM_K3_DI_110 },
	/* DI_MAIN_PWR_CB						*/	{ MCM_K2_DI_25 },
	/* DI_SALVE_FBK							*/	{ MCM_K1_DI_17 },
	/* DI_UNIT1_EXH_EMG_CB  		*/	{ MCM_K3_DI_113 },
	/* DI_UNIT1_HP1 						*/	{ MCM_K3_DI_114 },
	/* DI_UNIT1_HP2 						*/	{ MCM_K3_DI_115 },
	/* DI_UNIT1_LP1 						*/	{ MCM_K3_DI_116 },
	/* DI_UNIT1_LP2 						*/	{ MCM_K3_DI_117 },
	
	/* DI_UNIT1_INV1_FAULT			*/	{ MCM_K3_DI_120 },
	/* DI_UNIT1_INV2_FAULT 			*/	{ MCM_K3_DI_121 },
	/* DI_UNIT1_EXH_CB 					*/	{ MCM_K3_DI_122 },
	/* DI_UNIT1_EMGINV_FBK 			*/	{ MCM_K3_DI_123 },
	/* DI_UNIT1_EMGINV_FLT 			*/	{ MCM_K3_DI_124 },
	/* DI_UNIT1_EXH_FBK 				*/	{ MCM_K3_DI_125 },
	/* DI_EXH_DMP_OPN_FBK				*/	{ MCM_K3_DI_127 },

	///< EXIO 2
	/* DI_FRESH_DMP1_OPN_FBK				*/	{ MCM_K3_DI_130 },
	/* DI_FRESH_DMP2_OPN_FBK				*/	{ MCM_K3_DI_131 },
	/* DI_RET_DMP1_OPN_FBK 					*/	{ MCM_K3_DI_132 },
	/* DI_RET_DMP2_OPN_FBK 					*/	{ MCM_K3_DI_133 },
	/* DI_RET_DMP3_OPN_FBK 					*/	{ MCM_K3_DI_134 },
	/* DI_RET_DMP4_OPN_FBK 					*/	{ MCM_K3_DI_135 },
	/* DI_ACD_FBK 									*/	{ MCM_K3_DI_136 },
	/* DI_UNIT1_EXH_EMG_FBK 				*/	{ MCM_K3_DI_126 },

};

static const tDigitalOutputConfig DigitalOutputsConfig[DO_NUMBER_OF_OUTPUTS] = 
{
	///< MCM-K2
	/* DO_UNIT1_INV1_START			*/	{ MCM_K2_DO_10 },
	/* DO_UNIT1_INV2_START			*/	{ MCM_K2_DO_11 },
	/* DO_UNIT1_CM1							*/	{ MCM_K2_DO_12 },
	/* DO_UNIT1_CM2							*/	{ MCM_K2_DO_13 },
	/* DO_EMGINV_START					*/	{ MCM_K2_DO_14 },	
	
	/* DO_UNIT1_AIR_PURGE				*/	{ MCM_K2_DO_20 },
	/* DO_UNIT1_SALVE						*/	{ MCM_K2_DO_22 },

	///< K3 	
	/* DO_UNIT1_CFM2							*/	{ MCM_K3_DO_110 },
	/* DO_EXH_DMP_OPN							*/	{ MCM_K3_DO_111 },
	/* DO_EXFM_EMER								*/	{ MCM_K3_DO_112 },
	/* DO_EXFM									  */	{ MCM_K3_DO_113 },
	/* DO_UNIT1_CFM1							*/	{ MCM_K3_DO_114 },
	/* DO_EXH_DMP_CLS							*/	{ MCM_K3_DO_115 },
	/* DO_FAD_OPN								  */	{ MCM_K3_DO_116 },
	/* DO_FAD_CLS								  */	{ MCM_K3_DO_117 },

	/* DO_UNIT1_EFM1							*/	{ MCM_K3_DO_120 },
	/* DO_UNIT1_EFM1_EMER					*/	{ MCM_K3_DO_121 },
	/* DO_UNIT1_EFM2							*/	{ MCM_K3_DO_122 },
	/* DO_UNIT1_EFM2_EMER					*/	{ MCM_K3_DO_123 },
	/* DO_RAD_OPN								  */	{ MCM_K3_DO_124 },
	/* DO_RAD_CLS								  */	{ MCM_K3_DO_125 },
	/* DO_UNIT2_EFM1							*/	{ MCM_K3_DO_126 },
	/* DO_UNIT2_EFM2							*/	{ MCM_K3_DO_127 },	

};

static tAnalogInputConfig AnalogInputsConfig[NUMBER_OF_ANALOG_INPUT] = 
{
	///< K2 
	/* AI_UNIT1_FAT		 			*/	{ MCM_K2_ANALOG_IN_010, &(GETANALOGCHANNEL(K2_A10)(AD))},
	/* AI_UNIT1_RAT1				*/	{ MCM_K2_ANALOG_IN_011, &(GETANALOGCHANNEL(K2_A11)(AD))},
	/* AI_UNIT1_RAT2				*/	{ MCM_K2_ANALOG_IN_012, &(GETANALOGCHANNEL(K2_A12)(AD))},
	/* AI_UNIT1_HP1					*/	{ MCM_K2_ANALOG_IN_020, &(GETANALOGCHANNEL(K2_A20)(AD))},
	/* AI_UNIT1_HP2		 			*/	{ MCM_K2_ANALOG_IN_021, &(GETANALOGCHANNEL(K2_A21)(AD))},
	/* AI_UNIT1_LP1		 			*/	{ MCM_K2_ANALOG_IN_022, &(GETANALOGCHANNEL(K2_A22)(AD))},
	/* AI_UNIT1_LP2					*/	{ MCM_K2_ANALOG_IN_023, &(GETANALOGCHANNEL(K2_A23)(AD))},
	/* AI_UNIT1_SAT1	 			*/	{ MCM_K2_ANALOG_IN_120, &(GETANALOGCHANNEL(K3_A120)(AD))},
	/* AI_UNIT1_SAT2		 		*/	{ MCM_K2_ANALOG_IN_121, &(GETANALOGCHANNEL(K3_A121)(AD))},
};

static const tAnalogOutputConfig AnalogOutputsConfig[NUMBER_OF_ANALOG_OUTPUT] = 
{
	/* AO_RETURN_DAMPER1			 */	{ MCM_ANALOG_OUT_00},
	/* AO_RETURN_DAMPER2			 */	{ MCM_ANALOG_OUT_01}
};

/*************************************************************************
**																																			**
**		Variable																													**
**																																			**
*************************************************************************/
static union
{
	BYTE byte;
	struct
	{
		BYTE		bit0:	1;
		BYTE		bit1:	1;
		BYTE		bit2:	1;
		BYTE		bit3:	1;
		BYTE		bit4:	1;
		BYTE		bit5:	1;
		BYTE		bit6:	1;
		BYTE		bit7:	1;
	}bits;
}DigitalInput[NUMBER_OF_DIGITAL_INPUT_BYTES];

static union
{
	BYTE byte;
	struct
	{
		BYTE		bit0:	1;
		BYTE		bit1:	1;
		BYTE		bit2:	1;
		BYTE		bit3:	1;
		BYTE		bit4:	1;
		BYTE		bit5:	1;
		BYTE		bit6:	1;
		BYTE		bit7:	1;
	}bits;
}DigitalOutputReal[NUMBER_OF_DIGITAL_OUTPUT_BYTES], DigitalOutputCmd[NUMBER_OF_DIGITAL_OUTPUT_BYTES];

WORD DigitalAIInput[NUMBER_OF_ANALOG_INPUT];
WORD DigitalAOInput[NUMBER_OF_ANALOG_OUTPUT];
tSimDigtal SimDigtal;

static SetTimerTypeDef TimerPcSim;

/*************************************************************************
**																																			**
**		Function																													**
**																																			**
*************************************************************************/
void AppIOProcess(void);
bool GetDigitalInput(tDigitalInputs id);
BYTE GetDigitalInputs(BYTE byteNum);
bool GetDigitalOutput(tDigitalOutputs id);
BYTE GetDigitalRealOutputs(BYTE byteNum);
void SetDigitalOutput(tDigitalOutputs id, bool value);
WORD GetAnalogInput(tAnalogInputs id);
WORD GetAnalogOutput(tAnalogOutputs id);
void SetAnalogOutput(tAnalogOutputs id, FLOAT value);
bool pcmonitor_din_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);
bool pcmonitor_dout_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);
bool pcmonitor_damper_door_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);
bool pcmonitor_tcms_data_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);
bool pcmonitor_simulate_recvfromtcms_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);
bool pcmonitor_simulate_sendtotcms_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);
bool pcmonitor_tcms_info_proc(uint8_t *input, int size, uint8_t *output, int * sizeout);


/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void UpdateDigitalInputs(void);
static void UpdateDigitalOutputs(void);
static void UpdateAnalogInput(void);
static void UpdateAnalogOutput(void);
static tSimDigtal *GetSimDigital(void);
static UCHAR GetDigitalInputByte(UCHAR Byte);
static UCHAR GetDigitalOutputByte(UCHAR Byte);


/*************************************************************************
* Function Name	:	GetDigitalInput
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void AppIOProcess(void)
{
	UpdateDigitalInputs();
	UpdateDigitalOutputs();
	UpdateAnalogInput();
	UpdateAnalogOutput();

}

/*************************************************************************
* Function Name	:	GetDigitalInput
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetDigitalInput(tDigitalInputs id)
{
	bool result = false;
	BYTE porId;

	if(id < DI_NUMBER_OF_INPUTS)
	{
		porId = DigitalInputsConfig[id].portId;
		result = (DigitalInput[porId/8].byte & (1 << (porId % 8))) ? true : false;
	}

	return result;
}

/*************************************************************************
* Function Name	:	GetDigitalInputs
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE GetDigitalInputs(BYTE byteNum)
{
	if(byteNum < NUMBER_OF_DIGITAL_INPUT_BYTES)
	{
		return DigitalInput[byteNum].byte;
	}
	else
	{
		return 0;
	}
}
/*************************************************************************
* Function Name	:	GetDigitalOutput
* Description	:
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetDigitalOutput(tDigitalOutputs id)
{
	bool result = false;
	BYTE  portId;

	if(id < DO_NUMBER_OF_OUTPUTS)
	{
		portId = DigitalOutputsConfig[id].portId;
		result = (DigitalOutputReal[portId/8].byte & (1 << (portId % 8))) ? true : false;
	}

	return result;
}
/*************************************************************************
* Function Name	:	GetDigitalRealOutputs
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE GetDigitalRealOutputs(BYTE byteNum)
{
	if(byteNum < NUMBER_OF_DIGITAL_OUTPUT_BYTES)
	{
		return DigitalOutputReal[byteNum].byte;
	}
	else
	{
		return 0;
	}
}
/*************************************************************************
* Function Name	:	SetDigitalOutput
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetDigitalOutput(tDigitalOutputs id, bool value)
{
	BYTE portId;

	if(id < DO_NUMBER_OF_OUTPUTS)
	{
		portId = DigitalOutputsConfig[id].portId;

		//HMI FOECE DO
		if(GetForceDo(id))
		{
			value = GetForceCmdTbl(id);
		}
		//END
		
		DigitalOutputCmd[portId/8].byte &= ~(1 << (portId % 8));
		DigitalOutputCmd[portId/8].byte |= value ? (1 << (portId % 8)) : 0;
	}
}

/*************************************************************************
* Function Name	:	GetAnalogInput
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
WORD GetAnalogInput(tAnalogInputs id)
{
	WORD result = 0;

	if(id < NUMBER_OF_ANALOG_INPUT)
	{
		result = DigitalAIInput[id];
	}
	return result;
}

/*************************************************************************
* Function Name	:	GetAnalogOutput
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
WORD GetAnalogOutput(tAnalogOutputs id)
{
	WORD result = 0;
	
	if(id < NUMBER_OF_ANALOG_OUTPUT)
	{
		result = DigitalAOInput[id];
	}
	return result;
}


/*************************************************************************
* Function Name	:	SetAnalogOutput
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetAnalogOutput(tAnalogOutputs id, FLOAT value)
{
	SHORT *p = NULL;
	SHORT analog_output_voltage;

	analog_output_voltage = value * 100;

	if(analog_output_voltage > 1200) 
	{
		analog_output_voltage = 1200;
	}
	else if(analog_output_voltage < 0)
	{
		analog_output_voltage = 0;
	}
	
	if(id < NUMBER_OF_ANALOG_OUTPUT)
	{
		p = (SHORT*)&M35K2AO;
		
		if(p != NULL)
		{
			*(p + id) = analog_output_voltage;
		}
	}
	
}

/*************************************************************************
* Function Name	:	pcmonitor_din_proc
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool pcmonitor_din_proc(uint8_t *input, int size, uint8_t *output, int * sizeout)
{
    /** @note input
        第3个byte		    第4个byte～第17个byte						第18个byte～第31个byte
        0xFF表示有强制		总共14个byte，每个bit位的状态表示			总共14个byte，每个bit位的状态
        0x00表示无强制		其对应的输入量是否被强制，1表示被强制；		表示对应的输入量的状态，1表示有输入，
                            0表示没有强制								0表示无输入
    */

    /** @note output
        总共14个byte，每个bit位的状态表示对应的输入量的状态，
        1表示有输入，0表示无输入*/
	int x;
	bool result = false;
	uint8_t *outtemp;
	tSimDigtal *pAux;

	outtemp = output;
	pAux = GetSimDigital();
	
	if(size>0)
	{
		result = true;
		pAux->Sim_Input = input[0];
		if(pAux->Sim_Input == 0xFF)
		{
			for (x = 0;x < NUMBER_OF_DIGITAL_INPUT_BYTES;x++)
			{
				pAux->SimEn_Input[x]  =  *(input + 1 + x);
				pAux->SimVal_Input[x] = *(input + 15 + x);
			}
		}			
		else // no hay ninguna simulacion, forzamos el comando de cada una a cero
		{
			for(x=0;x<NUMBER_OF_DIGITAL_INPUT_BYTES;x++)
			{
				pAux->SimEn_Input[x] = 0x00;
				pAux->SimVal_Input[x] = 0x00;
			}
		}

		for(x = 0;x < 14;x++)
		{
			*(outtemp++) = 0x00;
		}

		*sizeout = outtemp - output;
		for (x = 0;x < NUMBER_OF_DIGITAL_INPUT_BYTES;x++)
		{
			*(output++) = GetDigitalInputByte(x);
		}
	}
	if(result)
	{
		SetTimeout(&TimerPcSim, PCACTIVITY_TIMEOUT);
	}
	return result;
}

/*************************************************************************
* Function Name	:	pcmonitor_dout_proc
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool pcmonitor_dout_proc(uint8_t *input, int size, uint8_t *output, int * sizeout)
{
	/**@note input
 第3个byte		第4个byte～第11个byte						第12个byte～第19个byte
	0xFF表示有强制		总共8个byte，每个bit位的状态表示			总共8个byte，每个bit位的状态表示
	0x00表示无强制		其对应的输出量是否被强制，1表示被强制；		对应的输出量的状态，1表示有输入，0表示无输入
											0表示没有强制
	*/

	/**@note output
			第3个byte～第10个byte
			总共8个byte，每个bit位的状态表示对应的输出量的状态，1表示有输入，0表示无输入
	*/
	bool result = false;
	int  x;
	uint8_t *outtemp;
	tSimDigtal *pAux; 

	outtemp = output;
	pAux = GetSimDigital();
	if(size>0)
	{
		result = true;
		pAux->Sim_Output = input[0];
		if ( pAux->Sim_Output == 0xFF )
		{
			for (x = 0;x < NUMBER_OF_DIGITAL_OUTPUT_BYTES; x++)
			{
				pAux->SimEn_Output[x]  =  *(input +1+ x);
				pAux->SimVal_Output[x] = *(input + 9 + x);
			}
		}			
		else // no hay ninguna simulacion, forzamos el comando de cada una a cero
		{
			for (x = 0;x < NUMBER_OF_DIGITAL_OUTPUT_BYTES; x++)
			{
				pAux->SimEn_Output[x] = 0x00;
				pAux->SimVal_Output[x] = 0x00;
			}
		}

		for (x=0;x<8;x++)
		{
			*(outtemp++) = 0x00;
		}
		*sizeout = outtemp - output;
		for (x = 0;x < NUMBER_OF_DIGITAL_OUTPUT_BYTES;x++)
		{
			*(output++) = GetDigitalOutputByte(x);
		}

		
	}

	if(result)
	{
		SetTimeout(&TimerPcSim, PCACTIVITY_TIMEOUT);
	}
	return result;
}
/*************************************************************************
* Function Name	:	UpdateDigitalInputs
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void UpdateDigitalInputs(void)
{
	BYTE i,j;
	BYTE bitmask[8] ={1,2,4,8,0x10,0x20,0x40,0x80};
	
	///< Buffer Update
	for(i = 0; i < NUMBER_OF_DIGITAL_INPUT_BYTES; i++)
	{
		DigitalInput[i].byte = 0;
	}
	
	if(Expired(&TimerPcSim))
	{
		SimDigtal.Sim_Input = 0x00;
	}
	///< Inputs Message
	///< K1 Digital Inputs
	DigitalInput[0].bits.bit0 = MRK_K1_I10;
	DigitalInput[0].bits.bit1 = MRK_K1_I11;
	DigitalInput[0].bits.bit2 = MRK_K1_I12;
	DigitalInput[0].bits.bit3 = MRK_K1_I13;
	DigitalInput[0].bits.bit4 = MRK_K1_I14;
	DigitalInput[0].bits.bit5 = MRK_K1_I15;
	DigitalInput[0].bits.bit6 = MRK_K1_I16;
	DigitalInput[0].bits.bit7 = MRK_K1_I17;

	///< K2 Digital Inputs
	DigitalInput[1].bits.bit0 = MRK_K2_I10;
	DigitalInput[1].bits.bit1 = MRK_K2_I11;
	DigitalInput[1].bits.bit2 = MRK_K2_I12;
	DigitalInput[1].bits.bit3 = MRK_K2_I13;
	DigitalInput[1].bits.bit4 = MRK_K2_I14;
	DigitalInput[1].bits.bit5 = MRK_K2_I15;
	DigitalInput[1].bits.bit6 = MRK_K2_I16;
	DigitalInput[1].bits.bit7 = MRK_K2_I17;

	DigitalInput[2].bits.bit0 = MRK_K2_I20;
	DigitalInput[2].bits.bit1 = MRK_K2_I21;
	DigitalInput[2].bits.bit2 = MRK_K2_I22;
	DigitalInput[2].bits.bit3 = MRK_K2_I23;
	DigitalInput[2].bits.bit4 = MRK_K2_I24;
	DigitalInput[2].bits.bit5 = MRK_K2_I25;
	DigitalInput[2].bits.bit6 = MRK_K2_I26;
	DigitalInput[2].bits.bit7 = MRK_K2_I27;

	///< K3 Digital Inputs
	DigitalInput[3].bits.bit0 = MRK_K3_I110;
	DigitalInput[3].bits.bit1 = MRK_K3_I111;
	DigitalInput[3].bits.bit2 = MRK_K3_I112;
	DigitalInput[3].bits.bit3 = MRK_K3_I113;
	DigitalInput[3].bits.bit4 = MRK_K3_I114;
	DigitalInput[3].bits.bit5 = MRK_K3_I115;
	DigitalInput[3].bits.bit6 = MRK_K3_I116;
	DigitalInput[3].bits.bit7 = MRK_K3_I117;

	DigitalInput[4].bits.bit0 = MRK_K3_I120;
	DigitalInput[4].bits.bit1 = MRK_K3_I121;
	DigitalInput[4].bits.bit2 = MRK_K3_I122;
	DigitalInput[4].bits.bit3 = MRK_K3_I123;
	DigitalInput[4].bits.bit4 = MRK_K3_I124;
	DigitalInput[4].bits.bit5 = MRK_K3_I125;
	DigitalInput[4].bits.bit6 = MRK_K3_I126;
	DigitalInput[4].bits.bit7 = MRK_K3_I127;

	DigitalInput[5].bits.bit0 = MRK_K3_I130;
	DigitalInput[5].bits.bit1 = MRK_K3_I131;
	DigitalInput[5].bits.bit2 = MRK_K3_I132;
	DigitalInput[5].bits.bit3 = MRK_K3_I133;
	DigitalInput[5].bits.bit4 = MRK_K3_I134;
	DigitalInput[5].bits.bit5 = MRK_K3_I135;
	DigitalInput[5].bits.bit6 = MRK_K3_I136;
	DigitalInput[5].bits.bit7 = MRK_K3_I137;

	///< K4 Digital Inputs
	DigitalInput[6].bits.bit0 = MRK_K4_I210;
	DigitalInput[6].bits.bit1 = MRK_K4_I211;
	DigitalInput[6].bits.bit2 = MRK_K4_I212;
	DigitalInput[6].bits.bit3 = MRK_K4_I213;
	DigitalInput[6].bits.bit4 = MRK_K4_I214;
	DigitalInput[6].bits.bit5 = MRK_K4_I215;
	DigitalInput[6].bits.bit6 = MRK_K4_I216;
	DigitalInput[6].bits.bit7 = MRK_K4_I217;
	
	DigitalInput[7].bits.bit0 = MRK_K4_I220;
	DigitalInput[7].bits.bit1 = MRK_K4_I221;
	DigitalInput[7].bits.bit2 = MRK_K4_I222;
	DigitalInput[7].bits.bit3 = MRK_K4_I223;
	DigitalInput[7].bits.bit4 = MRK_K4_I224;
	DigitalInput[7].bits.bit5 = MRK_K4_I225;
	DigitalInput[7].bits.bit6 = MRK_K4_I226;
	DigitalInput[7].bits.bit7 = MRK_K4_I227;
	
	if(SimDigtal.Sim_Input==0xff)
	{
		for(i = 0; i < NUMBER_OF_DIGITAL_INPUT_BYTES; i++)
		{
			for(j = 0; j < 8; j++)
			{
				if(SimDigtal.SimEn_Input[i]& bitmask[j])
				{
					DigitalInput[i].byte &= ~bitmask[j];
					DigitalInput[i].byte |= (SimDigtal.SimVal_Input[i]& bitmask[j]);
				}
				else
				{
					SimDigtal.SimVal_Input[i] &= ~bitmask[j];
					SimDigtal.SimVal_Input[i] |= (DigitalInput[i].byte & bitmask[j]);
				}
			}
		}
	}
	else
	{
		for(i = 0; i < NUMBER_OF_DIGITAL_INPUT_BYTES; i++)
		{
			SimDigtal.SimVal_Input[i] = DigitalInput[i].byte;
		}
	}
	
}

/*************************************************************************
* Function Name	:	UpdateDigitalOutputs
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void UpdateDigitalOutputs(void)
{
	BYTE i,j;
	BYTE bitmask[8] ={1,2,4,8,0x10,0x20,0x40,0x80};
	for(i = 0; i < NUMBER_OF_DIGITAL_OUTPUT_BYTES; i++)
	{
		DigitalOutputReal[i].byte = 0;
	}
		
	if(Expired(&TimerPcSim))
	{
		SimDigtal.Sim_Output = 0x00;
	}
	///< Real Outputs Message
	///< K2 Outputs
	DigitalOutputReal[0].bits.bit0 = MRK_K2_O10_R;
	DigitalOutputReal[0].bits.bit1 = MRK_K2_O11_R;
	DigitalOutputReal[0].bits.bit2 = MRK_K2_O12_R;
	DigitalOutputReal[0].bits.bit3 = MRK_K2_O13_R;
	DigitalOutputReal[0].bits.bit4 = MRK_K2_O14_R;
	DigitalOutputReal[0].bits.bit5 = MRK_K2_O15_R;
//	DigitalOutputReal[0].bits.bit6 = MRK_K2_O16_R;
//	DigitalOutputReal[0].bits.bit7 = MRK_K2_O17_R;

	DigitalOutputReal[1].bits.bit0 = MRK_K2_O20_R;
	DigitalOutputReal[1].bits.bit1 = MRK_K2_O21_R;
	DigitalOutputReal[1].bits.bit2 = MRK_K2_O22_R;
	DigitalOutputReal[1].bits.bit3 = MRK_K2_O23_R;
	DigitalOutputReal[1].bits.bit4 = MRK_K2_O24_R;
	DigitalOutputReal[1].bits.bit5 = MRK_K2_O25_R;
//	DigitalOutputReal[0].bits.bit6 = MRK_K2_O26_R;
//	DigitalOutputReal[0].bits.bit7 = MRK_K2_O27_R;

	///<  K3 Outputs
	DigitalOutputReal[2].bits.bit0 = MRK_K3_O110_R;
	DigitalOutputReal[2].bits.bit1 = MRK_K3_O111_R;
	DigitalOutputReal[2].bits.bit2 = MRK_K3_O112_R;
	DigitalOutputReal[2].bits.bit3 = MRK_K3_O113_R;
	DigitalOutputReal[2].bits.bit4 = MRK_K3_O114_R;
	DigitalOutputReal[2].bits.bit5 = MRK_K3_O115_R;
	DigitalOutputReal[2].bits.bit6 = MRK_K3_O116_R;
	DigitalOutputReal[2].bits.bit7 = MRK_K3_O117_R;
	
	DigitalOutputReal[3].bits.bit0 = MRK_K3_O120_R;
	DigitalOutputReal[3].bits.bit1 = MRK_K3_O121_R;
	DigitalOutputReal[3].bits.bit2 = MRK_K3_O122_R;
	DigitalOutputReal[3].bits.bit3 = MRK_K3_O123_R;
	DigitalOutputReal[3].bits.bit4 = MRK_K3_O124_R;
	DigitalOutputReal[3].bits.bit5 = MRK_K3_O125_R;
	DigitalOutputReal[3].bits.bit6 = MRK_K3_O126_R;
	DigitalOutputReal[3].bits.bit7 = MRK_K3_O127_R;
	
	///< K4 Outputs
	DigitalOutputReal[4].bits.bit0 = MRK_K4_O210_R;
	DigitalOutputReal[4].bits.bit1 = MRK_K4_O211_R;
	DigitalOutputReal[4].bits.bit2 = MRK_K4_O212_R;
	DigitalOutputReal[4].bits.bit3 = MRK_K4_O213_R;
	DigitalOutputReal[4].bits.bit4 = MRK_K4_O214_R;
	DigitalOutputReal[4].bits.bit5 = MRK_K4_O215_R;
	DigitalOutputReal[4].bits.bit6 = MRK_K4_O216_R;
	DigitalOutputReal[4].bits.bit7 = MRK_K4_O217_R;
	
	DigitalOutputReal[5].bits.bit0 = MRK_K4_O220_R;
	DigitalOutputReal[5].bits.bit1 = MRK_K4_O221_R;
	DigitalOutputReal[5].bits.bit2 = MRK_K4_O222_R;
	DigitalOutputReal[5].bits.bit3 = MRK_K4_O223_R;
	DigitalOutputReal[5].bits.bit4 = MRK_K4_O224_R;
	DigitalOutputReal[5].bits.bit5 = MRK_K4_O225_R;
	DigitalOutputReal[5].bits.bit6 = MRK_K4_O226_R;
	DigitalOutputReal[5].bits.bit7 = MRK_K4_O227_R;
	
	//=====================================================================
	if(SimDigtal.Sim_Output==0xff)
	{
		for(i = 0; i < NUMBER_OF_DIGITAL_OUTPUT_BYTES; i++)
		{
			for(j = 0; j < 8; j++)
			{
				if(SimDigtal.SimEn_Output[i]& bitmask[j])
				{
					DigitalOutputCmd[i].byte &= ~bitmask[j];
					DigitalOutputCmd[i].byte |= (SimDigtal.SimVal_Output[i]& bitmask[j]);
				}
				else
				{
					SimDigtal.SimVal_Output[i] &= ~bitmask[j];
					SimDigtal.SimVal_Output[i] |= (DigitalOutputCmd[i].byte & bitmask[j]);
				}
				
			}
		}
	}
	else
	{
		for(i = 0; i < NUMBER_OF_DIGITAL_OUTPUT_BYTES; i++)
		{
			SimDigtal.SimVal_Output[i] = DigitalOutputCmd[i].byte;
		}
	}
	
	//=====================================================================
	///< Update Outputs Command
	///< K2 Outputs Cmd
	MRK_K2_O10_W = DigitalOutputCmd[0].bits.bit0;
	MRK_K2_O11_W = DigitalOutputCmd[0].bits.bit1;
	MRK_K2_O12_W = DigitalOutputCmd[0].bits.bit2;
	MRK_K2_O13_W = DigitalOutputCmd[0].bits.bit3;
	MRK_K2_O14_W = DigitalOutputCmd[0].bits.bit4;
	MRK_K2_O15_W = DigitalOutputCmd[0].bits.bit5;
//	MRK_K2_O16_W = DigitalOutputCmd[0].bits.bit6;
//	MRK_K2_O17_W = DigitalOutputCmd[0].bits.bit7;
	
	MRK_K2_O20_W = DigitalOutputCmd[1].bits.bit0;
	MRK_K2_O21_W = DigitalOutputCmd[1].bits.bit1;
	MRK_K2_O22_W = DigitalOutputCmd[1].bits.bit2;
	MRK_K2_O23_W = DigitalOutputCmd[1].bits.bit3;
	MRK_K2_O24_W = DigitalOutputCmd[1].bits.bit4;
	MRK_K2_O25_W = DigitalOutputCmd[1].bits.bit5;
//	MRK_K2_O26_W = DigitalOutputCmd[1].bits.bit6;
//	MRK_K2_O27_W = DigitalOutputCmd[1].bits.bit7;

///< K3 Outputs Cmd	
	MRK_K3_O110_W = DigitalOutputCmd[2].bits.bit0;
	MRK_K3_O111_W = DigitalOutputCmd[2].bits.bit1;
	MRK_K3_O112_W = DigitalOutputCmd[2].bits.bit2;
	MRK_K3_O113_W = DigitalOutputCmd[2].bits.bit3;
	MRK_K3_O114_W = DigitalOutputCmd[2].bits.bit4;
	MRK_K3_O115_W = DigitalOutputCmd[2].bits.bit5;
	MRK_K3_O116_W = DigitalOutputCmd[2].bits.bit6;
	MRK_K3_O117_W = DigitalOutputCmd[2].bits.bit7;
	
	MRK_K3_O120_W = DigitalOutputCmd[3].bits.bit0;
	MRK_K3_O121_W = DigitalOutputCmd[3].bits.bit1;
	MRK_K3_O122_W = DigitalOutputCmd[3].bits.bit2;
	MRK_K3_O123_W = DigitalOutputCmd[3].bits.bit3;
	MRK_K3_O124_W = DigitalOutputCmd[3].bits.bit4;
	MRK_K3_O125_W = DigitalOutputCmd[3].bits.bit5;
	MRK_K3_O126_W = DigitalOutputCmd[3].bits.bit6;
	MRK_K3_O127_W = DigitalOutputCmd[3].bits.bit7;
///< K4 Outputs Cmd		
	MRK_K4_O210_W = DigitalOutputCmd[4].bits.bit0;
	MRK_K4_O211_W = DigitalOutputCmd[4].bits.bit1;
	MRK_K4_O212_W = DigitalOutputCmd[4].bits.bit2;
	MRK_K4_O213_W = DigitalOutputCmd[4].bits.bit3;
	MRK_K4_O214_W = DigitalOutputCmd[4].bits.bit4;
	MRK_K4_O215_W = DigitalOutputCmd[4].bits.bit5;
	MRK_K4_O216_W = DigitalOutputCmd[4].bits.bit6;
	MRK_K4_O217_W = DigitalOutputCmd[4].bits.bit7;

	MRK_K4_O220_W = DigitalOutputCmd[5].bits.bit0;
	MRK_K4_O221_W = DigitalOutputCmd[5].bits.bit1;
	MRK_K4_O222_W = DigitalOutputCmd[5].bits.bit2;
	MRK_K4_O223_W = DigitalOutputCmd[5].bits.bit3;
	MRK_K4_O224_W = DigitalOutputCmd[5].bits.bit4;
	MRK_K4_O225_W = DigitalOutputCmd[5].bits.bit5;
	MRK_K4_O226_W = DigitalOutputCmd[5].bits.bit6;
	MRK_K4_O227_W = DigitalOutputCmd[5].bits.bit7;
	
}

/*************************************************************************
* Function Name	:	UpdateAnalogInput
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void UpdateAnalogInput(void)
{
	BYTE id;
	
	for(id = 0; id < NUMBER_OF_ANALOG_INPUT; id++)
	{
		DigitalAIInput[id] = (WORD)(*AnalogInputsConfig[id].value);
	}	
}
/*************************************************************************
* Function Name	:	UpdateAnalogOutput
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void UpdateAnalogOutput(void)
{
	BYTE id;
	SHORT *p = NULL;

	p = (SHORT*)&M35K2AO;
	
	for(id = 0; id < NUMBER_OF_ANALOG_OUTPUT; id++)
	{
		switch(AnalogOutputsConfig[id].channelId)
		{
			default:
			case AO_RETURN_DAMPER1:
				
				DigitalAOInput[id] = *(p + id);
				break;
			case AO_RETURN_DAMPER2:
				
				DigitalAOInput[id] = *(p + id);
				break;					
		}
	}	
}


/*************************************************************************
* Function Name	:	GetSimDigital
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
tSimDigtal *GetSimDigital(void)
{
	return (&SimDigtal);
}

/*************************************************************************
* Function Name	:	GetDigitalInputByte
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
UCHAR GetDigitalInputByte(UCHAR Byte)
{
	return(DigitalInput[Byte].byte);
}

/*************************************************************************
* Function Name	:	GetDigitalOutputByte
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
UCHAR GetDigitalOutputByte(UCHAR Byte)
{
	return(DigitalOutputReal[Byte].byte);
}







bool pcmonitor_damper_door_proc(uint8_t *input, int sizein, uint8_t *output, int* sizeout)
{
    /** @note input
        第3个byte		第4个byte～第5个byte					第6个byte～第37个byte
        0xFF表示有强制	总共2个byte，每个bit位的状态表示		总共32个byte，每四个byte表示对应的风门的需求开度
        0x00表示无强制	其对应的风门是否被强制，1表示被强制；	第6个byte～第29个byte：备用
                        0表示没有强制（第5个byte备用）			第30个byte～第33个byte：强制废排风门需求开度
    */

    /** @note output
        第3个byte～第n个byte
        总共n个byte，前32个byte每四个byte表示对应的风门的需求开度（浮点型数据），
                     后32个byte表示对应风门的实际开度（浮点型数据）
        第3个byte～第26个byte：备用
        第27个byte～第30个byte：废排风门需求开度
        第31个byte～第58个byte：备用
        第59个byte～第62个byte：废排风门当前开度
        第63个byte～第69个byte：备用
    */
    return 70;
}


bool pcmonitor_tcms_data_proc(uint8_t *input, int sizein, uint8_t *output, int* sizeout)
{
    /** @note output
        第4个byte～第51个byte
        总共48个byte(此处可变),数据结构见附件1
        第4个byte～第51个byte
        总共48个byte(此处可变),数据结构见附件2
    */
    return 52;
}


bool pcmonitor_tcms_info_proc(uint8_t *input, int sizein, uint8_t *output, int* sizeout)
{
    /** @note  output
        第3个byte～第14个byte(长度不固定)
        总共12个byte，第3个Byte表示车型
    */
    return 15;
}



/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/


