#include "AC_FuelTank.h"

UAC_FuelTank::UAC_FuelTank()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetMaximalFuelValue(10);
	SetInitialFuelValue(GetMaximalFuelValue());
}

void UAC_FuelTank::AddFuel(int AddingValue)
{
	if (AddingValue < 0) return;
	
	if (FuelValue + AddingValue <= MaximalFuelValue)
		FuelValue += AddingValue;
	else
		FuelValue = MaximalFuelValue;
	
	F_FuelValue.Broadcast(FuelValue);
}

void UAC_FuelTank::ConsumeFuel(int ConsumeValue)
{
	if (ConsumeValue > 0) return;
	
	if (FuelValue - ConsumeValue >= 0)
		FuelValue -= ConsumeValue;
	else
		FuelValue = MinimalFuelValue;
	
	F_FuelValue.Broadcast(FuelValue);
}

