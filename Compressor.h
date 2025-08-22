
#ifndef _COMPRESSOR_H
#define _COMPRESSOR_H

#include "UserApp_Type.h"

#define COMP_STOP	0xAA
#define COMP_OFF	0x00

#define CM_COOL_C1						30
#define CM_COOL_C2						40
#define CM_COOL_C3						50
#define CM_COOL_C4						60
#define CM_COOL_C5						40
#define CM_COOL_C6						45
#define CM_COOL_C7						50
#define CM_COOL_C8						60
#define CM_COOL_C9						65

#define CM_COOL_C10						60
#define CM_COOL_C11						65



#define CM_HEAT_C1						30
#define CM_HEAT_C2						34
#define CM_HEAT_C3						3

#define CM_HEAT_C4						37
#define CM_HEAT_C5						40
#define CM_HEAT_C6						30
#define CM_HEAT_C7						30
#define CM_HEAT_C8						35
#define CM_HEAT_C9						35
#define CM_HEAT_C10						40


typedef enum
{
	SALOON1 = 0,  
	SALOON2,
	NUMBER_OF_UNTT
}tCmUnitId;

typedef enum
{
	CM1 = 0,             
	CM2,
	NUMBER_OF_COMPRESSORS 
}tCompressorId;

typedef enum
{
	ST_OFF = 0,                 ///< Idle state.
	ST_START_SEQUENCE,          ///< Executing the start sequence.
	ST_WAIT_PERMISSION,         ///< Waiting for the \ref tInputs::startEnable input.
	ST_STOP_1_SEQUENCE,         ///< Executing the stop 1 sequence.
	ST_STOP_2_SEQUENCE,         ///< Executing the stop 1 sequence.
	ST_ON                       ///< Active state (working at the appropriate power level).
} tState;
		
typedef enum
{
	CM_OFF = 0,                       ///< Command the compressor to stop
	HALF_POWER,                 ///< Command the compressor to run at low power (using bypass valve)
	FULL_POWER,                 ///< Command the compressor to run at full power
	NUMBER_OF_LEVELS            ///< Number of levels. Always last.
} tPower;
		
typedef enum
{
	CMD_STOP = 0,                   ///< Command to immediately stop the compressor.
	CMD_OFF,                        ///< Command to soft-stop the compressor (following the stop sequences).
	CMD_RUN,                        ///< Command to run the compressor (at the any power level).
}tCommand;

typedef enum
{
	STOP = 0,
	PERCENT_0, 
    PERCENT_17,
	PERCENT_25,
	PERCENT_40,
	PERCENT_50,
	PERCENT_60,
	PERCENT_70,
	PERCENT_80,
	PERCENT_100,
	PERCENT_110,
	PERCENT_PRE 

} tPowerLevel;

typedef enum
{
	FEQ_UP = 0,
	FEQ_KEEP = 1,
	FEQ_DOWN =2,
}eFeqRegSta;

typedef enum
{
	CM1_CBK = 0,
	CM1_FBK,
	CM1_FBK_LOCK,
	CM1_CONV_FLT,
	CM1_CONV_FLT_LOCK,
	CM1_OT,
	CM1_OT_LOCK,
	CM1_LP_LOCK,
	CM1_HP_LOCK,
	CM1_LP,
	CM1_HP,
	CM1_LP_SENSOR,
	CM1_LP_COOL_LOCK,
	CM1_ANY_FLT,

	CM2_CBK,
	CM2_FBK,
	CM2_FBK_LOCK,
	CM2_CONV_FLT, 
	CM2_CONV_FLT_LOCK,
	CM2_OT,
	CM2_OT_LOCK,
	EXV2_FLT,
	CM2_LP_LOCK,
	CM2_HP_LOCK,
	CM2_LP,
	CM2_HP,
	CM2_LP_SENSOR,
	CM2_LP_COOL_LOCK,
	CM2_ANY_FLT,
	NUMBER_OF_CM_ALM 
} tCmAlmId;


