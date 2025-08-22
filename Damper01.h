
#ifndef _Damper01_H
#define _Damper01_H

#include "UserApp_Type.h"
#include "AppTimer.h"

/****************************************************************************
	Constants, Types, and Classes Declarations
****************************************************************************/
#define DMP_DFA_001_DEFAUT_OPEN_TIME	40000 //
#define DMP_DFA_001_DEFAUT_CLOSE_TIME	40000 //

#define DMP_DFA_001_DEFAUT_CHANGE_POSITION		10000	//10 segundos

#define DMP_DFA_001_DEFAUT_MAX_VOLTS	7000
#define DMP_DFA_001_DEFAUT_MIN_VOLTS	1
#define DMP_DFA_001_DEFAUT_TOLERANCE	2	
#define DMP_DFA_001_DEFAUT_ALM_DIFF		5	

#define	DMP_DFA_001_DIRECT_VOLTAGE 	false	///<Calibration voltage feedback direct, voltage increase when damper oppening
#define	DMP_DFA_001_INVERSE_VOLTAGE	true	///<Calibration voltage feedback inverse, voltage decrease when damper oppening

#define DMP_OPEN_PECENT1   40
#define DMP_OPEN_PECENT2   70
#define DMP_OPEN_PECENT3   100

#define DMP_PALOAD_AW1   	24
#define DMP_PALOAD_AW2    48

typedef enum
{
	DMP_DFA_001_CALIBR_IDLE = 0,   
	DMP_DFA_001_CALIBR_REQ,         
	DMP_DFA_001_CALIBR_RUNNING,    
	DMP_DFA_001_CALIBR_DONE,       
	DMP_DFA_001_CALIBR_CANCELLED		
}tDMP_DFA_001_CalibrStatus;

typedef enum
{
	DMP_DFA_001_STOPPED = 0,	///< Damper motor stoped	    
	DMP_DFA_001_OPENING,       ///< Damper motor opening  
	DMP_DFA_001_CLOSING,       ///< Damper motor closing	
}tDMP_DFA_001_Status;

typedef struct 
{
	bool 			outputOpen;   ///< Output for openning damper is active
	bool 			outputClose;  ///< Output for openning damper is active
}sDMP_DFA_001_Outputs;

typedef struct 
{
	FLOAT 						feedbackVolts;  ///< Feedback damper position in volts
	bool 							feedbackOpen;    ///< Feedback digital input signal for full open position.
	bool 							feedbackClose;   ///< Feedback digital input signal for full closed position.
}sDMP_DFA_001_Inputs;

typedef struct 
{
	FLOAT 											calibrationOpenVoltage;  ///<voltage calibration value at Open position
	FLOAT 											calibrationCloseVoltage; ///<voltage calibration value at Close position
	tDMP_DFA_001_Status 				status;       ///< Damper motor status, stoped, closing or opening
	tDMP_DFA_001_CalibrStatus  	calibrStatus;  ///< Status of the calibration sequence
	bool 												errorOutOfRange;          ///< Feedback value is out of range
	bool 												errorTimeout;             ///< Damper has not reached requested position and timeout expired
	bool 												calibrationFault;		   ///< Damper calibration fault
	bool 												feedbackOpenFault;		   ///< Damper feedback full open fault
	bool 												feedbackCloseFault;	   ///< Damper feedback full closed fault
	bool 												damperInvertedFault;	   ///< Damper inverted fault. The damper direction does not match with the voltage feedback direction configured
	BYTE 												positionReq;   		   ///< position requested
	CHAR 												actualPosition;   		   ///< actual position of the damper
}sDMP_DFA_001_Status;

typedef struct
{
	S32						msecTimeoutOpen;   ///< Timeout in msec for opening the damper
	S32						msecTimeoutClose;  ///< Timeout in msec for closing the damper
	S32						msecChangePosition;  ///< Minimum time between position change
	FLOAT   			alarmMaxVolts;     ///< Feedback maximum allowed value in volts  
	FLOAT   			alarmMinVolts;     ///< Feedback minimum allowed value in volts
	FLOAT					Tolerance;			//
	FLOAT					Alm_Diff;			//
	bool					enableOpenFeedbackFault;  ///<Enable the full open feedback fault detection
	bool					enableCloseFeedbackFault; ///<Enable the full closed feedback fault detection
	bool					voltageVsPosition;	///<Analog feedback Vs position, DIRECT = voltage increase when damper open,INVERSE = voltage decrease when damper open
}sDMP_DFA_001_Config;

typedef struct
{
	SetTimerTypeDef 		timerMoving;         ///< Timer for stopping the motor if requested position is not reached
	SetTimerTypeDef 		timerFeedback;       ///< Timer for feedback full open or closed fault
	SetTimerTypeDef 		timerChangePosition; ///< Timer for minimum time between position change
	BYTE	   						positionRequested;  	///< Last position requested
	bool	   						disableChangeTimer;	///< disable the position change timer 
}sDMP_DFA_001_Control;


typedef struct 
{
	sDMP_DFA_001_Status	status;       ///< Stores current Status information of the damper
	sDMP_DFA_001_Inputs	inputs;       ///< Value of inputs to damper
	sDMP_DFA_001_Outputs	outputs;      ///< Value of outputs
	sDMP_DFA_001_Config	config;       ///< Configuration parameters of the damper
	sDMP_DFA_001_Control	control;      ///< Control information needed for Damper functionality
	FLOAT voltageOpen;
	FLOAT voltageClosed;	
	FLOAT vOpen;
	FLOAT vClose;
	bool calibrationRequested;
	bool callibrationCancelled;
	CHAR actualPosition;
	BYTE sequence;
}sAIDamper;


typedef enum
{
	UNIT1_FRESH1_DAMPER = 0,    
	UNIT1_FRESH2_DAMPER,    
	UNIT2_FRESH1_DAMPER,    
	UNIT2_FRESH2_DAMPER,
	NUMBER_OF_AI_DAMPERS,       
}tAIDamperTypes;

typedef struct
{
	bool Simulated;
	BYTE Simulate_Val;
	BYTE RequestDamperPosition;
	BYTE ActualPosition;
}tAIDamperPostion;

extern void AIDamperInit(void);
extern void AIDamperProcess(void);
extern void AIDamperSetPosition(tAIDamperTypes DamperType,BYTE position);
extern void AIDamperSetPositionSimulation(tAIDamperTypes DamperType,bool Simulate,BYTE Position);
extern BYTE AIDamperGetActualPosition(tAIDamperTypes DamperType);
extern BYTE AIDamperGetDemandPosition(tAIDamperTypes DamperType);
extern bool AIDamperGetAlarms(tAIDamperTypes DamperType);
extern void AIDamperStartCalibration(void);
extern bool IsAIDamperCalibrationRunning(tAIDamperTypes DamperType);



#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
