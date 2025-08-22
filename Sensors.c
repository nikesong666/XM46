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

#define ACTIVITY_SENSORTIMEOUT        30000       // 30 seconds

#define MAX_NUMBER_OF_SENSORS   			24

typedef enum
{
	SENSOR_NOT_USED = 0,            ///< Not used sensor
	SENSOR_NTC_2K2PU_10KPD,         ///< 2K2 NTC sensor (pull-up) with 10K pull-down resistor
	SENSOR_NTC_2K2PU_2K2PD,         ///< 2K2 NTC sensor (pull-down) with 2K21 pull-up resistor
	SENSOR_NTC5K_2K2PU_2K2PD,		///< 5K  NTC sensor (pull-down) with 2K21 pull-up resistor
	SENSOR_NTC10K_2K2PU_2K2PD,		///< 10K  NTC sensor 
	SENSOR_DIRECT_IN,                     ///
	SENSOR_CO2,		                ///< CO2 sensor        
	SENSOR_PRESSURE_HP,             ///< High pressure sensor
	SENSOR_PRESSURE_LP,             ///< Low pressure sensor
	SENSOR_RESISTOR1,				/// 5K
	SENSOR_RESISTOR,
	SENSOR_FDT,
	SENSOR_DAMPER,
	NUMBER_OF_SENSOR_TYPES          ///< Always last.
} tSensorType;

typedef enum
{
	CYCLE_100_ms = 0,               ///< 100 ms cycle
	CYCLE_1_sec                     ///< 1 second cycle
} tSensorCycle;

typedef struct
{
	tSensorType             type;               ///< Type of sensor
	tAnalogInputs   				input;              ///< Input line where the sensor is connected
	tSensorCycle            processRate;        ///< Defines how often the module 'process' method is executed
	bool                    compensateSupply;   ///< 'true' if the error in the sensor supply shall be compensated using the calibration input
} tSensorConfig;
		
typedef struct
{
	void                   *Module;             ///< Module managing the sensor.
	FLOAT                   MeasuredValue;      ///< Value measured by the sensor.
	FLOAT                   SimulatedValue;     ///< Value simulated in the PC monitor.
	bool                    ErrorDetected;      ///< 'true' if an error has been detected in the module
	bool                    ErrorSimulated;     ///< 'true' if an error has been simulated in the PC monitor
	bool                    SimulationActive;   ///< 'true' if the value is been forced by the PC monitor
} tSensorControl;


/****************************************************************************
    Variables
****************************************************************************/
static const sTempSensor_001_Config Config_NTC_2K2PU_10KPD =
{
	/* S32    faultAckTime      */    5000,             // 5 seconds
	/* S32    faultRecTime      */    1000,             // 1 second
	/* FLOAT  R_Min             */      50.0,           // 50 ohms, equivalent to 142 degrees (aprox)
	/* FLOAT  R_Max             */  200000.0,           // 200kohm, => -54 degrees (aprox)
	/* FLOAT  T_opMin           */     -40.0,           // -50 degrees
	/* FLOAT  T_opMax           */      70.0,           //  60 degrees
	/* FLOAT  T_frMin           */     -35.0,           // -45 degrees
	/* FLOAT  T_frMax           */      65.0,           //  55 degrees
	/* BYTE   NumberOfSamples   */       5,
	/* FLOAT  a                 */       1.471388e-3f,  // a parameter.
	/* FLOAT  b                 */       2.376138e-4f,  // b parameter
	/* FLOAT  c                 */       1.051058e-7f,  // c parameter
	/* FLOAT  R1                */   10000.0f,          // R1
	/* FLOAT  Gain              */       1.0f,          // Gain
	/* FLOAT  Offset            */       0.0f,          // Offset
	/* FLOAT  Vcc_adc           */       5.0f,          // Supply voltage of the ADC
	/* FLOAT  Vcc_ain           */       5.0f           // Supply voltage of the analog input
};

