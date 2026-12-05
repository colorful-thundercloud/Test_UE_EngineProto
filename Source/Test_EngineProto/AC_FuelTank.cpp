#include "AC_FuelTank.h"

UAC_FuelTank::UAC_FuelTank()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UAC_FuelTank::BeginPlay()
{
	Super::BeginPlay();
}

void UAC_FuelTank::AddFuel(float AddingValue)
{
	if (CurrentFuelValue + AddingValue <= MaximalFuelValue)
		CurrentFuelValue += AddingValue;
	else
		CurrentFuelValue = MaximalFuelValue;
	
	F_FuelValue.Broadcast(CurrentFuelValue);
}

void UAC_FuelTank::ConsumeFuel(float ConsumeValue)
{
	if (CurrentFuelValue - ConsumeValue >= MinimalFuelValue)
		CurrentFuelValue -= ConsumeValue;
	else
	{
		CurrentFuelValue = MinimalFuelValue;
		F_NoFuel.Broadcast();
	}
	F_FuelValue.Broadcast(CurrentFuelValue);
}

