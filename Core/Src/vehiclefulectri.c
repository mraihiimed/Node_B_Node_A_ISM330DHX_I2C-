/*
 * vehiculefulelectric.c
 *
 *  Created on: Jul 28, 2025
 *      Author: Geek
 */



#include "vehiclefulectri.h"
#include "can.h"
#include "usart.h"
#include <string.h>  // Add this if not already included
#include <stdio.h>
// Global data storage
vehicleInfo_T vehicleData;
EngineeInfo_T engineData;
FuelStatus_T fuelStatus;
TireStatus_T TireStatus;
EngineeInfo_T EngineStatus;
ClimateControl_T  ClimateControl;
NavigationStatus_T NavigationStatus;
BatteryStatus_T BatteryStatus;

// Send fuel economy status
void sendFuelEconomyMessage(uint8_t status) {
    CAN_TxHeaderTypeDef TxHeader;
    uint8_t txData[8] = {0};
    uint32_t txMailbox;

    TxHeader.StdId = 0x500;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 1;

    txData[0] = status;

    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, txData, &txMailbox);
}
//Send Engine Status
void sendEngineStatusMessage(uint8_t status)
{
   CAN_TxHeaderTypeDef TxHeader;
   uint8_t txData[8] = {0};
   uint32_t txMailbox;

   TxHeader.StdId = 0x651;
   TxHeader.IDE = CAN_ID_STD;
   TxHeader.RTR = CAN_RTR_DATA;
   TxHeader.DLC = 1;

   txData[0] = status;

   HAL_CAN_AddTxMessage(&hcan1, &TxHeader, txData, &txMailbox);
}

// Send Final Aggregated System Status
void sendSystemStatusMessage(uint8_t status) {
    CAN_TxHeaderTypeDef TxHeader;
    uint8_t txData[8] = {0};
    uint32_t txMailbox;

    TxHeader.StdId = 0x6F0;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 1;

    txData[0] = status;

    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, txData, &txMailbox);
}
// Send fuel economy status
void sendFuelStatusMessage(uint8_t status) {
    CAN_TxHeaderTypeDef TxHeader;
    uint8_t txData[8] = {0};
    uint32_t txMailbox;

    TxHeader.StdId = 0x601;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 1;

    txData[0] = status;

    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, txData, &txMailbox);
}

// Send Battery Status status
void sendBatteryStatusMessage(uint8_t status) {
    CAN_TxHeaderTypeDef TxHeader;
    uint8_t txData[8] = {0};
    uint32_t txMailbox;

    TxHeader.StdId = 0x611;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 1;

    txData[0] = status;

    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, txData, &txMailbox);
}


// Send Navigation Status status
void sendNavigationStatusMessage(uint8_t status) {
    CAN_TxHeaderTypeDef TxHeader;
    uint8_t txData[8] = {0};
    uint32_t txMailbox;

    TxHeader.StdId = 0x621;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 1;

    txData[0] = status;

    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, txData, &txMailbox);
}

// Send Navigation Status status
void sendClimatControlMessage(uint8_t status) {
    CAN_TxHeaderTypeDef TxHeader;
    uint8_t txData[8] = {0};
    uint32_t txMailbox;

    TxHeader.StdId = 0x631;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 1;

    txData[0] = status;

    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, txData, &txMailbox);
}

// Send Tire Status status
void sendTireStatusMessage(uint8_t status) {
    CAN_TxHeaderTypeDef TxHeader;
    uint8_t txData[8] = {0};
    uint32_t txMailbox;

    TxHeader.StdId = 0x641;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 1;

    txData[0] = status;

    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, txData, &txMailbox);
}

 //Decision logic