/// Configuration for 2k2 NTC sensors connected as pull-down with 2k2 pull-down resistors.
/// @todo       Update the configuration to meet your project needs.
static const sTempSensor_003_Config Config_NTC_2K2PU_2K2PD =
{
	/* S32    faultAckTime      */    5000,             // 5 seconds
	/* S32    faultRecTime      */    1000,             // 1 second
	/* FLOAT  R_Min             */      50.0,           // 50 ohms, equivalent to 142 degrees (aprox)
	/* FLOAT  R_Max             */  200000.0,           // 200kohm, => -54 degrees (aprox)
	/* FLOAT  T_opMin           */     -40.0,           // -50 degrees
	/* FLOAT  T_opMax           */      70.0,           //  60 degrees
	/* FLOAT  T_frMin           */     -35.0,           // -45 degrees
	/* FLOAT  T_frMax           */      65.0,           //  55 degrees
	/* BYTE   NumberOfSamples   */       5,
	/* FLOAT  a                 */       1.471388e-3f,  // a parameter.
	/* FLOAT  b                 */       2.376138e-4f,  // b parameter
	/* FLOAT  c                 */       1.051058e-7f,  // c parameter
	/* FLOAT  R1                */    2210.0f,         // R1
	/* FLOAT  Gain              */       1.0f,          // Gain
	/* FLOAT  Offset            */       0.0f,          // Offset
	/* FLOAT  Vcc_adc           */       5.0f,          // Supply voltage of the ADC
	/* FLOAT  Vcc_ain           */       5.0f,          // Supply voltage of the analog input
};

static const sTempSensor_003_Config Config_NTC5K_2K2PU_2K2PD =
{
/* S32    faultAckTime      */    5000,             // 5 seconds
	/* S32    faultRecTime      */    1000,             // 1 second
	/* FLOAT  R_Min             */      50.0f,           // 50 ohms, equivalent to 142 degrees (aprox)
	/* FLOAT  R_Max             */  200000.0f,           // 200kohm, => -54 degrees (aprox)
	/* FLOAT  T_opMin           */     -50.0f,           // -50 degrees
	/* FLOAT  T_opMax           */      80.0f,           //  60 degrees
	/* FLOAT  T_frMin           */     -45.0f,           // -45 degrees
	/* FLOAT  T_frMax           */      75.0f,           //  55 degrees
	/* BYTE   NumberOfSamples   */       5,
	/* FLOAT  a                 */       1.3016839e-3f,  // a parameter.
	/* FLOAT  b                 */       2.3474663e-4f,  // b parameter
	/* FLOAT  c                 */       0.8569931e-7f,  // c parameter
	/* FLOAT  R1                */       2210.0f,          // R1
	/* FLOAT  Gain              */       1.0f,          // Gain
	/* FLOAT  Offset            */       0.0f,          // Offset
	/* FLOAT  Vcc_adc           */       5.0f,          // Supply voltage of the ADC
	/* FLOAT  Vcc_ain           */       5.0f           // Supply voltage of the analog input
};

