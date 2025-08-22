
#ifndef _SENSORS_H
#define _SENSORS_H

#include "UserApp_Type.h"

typedef enum
{
	SENSOR_FRESH_TEMP = 0,
	SENSOR_RETURN_TEMP1,
	SENSOR_RETURN_TEMP2,
	SENSOR_SUPPLY_TEMP1,
	SENSOR_SUPPLY_TEMP2,
	SENSOR_HPT1,
	SENSOR_HPT2,
	SENSOR_LPT1,
	SENSOR_LPT2,
	NUMBER_OF_SENSORS                           ///< Always last.
} tSensorId;
    
typedef struct
{
    S32    faultAckTime;      ///< Fault acknowledgement time. Cannot be a negative value. Default value = 5000.
    S32    faultRecTime;      ///< Fault recovery time. Cannot be a negative value. Default value = 1000.
    FLOAT  R_Min;             ///< Minimum allowed resistance value. Cannot be a negative value. Default value = 50.
    FLOAT  R_Max;             ///< Maximum allowed resistance value. Cannot be a negative value. Default value = 200000.
    FLOAT  T_opMin;           ///< Minimum temperature value of the operational range. Default value = -40.
    FLOAT  T_opMax;           ///< Maximum temperature value of the operational range. Default value = 60.
    FLOAT  T_frMin;           ///< Minimum temperature value of the "Fault-Reset" range. Default value = -35.
    FLOAT  T_frMax;           ///< Maximum temperature value of the "Fault-Reset" range. Default value = 55.
    BYTE   NumberOfSamples;   ///< Number fo samples used to calculate the filtered value. Default value = 5.
    FLOAT  a;                 ///< 'a' constant of the Steinhart-Hart equation. Default value =  1.471388e-3f.
    FLOAT  b;                 ///< 'b' constant of the Steinhart-Hart equation. Default value = 2.376138e-4f.
    FLOAT  c;                 ///< 'c' constant of the Steinhart-Hart equation. Default value = 1.051058e-7f.
    FLOAT  R1;                ///< Value of the pull-down resistor in the acquisition cirsuit. Default value = 2210.
    FLOAT  Gain;              ///< Gain value of the isolation circuit. Default value = 1.
    FLOAT  Offset;            ///< Offset value of the isolation circuit. Default value = 0.
    FLOAT  Vcc_adc;           ///< Supply voltage of the ADC. Default value = 5.
    FLOAT  Vcc_ain;           ///< Supply voltage of the analog input. Default value = 5.
} sTempSensor_001_Config;

typedef struct
{
    S32    faultAckTime;      ///< Fault acknowledgement time. Cannot be a negative value. Default value = 5000.
    S32    faultRecTime;      ///< Fault recovery time. Cannot be a negative value. Default value = 1000.
    FLOAT  R_Min;             ///< Minimum allowed resistance value. Cannot be a negative value. Default value = 50.
    FLOAT  R_Max;             ///< Maximum allowed resistance value. Cannot be a negative value. Default value = 200000.
    FLOAT  T_opMin;           ///< Minimum temperature value of the operational range. Default value = -50.
    FLOAT  T_opMax;           ///< Maximum temperature value of the operational range. Default value = 60.
    FLOAT  T_frMin;           ///< Minimum temperature value of the "Fault-Reset" range. Default value = -45.
    FLOAT  T_frMax;           ///< Maximum temperature value of the "Fault-Reset" range. Default value = 55.
    BYTE   NumberOfSamples;   ///< Number fo samples used to calculate the filtered value. Default value = 5.
    FLOAT  a;                 ///< 'a' constant of the Steinhart-Hart equation. Default value =  1.471388e-3f.
    FLOAT  b;                 ///< 'b' constant of the Steinhart-Hart equation. Default value = 2.376138e-4f.
    FLOAT  c;                 ///< 'c' constant of the Steinhart-Hart equation. Default value = 1.051058e-7f.
    FLOAT  R1;                ///< Value of the pull-down resistor in the acquisition cirsuit. Default value = 2210.
    FLOAT  Gain;              ///< Gain value of the isolation circuit. Default value = 1.
    FLOAT  Offset;            ///< Offset value of the isolation circuit. Default value = 0.
    FLOAT  Vcc_adc;           ///< Supply voltage of the ADC. Default value = 5.
    FLOAT  Vcc_ain;           ///< Supply voltage of the analog input. Default value = 5.
} sTempSensor_003_Config;