void FuelEconomy_Ctrl(void) {
    uint8_t fuelEconomyStatus = 0;

    uint8_t EngineSpeed = engineData.EngineeRPM;
    uint8_t VehicleSpeed = vehicleData.vehicleSpeed;

    if (EngineSpeed > 100) {
        if (VehicleSpeed > 0 && VehicleSpeed < 30)
            fuelEconomyStatus = 0; //0x14
        else if (VehicleSpeed >= 30 && VehicleSpeed < 60)
            fuelEconomyStatus = 1; //0x32
        else if (VehicleSpeed >= 60 && VehicleSpeed < 90)
            fuelEconomyStatus = 2; //0x50
        else if (VehicleSpeed >= 90 && VehicleSpeed < 120)
           fuelEconomyStatus = 3; //0x64
        else if (VehicleSpeed >= 120 && VehicleSpeed < 160)
            fuelEconomyStatus = 4;//0x82
        else if (VehicleSpeed >= 160 && VehicleSpeed < 200)
            fuelEconomyStatus = 5;//0xB4

        sendFuelEconomyMessage(fuelEconomyStatus);
    }
}
/*****************************/

/*****************************/


void FuelStatus_Status(void)
{
    uint8_t fuelSts = 0;

    uint8_t  FuelWght = fuelStatus.FuelWeight;
    /*FuelStatus*/
    uint8_t FuelPr = fuelStatus.FuelPressure;
    uint8_t level = fuelStatus.FuelLevel;
    uint8_t temp = fuelStatus.FuelTemperature;
    uint8_t qual = fuelStatus.FuelQuality;

   if(FuelWght>5){ // 0006
     /*        0x0A                      0x09         0x00          0x5A */
	 if((FuelPr>5 && FuelPr<10) &&  (level <10 || qual == 0 || temp > 80 ) )
    	fuelSts = 1;
    else if ((FuelPr >=10 && FuelPr <20) && (((level < 30 ) && (qual <= 1) )  || temp > 60))
    	fuelSts = 2; // 0x0A
    else if (FuelPr >= 20 && FuelPr <=25)
    	fuelSts = 3; //0x14
   }
    sendFuelStatusMessage(fuelSts);

}

void BatteryStatus_Status(void)
{
	uint8_t batteryStatusCode;

	uint8_t BVoltage =   BatteryStatus.BatteryVoltage;
	uint8_t BCurrent =   BatteryStatus.BatteryCurrent;
	uint8_t BHealth  =   BatteryStatus.BatteryHealth;
	uint8_t BTemp    =   BatteryStatus.BatteryTemp;
    if(BVoltage <11.5)
    {
    	batteryStatusCode = 0;
    	/**/
    }
    else
    {
	   if( BCurrent < 10 || BHealth == 0 || BTemp > 60)
		  batteryStatusCode = 3;
	   else if (BCurrent >= 10 || BHealth == 1 || BTemp > 50)
		  batteryStatusCode = 2;
	   else
		  batteryStatusCode = 1;
    }

	 sendBatteryStatusMessage(batteryStatusCode);
}

void ClimatControl_Status(void)
{
	uint8_t ClimateStatusCode;

	uint8_t ClimatStatus = ClimateControl.ACStatus;
	uint8_t ClimatAQuality = ClimateControl.AirQuality;
	uint8_t ClimatCTemp = ClimateControl.CabinTemp;
	uint8_t ClimatFSpeed = ClimateControl.FanSpeed;

	if(ClimatCTemp >35 ||ClimatAQuality == 0 ||  ClimatStatus == 0 || ClimatFSpeed == 90)
		ClimateStatusCode = 2;
	else
		ClimateStatusCode = 0;

	 sendClimatControlMessage(ClimateStatusCode);
}

void NavigationStatus_Status(void)
{
	uint8_t navigationStatusCode;


	uint8_t NGPSAccuracy =  NavigationStatus.GPS_Accuracy;
	uint8_t NGPSLatitude =  NavigationStatus.GPS_Latitude;
	uint8_t NGPSLongitude =  NavigationStatus.GPS_Longitude;
	uint8_t NStatus =  NavigationStatus.NavigationStatus;


	if(NStatus == 2 || NGPSAccuracy<30  || NGPSLatitude <30 || NGPSLongitude <20)

		navigationStatusCode=2;
	else
		navigationStatusCode=0;

	sendNavigationStatusMessage(navigationStatusCode);
}