static const sTempSensor_003_Config Config_NTC10K_2K2PU_2K2PD =
{
/* S32    faultAckTime      */    5000,             // 5 seconds
	/* S32    faultRecTime      */    1000,             // 1 second
	/* FLOAT  R_Min             */      50.0f,           // 50 ohms, equivalent to 142 degrees (aprox)
	/* FLOAT  R_Max             */  200000.0f,           // 200kohm, => -54 degrees (aprox)
	/* FLOAT  T_opMin           */     -50.0f,           // -50 degrees
	/* FLOAT  T_opMax           */      80.0f,           //  60 degrees
	/* FLOAT  T_frMin           */     -45.0f,           // -45 degrees
	/* FLOAT  T_frMax           */      75.0f,           //  55 degrees
	/* BYTE   NumberOfSamples   */       5,
	/* FLOAT  a                 */       1.1415408e-3f,  // a parameter.
	/* FLOAT  b                 */       2.3248740e-4f,  // b parameter
	/* FLOAT  c                 */       0.9111219e-7f,  // c parameter
	/* FLOAT  R1                */       2210.0f,          // R1
	/* FLOAT  Gain              */       1.0f,          // Gain
	/* FLOAT  Offset            */       0.0f,          // Offset
	/* FLOAT  Vcc_adc           */       5.0f,          // Supply voltage of the ADC
	/* FLOAT  Vcc_ain           */       5.0f           // Supply voltage of the analog input
};
///// Configuration for CO2 sensors.
static const sCO2Senser_Config Config_CO2 =
{
	/* S32      alarmAckTime    */    5000,             // 5 seconds
	/* S32      alarmRecTime    */    1000,             // 1 second
	/* FLOAT    opRangeMax      */    2500.0,           // 4900 ppm
	/* FLOAT    opRangeMin      */     100.0,           // 100 ppm
	/* FLOAT    alarmRstMax     */    2000.0,           // 4850 ppm
	/* FLOAT    alarmRstMin     */     150.0,           // 150 ppm
	/* FLOAT    a               */    200.0f,          // a parameter (ppm/V).
	/* FLOAT    b               */       0.0f,          // b parameter (ppm when there are 0V in the input)
	/* WORD     NumberOfSamples */      60,             // 60 samples
	/* FLOAT    Gain            */       1.0f,          // ideal circuit
	/* FLOAT    Offset          */       0.0f,          // ideal circuit
	/* FLOAT    Vcc_adc         */       5.0f,          // 5V volts if the full scale value
};


/// Configuration for high pressure transducers.
static const sPT001_Config Config_HP =
{
	/* S32      alarmAckTime    */		5000,               // 5 seconds
	/* S32      alarmRecTime    */		1000,               // 1 second
	/* FLOAT    opRangeMax      */      35.0f,				// 35 bars  (aprox 20 mA)
	/* FLOAT    opRangeMin      */      0.0f,				// 0 bars (aprox 4mA)
	/* FLOAT    alarmRstMax     */      30.0f,              // 30 bars (aprox 18mA)
	/* FLOAT    alarmRstMin     */      2.0f,				// 2 bars
	/* FLOAT    a               */      8.62f,				// a parameter (Bar/V).
	/* FLOAT    b               */      -4.29f,		// b parameter (Bars when there are 0V in the input)
	/* BYTE     NumberOfSamples */      5,					// 5 samples
	/* FLOAT    Gain            */      1.0f,				// ideal circuit
	/* FLOAT    Offset          */      0.0f,				// ideal circuit
	/* FLOAT    Vcc_adc         */      5.0f,				// 5V volts if the full scale value
};

/// Configuration for low pressure transducers.
static const sPT001_Config Config_LP =
{
	/* S32      alarmAckTime    */    5000,             // 5 seconds
	/* S32      alarmRecTime    */    1000,             // 1 second
	/* FLOAT    opRangeMax      */    20.0f,            // 13.8 bars + small tolerance
	/* FLOAT    opRangeMin      */    0.0f,             // 0.0 bars
	/* FLOAT    alarmRstMax     */    13.0f,            // 13.0 bars
	/* FLOAT    alarmRstMin     */    0.8f,             // 0.8 bars
	/* FLOAT    a               */    2.58f,			// a parameter (Bar/V).
	/* FLOAT    b               */    -2.29f,    // b parameter (Bars when there are 0V in the input)
	/* BYTE     NumberOfSamples */    5,                // 5 samples
	/* FLOAT    Gain            */    1.0f,             // ideal circuit
	/* FLOAT    Offset          */    0.0f,             // ideal circuit
	/* FLOAT    Vcc_adc         */    5.0f,             // 5V volts if the full scale value
};