typedef enum
{
	UNKNOWN = 0,                ///< Not stopped or never stopped
	OFF_REQUESTED,              ///< Application requested to stopped
	STOP_BREAKER,               ///< Stopped because of breaker tripped
	STOP_PRESSURE_SWITCH,       ///< Stopped because of pressure switch activation
	STOP_PRESSURE_HIGH,         ///< Stopped because of too high pressure
	STOP_PRESSURE_LOW,          ///< Stopped because of too low pressure
	STOP_AIRFLOW,               ///< Stopped because no airflow detected
	STOP_POWER,                 ///< Stopped because no power detected
} tStopReason;
	
	
typedef struct
{
	OutputTypeDef						InvOn;
	OutputTypeDef						ContactorOn;
	InputTypeDef						InvFlt;
	InputTypeDef						ConnectorFBK;
	InputTypeDef						NoConnectorFBK;
	InputTypeDef						CircuitBreaker;	
	InputTypeDef						Klixon;
	InputTypeDef						Exv;
	InputTypeDef						HighPressureSwitch;	
	InputTypeDef						LowPressureSwitch;
	InputTypeDef						LowPressureSensor;
	tCommand							Cmd;
	tPower								powerLevel;
	tState								PreState;
	tState								NewState;
	tState								state;
	FunctionalState						RealDO;
	FaultTypeDef						LPS_LockFault;
	FaultTypeDef						HPS_LockFault;
	SetTimerTypeDef						Tmr_Stop_Seq;
}CompressorTypeDef;


typedef struct
{
	FLOAT   Bypass_LPT_TrigeVal; 
	FLOAT   Bypass_LPT_RestVal; 
	FLOAT   Bypass_HPT_TrigeVal; 
	FLOAT   Bypass_HPT_RestVal; 
	FLOAT   Cutoff_LPT_TrigeVal; 
	FLOAT   Cutoff_LPT_RestVal; 
	FLOAT   Cutoff_HPT_TrigeVal; 
	FLOAT   Cutoff_HPT_RestVal; 
} tPressurePretectParm;


extern void CompressorInit (void);
extern void CompressorProcess (void);
extern bool StartCompressor(tCompressorId id);
extern void ShutDownCompressor(tCompressorId id);
extern bool StopCompressor(tCompressorId id);
extern void SetCompressorFrequence(tCompressorId id);
extern WORD CalcCompressorConventFrequence(tCompressorId Id);
extern void SendFreqValueToFC(tCompressorId Id,WORD FreqValue);
extern bool CheckCompReadytoSart(tCompressorId Id);
extern bool CompressorInPerm(BYTE Unit);
extern bool CompressorCompOff(BYTE Unit);
extern bool CheckCompRunning(tCompressorId Id);
extern bool CheckCompReadytoStop(tCompressorId Id);
extern bool CompressorGetAlarms(tCmAlmId Id);
extern void CompressorSetPowerRequest (tCompressorId Id,tCommand cmd, tPower powerLevel);
extern DWORD GetCompressorProtectionTime(tCompressorId Id, bool *timetype);
extern BYTE CompressorGetCompSta(tCompressorId Id);
extern void CompressorManage_Comp(tCmUnitId id,BYTE Percent, BYTE Redunce);
extern void AnalogValAboveLimite(bool * pTrige, FLOAT In, FLOAT Limt_Trg, FLOAT Limt_Rst,bool Rst);
extern void AnalogValBlowLimite(bool * pTrige,FLOAT In, FLOAT Limt_Trg, FLOAT Limt_Rst, bool Rst);
extern void CompressorLpHpProction(void);
extern bool CompressorInhbCheck (tCompressorId id);
extern void CompressorSimRequest (tCompressorId id,bool En, WORD Freq,WORD speed);
extern void CompressorGetInvCmd(tCompressorId id,WORD * Freq, WORD *speed);
extern WORD GetComp_Freq(tCompressorId Id);
extern void CompressorGetInvCmd_Display(tCompressorId id,WORD * Freq1, WORD * speed1);
extern bool CompressorGetCompEnable(tCompressorId id);
extern bool LP11OverPressFlt(void);
extern bool HP11OverPressFlt(void);
extern bool LP12OverPressFlt(void);
extern bool HP12OverPressFlt(void);
extern bool LP21OverPressFlt(void);
extern bool HP21OverPressFlt(void);
extern bool LP22OverPressFlt(void);
extern bool HP22OverPressFlt(void);
extern bool GetUnit1SatProtecting(void);
extern bool GetUnit2SatProtecting(void);
extern bool GetLPBypProtecting(tCompressorId id);
extern bool GetHPBypProtecting(tCompressorId id);
extern void CompressorsTimeManagement(void);
extern void ResetFaultsCompressors(void);

#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