void TireStatus_Status(void)
{
	uint8_t tireStatusCode=0;



	uint8_t  TPressRl = TireStatus.TirePresseRL;
	uint8_t  TPressFl = TireStatus.TirePressureFL;
	uint8_t  TPressFr = TireStatus.TirePressureFR;
	uint8_t  TPressRr = TireStatus.TirePressureRR;



	if(TPressFl <30 || TPressFr <30 || TPressRl <30 || TPressRr <30 )
	{
		tireStatusCode =2;
	}
	else
	{
		tireStatusCode =1;
	}

	 sendTireStatusMessage(tireStatusCode);
}

// Called from RX callback
void handleCANRxMessage(uint32_t id, uint8_t* data, uint8_t dlc)
{
    if (id == 0x200 && dlc >= sizeof(vehicleInfo_T))
    {
        memcpy(&vehicleData, data, sizeof(vehicleInfo_T));
    }
    else if (id == 0x300 && dlc >= sizeof(EngineeInfo_T))
    {
        memcpy(&engineData, data, sizeof(EngineeInfo_T));
    }
    else if (id == 0x600 && dlc >= sizeof(FuelStatus_T))
	{
		memcpy(&fuelStatus, data, sizeof(FuelStatus_T));
	}
    else if (id ==0x641  && dlc >= sizeof(TireStatus_T))
	{
		memcpy(&TireStatus, data, sizeof(TireStatus_T));
	}
    else if (id ==0x631  && dlc >= sizeof(ClimateControl_T))
	{
		memcpy(&ClimateControl, data, sizeof(ClimateControl_T));
	}
    else if (id ==0x621  && dlc >= sizeof(NavigationStatus_T))
	{
		memcpy(&NavigationStatus, data, sizeof(NavigationStatus_T));
	}
    else if (id == 0x611  && dlc >= sizeof(BatteryStatus_T))
   	{
   		memcpy(&BatteryStatus, data, sizeof(BatteryStatus_T));
   	}


    FuelStatus_Status();
    FuelEconomy_Ctrl();
    BatteryStatus_Status();
    NavigationStatus_Status();
    ClimatControl_Status();
    TireStatus_Status();


}
void PrintTelemetryStatus(vehicleInfo_T Vehcile) {
	printf("=== Vehicle Telemetry ===\r\n");
    printf("\nVehicle Speed: %.2f \r\n", Vehcile.vehicleSpeed);
    printf("Vehicle Speed Status:  %d \r\n", Vehcile.vehiclespeedstatus);
    printf("Vehicle Temp:  %.2f \r\n", Vehcile.VehicleTemp);
    printf("Vehicle Speed Pressure:  %.2f \r\n", Vehcile.VehiclePressure);
}

void PrintEngineStatus(EngineeInfo_T engine_Data){
	printf("=== Vehicle Engine ===\r\n");
	printf("\nEngine route per minute: %.2f \r\n", engine_Data.EngineeRPM);
	printf("Engine Temperature: %.2f \r\n", engine_Data.EngineeTemp);
	printf("Engine Pressure:  %.2f \r\n", engine_Data.EngineePressure);
	printf("Engine Weight:  %.2f \r\n", engine_Data.Engineeweight);
}