static const tSensorConfig SensorsConfiguration[NUMBER_OF_SENSORS] =
{
	/* SENSOR_FRESH_TEMP */				{ SENSOR_NTC5K_2K2PU_2K2PD,		AI_UNIT1_FAT			, CYCLE_100_ms  , true },
	/* SENSOR_RETURN_TEMP1 */			{ SENSOR_NTC5K_2K2PU_2K2PD,		AI_UNIT1_RAT1			, CYCLE_100_ms  , true },
	/* SENSOR_RETURN_TEMP2	*/			{ SENSOR_NTC5K_2K2PU_2K2PD,		AI_UNIT1_RAT2			, CYCLE_100_ms  , true },
	/* SENSOR_SUPPLY_TEMP1	*/			{ SENSOR_NTC5K_2K2PU_2K2PD,		AI_UNIT1_SAT1			, CYCLE_100_ms  , true },
	/* SENSOR_SUPPLY_TEMP2 */			{ SENSOR_NTC5K_2K2PU_2K2PD,   	AI_UNIT1_SAT2			, CYCLE_100_ms  , true },
	/* SENSOR_HPT1 */					{ SENSOR_PRESSURE_HP,			AI_UNIT1_HP1			, CYCLE_100_ms  , true },
	/* SENSOR_HPT2 */					{ SENSOR_PRESSURE_HP,			AI_UNIT1_HP2			, CYCLE_100_ms  , true },
	/* SENSOR_LPT1 */					{ SENSOR_PRESSURE_LP,			AI_UNIT1_LP1			, CYCLE_100_ms  , true },
	/* SENSOR_LPT2 */					{ SENSOR_PRESSURE_LP,			AI_UNIT1_LP2			, CYCLE_100_ms  , true },
};
		
static tSensorControl SensorControl[NUMBER_OF_SENSORS] = {0};
static WORD Cycle = 0;
static SetTimerTypeDef TimerPcSimulation;

/*************************************************************************
**		Function																													**
*************************************************************************/
void SensorInit (void);
void SensorProcess_100ms(void);
FLOAT SensorGetValue (tSensorId id);
bool SensorErrorDetected(tSensorId id);
bool pcmonitor_ain_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int* msgLenOut);