typedef struct
{
	S32     alarmAckTime;       ///< Sensor alarm acknowledgement time. Cannot be a negative value.Default value = 5000.
	S32     alarmRecTime;       ///< Sensor alarm recovery time. Cannot be a negative value. Default value = 1000.
	FLOAT   opRangeMax;         ///< Maximum CO2 concentration value of the operational range. Default value = 4900.
	FLOAT   opRangeMin;         ///< Minimum CO2 concentration value of the operational range. Default value = 100.
	FLOAT   alarmRstMax;        ///< Maximum CO2 concentration value of the "Alarm-Reset" range. Default value = 4850.
	FLOAT   alarmRstMin;        ///< Minimum CO2 concentration value of the "Alarm-Reset" range. Default value = 150.
	FLOAT   a;                  ///< Tranfer funtions constants. Default value = 1000.
	FLOAT   b;					///< Tranfer funtions constants. Default value = 0.
	BYTE    NumberOfSamples;    ///< Number fo samples used to calculate the filtered value. Default value = 5.
	FLOAT   Gain;               ///< Gain value of the isolation circuit. Default value = 1.
	FLOAT   Offset;             ///< Offset value of the isolation circuit. Default value = 0.
	FLOAT   Vcc_adc;            ///< Supply voltage of the ADC. Default value = 5.
} sCO2Senser_Config;

typedef struct
{
	S32    FaultAckTime;    ///< Fault acknowledgement time. Cannot be a negative value. Default value = 5000.
	S32    FaultRecTime;    ///< Fault recovery time. Cannot be a negative value. Default value = 5000.
	FLOAT  R_opMin;         ///< Minimum resistance value of the operational range. Default value = 300.
	FLOAT  R_opMax;         ///< Maximum resistance value of the operational range. Default value = 50000.
	FLOAT  R_frMin;         ///< Minimum resistance value of the "Fault-Reset" range. Default value = 400.
	FLOAT  R_frMax;         ///< Maximum resistance value of the "Fault-Reset" range. Default value = 49500.
	BYTE   NumberOfSamples; ///< Number fo samples used to calculate the filtered value. Default value = 5.
	FLOAT  R1;              ///< Value of the pull-down resistor in the acquisition circuit. Default value = 2200.
	FLOAT  Gain;            ///< Gain value of the adaption circuit. Default value = 1.
	FLOAT  Offset;          ///< Offset value of the adaption circuit. Default value = 0.
	FLOAT  Vref;            ///< Reference voltage of the adaption circuit (full scale voltage).Default value = 5.
} sResistor_Config;

typedef struct
{
	S32     alarmAckTime;       ///< Sensor alarm acknowledgement time. Cannot be a negative value.Default value = 5000.
	S32     alarmRecTime;       ///< Sensor alarm recovery time. Cannot be a negative value. Default value = 1000.
	FLOAT   opRangeMax;         ///< Maximum CO2 concentration value of the operational range. Default value = 35.
	FLOAT   opRangeMin;         ///< Minimum CO2 concentration value of the operational range. Default value = 0.
	FLOAT   alarmRstMax;        ///< Maximum CO2 concentration value of the "Alarm-Reset" range. Default value = 30.
	FLOAT   alarmRstMin;        ///< Minimum CO2 concentration value of the "Alarm-Reset" range. Default value = 2.
	FLOAT   a;					///< Tranfer funtions constants. Default value = 9.7925.
	FLOAT   b;					///< Tranfer funtions constants. Default value = -9.6166.
	BYTE    NumberOfSamples;    ///< Number fo samples used to calculate the filtered value. Default value = 5.
	FLOAT   Gain;               ///< Gain value of the isolation circuit. Default value = 1.
	FLOAT   Offset;             ///< Offset value of the isolation circuit. Default value = 0.
	FLOAT   Vcc_adc;            ///< Supply voltage of the ADC. Default value = 5.
} sPT001_Config;

extern void SensorInit(void);
extern void SensorProcess_100ms(void);
extern FLOAT SensorGetValue(tSensorId id);
extern bool SensorErrorDetected(tSensorId id);
extern bool pcmonitor_ain_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int* msgLenOut);
#endif
/***************************************************************************/
/*    End of file */
/***************************************************************************/