void PrintFuelSystemStatus(FuelStatus_T engine_Vehcile_fuel)
{
    printf("\n=== Fuel System ===\r\n");
    printf("\nFuel Weight: %.2f \r\n", engine_Vehcile_fuel.FuelWeight);
    printf("Fuel Status: %d \r\n", engine_Vehcile_fuel.FuelStatus);
    printf("Fuel Pressure:  %.2f kPa\r\n", engine_Vehcile_fuel.FuelPressure);
    printf("Fuel Level:  %.2f \r\n", engine_Vehcile_fuel.FuelLevel);
    printf("Fuel Temperature:  %.2f °C\r\n",engine_Vehcile_fuel.FuelTemperature);
    printf("Fuel Quality: %d \r\n", engine_Vehcile_fuel.FuelQuality);
}
void PrintBatteryStatus(BatteryStatus_T Vehcile_Battery)
{
    printf("\n=== Battery ===\r\n");
    printf("\nVoltage:  %.2f V\r\n", Vehcile_Battery.BatteryVoltage);
    printf("Current:  %.2f A\r\n", Vehcile_Battery.BatteryCurrent);
    printf("Temperature:  %.2f °C\r\n", Vehcile_Battery.BatteryTemp);
    printf("Health:  %d \r\n", Vehcile_Battery.BatteryHealth);
}
void PrintNavigationStatus(NavigationStatus_T Vehcile_Navigation)
{
    printf("\n=== Navigation ===\r\n");
    printf("\nLatitude: %.6f\r\n", Vehcile_Navigation.GPS_Latitude);
    printf("Longitude: %.6f\r\n", Vehcile_Navigation.GPS_Longitude);
    printf("Accuracy: %.2f m\r\n", Vehcile_Navigation.GPS_Accuracy);
    printf("Navigation Status: %d\r\n", Vehcile_Navigation.NavigationStatus);
}
void PrintClimateControl(ClimateControl_T Vehcile_Climate)
{
    printf("\n=== Climate Control ===\r\n");
    printf("\nCabin Temperature:  %.2f °C\r\n", Vehcile_Climate.CabinTemp);
    printf("AC Status: %d\r\n", Vehcile_Climate.ACStatus);
    printf("Fan Speed: %d\r\n", Vehcile_Climate.FanSpeed );
    printf("Air Quality: %d\r\n", Vehcile_Climate.AirQuality);
}
void PrintTirePressure(TireStatus_T Vehcile_Tire)
{
printf("\n=== Tire Pressure ===\r\n");
printf("\nFront Left: %.2f psi\r\n", Vehcile_Tire.TirePressureFL);
printf("Front Right:%.2f psi\r\n", Vehcile_Tire.TirePressureFR);
printf("Rear Left:  %.2f psi\r\n", Vehcile_Tire.TirePresseRL);
printf("Rear Right: %.2f psi\r\n", Vehcile_Tire.TirePressureRR);
}

void PopulateTestTelemetryData(vehicleInfo_T* vehicleData,
EngineeInfo_T* engineData,
FuelStatus_T* fuelStatus,
TireStatus_T* TireStatus,
ClimateControl_T*  ClimateControl,
NavigationStatus_T* NavigationStatus,
BatteryStatus_T* BatteryStatus)
{
    vehicleData->vehicleSpeed = 88.0;
    vehicleData->vehiclespeedstatus = 1;
    vehicleData->VehicleTemp = 36.5;
    vehicleData->VehiclePressure = 101.3;

    engineData->EngineeRPM=1.0;
    engineData->EngineeTemp=2.0;
	engineData->EngineePressure=5.1;
	engineData->Engineeweight=3.0;

	fuelStatus->FuelWeight=102.30;
	fuelStatus->FuelStatus=1;
    fuelStatus->FuelPressure = 3.2;
    fuelStatus->FuelLevel = 75.0;
    fuelStatus->FuelTemperature = 25.0;
    fuelStatus->FuelQuality = 1;

    BatteryStatus->BatteryVoltage = 12.6;
    BatteryStatus->BatteryCurrent = 1.5;
    BatteryStatus->BatteryHealth = 2;
    BatteryStatus->BatteryTemp = 30.0;

    NavigationStatus->GPS_Latitude = 50.1109;
    NavigationStatus->GPS_Longitude = 8.6821;
    NavigationStatus->GPS_Accuracy = 5.0;
    NavigationStatus->NavigationStatus = 1;

    ClimateControl->ACStatus = 1;
    ClimateControl->CabinTemp = 22.0;
    ClimateControl->FanSpeed = 3;
    ClimateControl->AirQuality = 1;

    TireStatus->TirePressureFL = 32.0;
    TireStatus->TirePressureFR = 32.0;
    TireStatus->TirePresseRL = 30.5;
    TireStatus->TirePressureRR = 30.5;
}