/*************************************************************************
* Function Name	:	SensorInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SensorInit(void)
{
	tSensorId i;
	
	for(i = SENSOR_FRESH_TEMP; i < NUMBER_OF_SENSORS; i++)
	{
		SensorControl[i].MeasuredValue = 0.0f;
		SensorControl[i].SimulatedValue = 0.0f;
		SensorControl[i].ErrorDetected = false;
		SensorControl[i].ErrorSimulated = false;
		SensorControl[i].SimulationActive = false;
	}
	Cycle = 0;
	
	SetTimeout(&TimerPcSimulation, ACTIVITY_SENSORTIMEOUT);
	
}

/*************************************************************************
* Function Name	:	SensorProcess_100ms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SensorProcess_100ms(void)
{
	bool _1second_cycle = false;
	WORD i = 0;
	FLOAT adcInputValue = 0.0f;
	FLOAT value;
	
	Cycle ++;
	if (Cycle >= 10)
	{
		Cycle = 0;
		_1second_cycle = true;
	}	
	
	if(Expired(&TimerPcSimulation))
	{
		for (i = 0; i < NUMBER_OF_SENSORS; i++)
		{
			SensorControl[i].SimulationActive = false;
		}
	}
	
	for (i = 0; i < NUMBER_OF_SENSORS; i++)
	{
		if((SensorsConfiguration[i].processRate == CYCLE_100_ms) ||((SensorsConfiguration[i].processRate == CYCLE_1_sec) && (_1second_cycle)))   
		{
			if(i < NUMBER_OF_ANALOG_INPUT)
			{
				value = (FLOAT)GetAnalogInput(SensorsConfiguration[i].input);		
			}
			else
			{
				//value = MbmMapGetExvAIInfo((tMBMExvAIInfTyp)(i - SENSOR_UNIT1_SUCTION1)); 
			}
			
			switch (SensorsConfiguration[i].type)
			{
				case SENSOR_NTC_2K2PU_10KPD:
				
					break;                    
				case SENSOR_NTC_2K2PU_2K2PD:

					break;   
				case SENSOR_NTC5K_2K2PU_2K2PD:
					if(i < NUMBER_OF_ANALOG_INPUT)
					{
						if(value >= 4050.0f)
						{
							SensorControl[i].ErrorDetected = true;
						}
						else
						{
							adcInputValue = ((value*2210.0f)/(4095.0f - value));//Ohm
							
							SensorControl[i].MeasuredValue = (FLOAT)((1/(Config_NTC5K_2K2PU_2K2PD.a + (Config_NTC5K_2K2PU_2K2PD.b * log(adcInputValue)) 
																								+ (Config_NTC5K_2K2PU_2K2PD.c*(log(adcInputValue)*log(adcInputValue)*log(adcInputValue)))))-273.15f);
							if((SensorControl[i].MeasuredValue > Config_NTC5K_2K2PU_2K2PD.T_opMax) || (SensorControl[i].MeasuredValue < Config_NTC5K_2K2PU_2K2PD.T_opMin))
							{
								SensorControl[i].ErrorDetected = true;
							}
							else if((SensorControl[i].MeasuredValue <= Config_NTC5K_2K2PU_2K2PD.T_frMax) && (SensorControl[i].MeasuredValue >= Config_NTC5K_2K2PU_2K2PD.T_frMin) )
							{
								SensorControl[i].ErrorDetected = false;
							}
						}
						switch (i)
						{
						case SENSOR_FRESH_TEMP:
							SensorControl[i].MeasuredValue += ParamGet(PRM_FRESH_AIR_OFFSET);
							break;
						case SENSOR_RETURN_TEMP1:
						//case SENSOR_RETURN_TEMP2:
							value = SensorControl[i].MeasuredValue;				
							SensorControl[i].MeasuredValue = value + ParamGet(PRM_SALOON1_OFFSET);
//							else if (value>=30.0f && value<33.0f )
//							{
//								/* code */
//								//value =0.2f*value*value - 11.9f*value + 207.2f;
//							}
							
							//{
								//SensorControl[i].MeasuredValue += ParamGet(PRM_SALOON1_OFFSET);
							//}
							//SensorControl[i].MeasuredValue += ParamGet(PRM_SALOON1_OFFSET);
							break;
						case SENSOR_RETURN_TEMP2:
							value = SensorControl[i].MeasuredValue;
							SensorControl[i].MeasuredValue = value + ParamGet(PRM_SALOON2_OFFSET);
							break;
						default:
							break;
						}
					}
					else
					{
						SensorControl[i].MeasuredValue = value;
						
						if((SensorControl[i].MeasuredValue > Config_NTC5K_2K2PU_2K2PD.T_opMax) || (SensorControl[i].MeasuredValue < Config_NTC5K_2K2PU_2K2PD.T_opMin))
						{
							SensorControl[i].ErrorDetected = true;
						}
						else if((SensorControl[i].MeasuredValue <= Config_NTC5K_2K2PU_2K2PD.T_frMax) && (SensorControl[i].MeasuredValue >= Config_NTC5K_2K2PU_2K2PD.T_frMin) )
						{
							SensorControl[i].ErrorDetected = false;
						}
					}
					break;    
				case SENSOR_NTC10K_2K2PU_2K2PD:
					
					if(value >= 4050.0f)
					{
						SensorControl[i].ErrorDetected = true;
					}
					else
					{
						adcInputValue  = ((value*2210.0f)/(4095.0f - value));//Ohm
						SensorControl[i].MeasuredValue = (FLOAT)((1/(Config_NTC10K_2K2PU_2K2PD.a + (Config_NTC10K_2K2PU_2K2PD.b * log(adcInputValue)) + (Config_NTC10K_2K2PU_2K2PD.c*(log(adcInputValue)*log(adcInputValue)*log(adcInputValue)))))-273.15f);

						if((SensorControl[i].MeasuredValue > Config_NTC10K_2K2PU_2K2PD.T_opMax) || (SensorControl[i].MeasuredValue < Config_NTC10K_2K2PU_2K2PD.T_opMin))
						{
							SensorControl[i].ErrorDetected = true;
						}
						else if((SensorControl[i].MeasuredValue <= Config_NTC10K_2K2PU_2K2PD.T_frMax) && (SensorControl[i].MeasuredValue >= Config_NTC10K_2K2PU_2K2PD.T_frMin) )
						{
							SensorControl[i].ErrorDetected = false;
						}
					}
					break; 				
				case SENSOR_DIRECT_IN:
					if(value >= 4050.0f)
					{
						value= 4050.0f;
					}
				
					SensorControl[i].MeasuredValue = ((value*2210.0f)/(4095.0f - value));//Ohm;
					
					if((SensorControl[i].MeasuredValue > 7000.0f) || (SensorControl[i].MeasuredValue < 0.1f))
					{
						SensorControl[i].ErrorDetected = true;
					}
					else if((SensorControl[i].MeasuredValue <= 6500.0f) && (SensorControl[i].MeasuredValue >= 1.0f))
					{
						SensorControl[i].ErrorDetected = false;
					}
					break;
				case SENSOR_PRESSURE_HP:
