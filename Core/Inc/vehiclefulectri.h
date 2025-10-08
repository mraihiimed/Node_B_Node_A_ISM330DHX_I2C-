/*
 * vehiculefulelectric.h
 *
 *  Created on: Jul 28, 2025
 *      Author: Geek
 */


#ifndef INC_VEHICLEFULECTRI_H_
#define INC_VEHICLEFULECTRI_H_

#include "main.h"

// Structs
typedef struct {
	float  vehicleSpeed;
    uint8_t vehiclespeedstatus;
    float  VehicleTemp;
    float  VehiclePressure;
} vehicleInfo_T;

typedef struct {
	float EngineeRPM;//Scaled to 0.1 RPM, stored as uint16_t
	float EngineeTemp;//Scaled to 0.1 °C, stored as uint16_t
	float EngineePressure;//Scaled to 0.1 bar, stored as uint8_t
	float Engineeweight;//Scaled to 1 kg, stored as uint8_t

} EngineeInfo_T;

typedef struct {
	float  FuelWeight ;
    uint8_t FuelStatus ;
    float  FuelPressure ;// kPa (0-255)
    float  FuelLevel ; // 0-100 (%)
    float  FuelTemperature; //°C (0-255)
    uint8_t FuelQuality; // 0-3 (0=Poor , 1=Fair , 2=Good , 3=Excellent)
} FuelStatus_T;

typedef struct {
	float   BatteryVoltage; // Volts (0-255)
	float   BatteryCurrent; // Amps (0-255)
	float   BatteryTemp; // °C
	uint8_t BatteryHealth; // 0=Poor, 1=Fair , 2=Good, 3=Excellent
}BatteryStatus_T;

typedef struct{
	double GPS_Latitude; // Encoded (0-255)
	double GPS_Longitude; //Encoded (0-255)
	float GPS_Accuracy; //0-100 (%)
	uint8_t NavigationStatus; //0=Idle, 1=Routing, 2=Error

}NavigationStatus_T;

typedef struct {
	float  CabinTemp; // °C
	uint8_t FanSpeed;  //0-5
	uint8_t ACStatus; //0=Off, 1=On
	uint8_t AirQuality; // 0-3 (Poor to Excellent)
}ClimateControl_T;

typedef struct{
	float  TirePressureFL; //kPa
	float  TirePressureFR; // kPa
	float  TirePresseRL ; //kPa
	float  TirePressureRR; // kPa
}TireStatus_T;



// Global variables
extern vehicleInfo_T vehicleData;
extern EngineeInfo_T engineData;
extern FuelStatus_T fuelStatus;
extern TireStatus_T TireStatus;
extern ClimateControl_T  ClimateControl;
extern NavigationStatus_T NavigationStatus;
extern BatteryStatus_T BatteryStatus;

// Functions
void handleCANRxMessage(uint32_t id, uint8_t* data, uint8_t dlc);
/*******************************************/
void sendSystemStatusMessage(uint8_t status);
/**********************************************/
void sendFuelEconomyMessage(uint8_t status);//
void sendFuelStatusMessage(uint8_t status);//
void sendBatteryStatusMessage(uint8_t status);//
void sendNavigationStatusMessage(uint8_t status);//
void sendClimatControlMessage(uint8_t status);//
void sendTireStatusMessage(uint8_t status);//


/*********************/
void FuelStatus_Status(void);
/**********************/
void FuelEconomy_Ctrl(void);
void BatteryStatus_Status(void);
void NavigationStatus_Status(void);
void ClimatControl_Status(void);
void TireStatus_Status(void);
/**********Fixed*****************/
void sendEngineDataFrame(void);

/***********************************/
void PrintTelemetryStatus(vehicleInfo_T Vehcile);
void PrintFuelSystemStatus(FuelStatus_T engine_Vehcile_fuel);
void PrintBatteryStatus(BatteryStatus_T Vehcile_Battery);
void PrintNavigationStatus(NavigationStatus_T Vehcile_Navigation);
void PrintClimateControl(ClimateControl_T Vehcile_Climate);
void PrintTirePressure(TireStatus_T Vehcile_Tire);

/***********************************/
void PopulateTestTelemetryData(vehicleInfo_T* vehicleData,
EngineeInfo_T* engineData,
FuelStatus_T* fuelStatus,
TireStatus_T* TireStatus,
ClimateControl_T*  ClimateControl,
NavigationStatus_T* NavigationStatus,
BatteryStatus_T* BatteryStatus);

/*****************************************/
void PrintEngineStatus(EngineeInfo_T engine_Data);
/*****************************************/
#endif /* INC_VEHICLEFULECTRI_H_ */