//					SensorControl[i].MeasuredValue = (FLOAT)((4250*value) / 0xFFF - 425) * 0.01f;					
					value = value * 5.0f / 4095.0f;
					SensorControl[i].MeasuredValue = (Config_HP.a * value + Config_HP.b) * 1.05f;

					if((SensorControl[i].MeasuredValue >= Config_HP.opRangeMax) || (SensorControl[i].MeasuredValue <= Config_HP.opRangeMin))
					{
						SensorControl[i].ErrorDetected = true;
					}
					else if((SensorControl[i].MeasuredValue <= Config_HP.alarmRstMax) && (SensorControl[i].MeasuredValue >= Config_HP.alarmRstMin))
					{
						SensorControl[i].ErrorDetected = false;
					}
					break;
				case SENSOR_PRESSURE_LP:
					if(i < NUMBER_OF_ANALOG_INPUT)
					{
//					SensorControl[i].MeasuredValue = (FLOAT)((1275*value) / 0xFFF - 228) * 0.01f;	
						value = value * 5.0f / 4095.0f;
						SensorControl[i].MeasuredValue = (Config_LP.a * value + Config_LP.b);				
					}
					else
					{
						SensorControl[i].MeasuredValue = value;
					}
					
					if((SensorControl[i].MeasuredValue >= Config_LP.opRangeMax) || (SensorControl[i].MeasuredValue <= Config_LP.opRangeMin) )
					{
						SensorControl[i].ErrorDetected = true;
					}
					else if((SensorControl[i].MeasuredValue <= Config_LP.alarmRstMax) && (SensorControl[i].MeasuredValue >= Config_LP.alarmRstMin) )
					{
						SensorControl[i].ErrorDetected = false;
					}				
					break;
				case SENSOR_CO2: 
					value = value * 10.0f / 4095.0f;
					SensorControl[i].MeasuredValue = (Config_CO2.a * value - Config_CO2.b);				
					if((SensorControl[i].MeasuredValue >= Config_CO2.opRangeMax) || (SensorControl[i].MeasuredValue <= Config_CO2.opRangeMin) )
					{
						SensorControl[i].ErrorDetected = true;
					}
					else if((SensorControl[i].MeasuredValue <= Config_CO2.alarmRstMax) && (SensorControl[i].MeasuredValue >= Config_CO2.alarmRstMin) )
					{
						SensorControl[i].ErrorDetected = false;
					}						
					break;				
				case SENSOR_RESISTOR:
					
					break;
				case SENSOR_RESISTOR1:

					break;
				case SENSOR_DAMPER:

					break;				
				case SENSOR_FDT:

					break;
				default:
					
					break;
			}
		}
	}	
}
/*************************************************************************
* Function Name	:	SensorGetValue
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT SensorGetValue (tSensorId id)
{
	FLOAT result = 0.0f;     
	FLOAT offset = 0.0f;

	if (id < NUMBER_OF_SENSORS)
	{
		if ( (SensorControl[id].SimulationActive) && (!SensorControl[id].ErrorSimulated) )
		{
			result = SensorControl[id].SimulatedValue;
		}
		else if ( (!SensorControl[id].SimulationActive) && (!SensorControl[id].ErrorDetected) )
		{
			result = SensorControl[id].MeasuredValue + offset;
		}
	}
	return result;
}

/*************************************************************************
* Function Name	:	SensorErrorDetected
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool SensorErrorDetected(tSensorId id)
{
	bool result = true;     // initialize to error
	
	if (id < NUMBER_OF_SENSORS)
	{
			if (/*( SensorControl[id].Module != NULL) &&*/
					(((SensorControl[id].SimulationActive) && (!SensorControl[id].ErrorSimulated)) ||
						((!SensorControl[id].SimulationActive) && (!SensorControl[id].ErrorDetected))) 
					)
			{
					result = false;
			}
	}
	return result;
}

/*************************************************************************
* Function Name	:	pcmonitor_ain_proc
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool pcmonitor_ain_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int* msgLenOut)
{
	/** @note input
	第4个byte～第8个byte																					第9个byte～第168个byte
	总共5个byte，每个bit位的状态表示															总共160个byte，每四个byte表示对应的模拟输入量的值
	其对应的模拟输入量是否被强制，1表示被强制; 0表示没有强制
	*/

	/** @note output
			第4个byte～第163个byte
			总共160个byte，每四个byte表示对应的输入量的值（浮点型数据）
			第160个byte～第319个byte
			总共160个byte，每四个byte表示对应的模拟输入量的值（浮点型数据）
	
	*/
	bool result = false;
	DWORD aux_U32 = 0x00000000;
	FLOAT aux_value = 0.0f;
	BYTE i;
	
	if((msgDataIn != 0) && (msgLenIn > 0))
	{
		for( i = 0; i < NUMBER_OF_SENSORS; i++)
		{
			SensorControl[i].SimulationActive = (msgDataIn[1 + (i/8)] & (1<<(i%8))) ? true : false;

			aux_U32 = (msgDataIn[6 + (i * 4) + 0] * 0x01000000) +
								(msgDataIn[6 + (i * 4) + 1] * 0x00010000) +
								(msgDataIn[6 + (i * 4) + 2] * 0x00000100) +
								(msgDataIn[6 + (i * 4) + 3] * 0x00000001);
			
			*((DWORD*)(&aux_value)) = aux_U32;
			SensorControl[i].SimulatedValue = aux_value;

			if(SensorControl[i].SimulationActive)
			{
				switch (SensorsConfiguration[i].type)
				{
					case SENSOR_NTC_2K2PU_10KPD:
						if ((SensorControl[i].SimulatedValue > Config_NTC_2K2PU_10KPD.T_opMax) || (SensorControl[i].SimulatedValue < Config_NTC_2K2PU_10KPD.T_opMin) )
						{
							SensorControl[i].ErrorSimulated = true;
						}
						else if ((SensorControl[i].SimulatedValue <= Config_NTC_2K2PU_10KPD.T_frMax) && (SensorControl[i].SimulatedValue >= Config_NTC_2K2PU_10KPD.T_frMin) )
						{
							SensorControl[i].ErrorSimulated = false;
						}
						break; 
					case SENSOR_NTC_2K2PU_2K2PD: 
						if ((SensorControl[i].SimulatedValue > Config_NTC_2K2PU_2K2PD.T_opMax) || (SensorControl[i].SimulatedValue < Config_NTC_2K2PU_2K2PD.T_opMin) )
						{
							SensorControl[i].ErrorSimulated = true;
						}
						else if ((SensorControl[i].SimulatedValue <= Config_NTC_2K2PU_2K2PD.T_frMax) && (SensorControl[i].SimulatedValue >= Config_NTC_2K2PU_2K2PD.T_frMin) )
						{
							SensorControl[i].ErrorSimulated = false;
						}
						break; 
					case SENSOR_NTC5K_2K2PU_2K2PD: 
						if ((SensorControl[i].SimulatedValue > Config_NTC5K_2K2PU_2K2PD.T_opMax) || (SensorControl[i].SimulatedValue < Config_NTC5K_2K2PU_2K2PD.T_opMin) )
						{
							SensorControl[i].ErrorSimulated = true;
						}
						else if ((SensorControl[i].SimulatedValue <= Config_NTC5K_2K2PU_2K2PD.T_frMax) && (SensorControl[i].SimulatedValue >= Config_NTC5K_2K2PU_2K2PD.T_frMin) )
						{
							SensorControl[i].ErrorSimulated = false;
						}
						break; 
					case SENSOR_NTC10K_2K2PU_2K2PD: 
						if ((SensorControl[i].SimulatedValue > Config_NTC10K_2K2PU_2K2PD.T_opMax) || (SensorControl[i].SimulatedValue < Config_NTC10K_2K2PU_2K2PD.T_opMin) )
						{
							SensorControl[i].ErrorSimulated = true;
						}
						else if ((SensorControl[i].SimulatedValue <= Config_NTC10K_2K2PU_2K2PD.T_frMax) && (SensorControl[i].SimulatedValue >= Config_NTC10K_2K2PU_2K2PD.T_frMin) )
						{
							SensorControl[i].ErrorSimulated = false;
						}
						break; 
					case SENSOR_CO2: 
						if ((SensorControl[i].SimulatedValue >= Config_CO2.opRangeMax) || (SensorControl[i].SimulatedValue <= Config_CO2.opRangeMin) )
						{
							SensorControl[i].ErrorSimulated = true;
						}
						else if ((SensorControl[i].SimulatedValue <= Config_CO2.alarmRstMax) && (SensorControl[i].SimulatedValue >= Config_CO2.alarmRstMin) )
						{
							SensorControl[i].ErrorSimulated = false;
						}
						break; 
					case SENSOR_PRESSURE_HP: 
						if ((SensorControl[i].SimulatedValue >= Config_HP.opRangeMax) || (SensorControl[i].SimulatedValue <= Config_HP.opRangeMin) )
						{
							SensorControl[i].ErrorSimulated = true;
						}
						else if ((SensorControl[i].SimulatedValue <= Config_HP.alarmRstMax) && (SensorControl[i].SimulatedValue >= Config_HP.alarmRstMin) )
						{
							SensorControl[i].ErrorSimulated = false;
						}
						break; 
					case SENSOR_PRESSURE_LP: 
						if ((SensorControl[i].SimulatedValue >= Config_LP.opRangeMax) || (SensorControl[i].SimulatedValue <= Config_LP.opRangeMin) )
						{
							SensorControl[i].ErrorSimulated = true;
						}
						else if ((SensorControl[i].SimulatedValue <= Config_LP.alarmRstMax) && (SensorControl[i].SimulatedValue >= Config_LP.alarmRstMin) )
						{
							SensorControl[i].ErrorSimulated = false;
						}
						break; 
					case SENSOR_DIRECT_IN:
						if ((SensorControl[i].SimulatedValue > 100.0f) || (SensorControl[i].SimulatedValue < 0.1f))
						{
							SensorControl[i].ErrorSimulated = true;
						}
						else if ((SensorControl[i].SimulatedValue <= 100.0f) && (SensorControl[i].SimulatedValue >= 0.1f) )
						{
							SensorControl[i].ErrorSimulated = false;
						}
						break; 

					default:
						break;
				}
			}
			else
			{
				SensorControl[i].ErrorSimulated = SensorControl[i].ErrorDetected;
			}
		}
	}

	if((msgDataOut != 0) && (msgLenOut != 0))
	{
		memset(msgDataOut, 0, 350);
		*msgLenOut = 350;

		for (i = 0; i < NUMBER_OF_SENSORS; i++)
		{
			aux_value = SensorGetValue((tSensorId)i);

			aux_U32 = *((DWORD*)(&aux_value));
			msgDataOut[4 + (i*4) + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
			msgDataOut[4 + (i*4) + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
			msgDataOut[4 + (i*4) + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
			msgDataOut[4 + (i*4) + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
			if(SensorControl[i].SimulationActive)
			{
				aux_value = SensorControl[i].SimulatedValue;
			}
			aux_U32 = *((DWORD*)(&aux_value));
			msgDataOut[160 + (i*4) + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
			msgDataOut[160 + (i*4) + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
			msgDataOut[160 + (i*4) + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
			msgDataOut[160 + (i*4) + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		}
		
		result = true;
	}

	if(result)
	{
		SetTimeout(&TimerPcSimulation, ACTIVITY_SENSORTIMEOUT);
	}
	return result;
}

/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
