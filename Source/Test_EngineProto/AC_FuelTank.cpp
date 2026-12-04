#include "AC_FuelTank.h"

UAC_FuelTank::UAC_FuelTank()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UAC_FuelTank::BeginPlay()
{
	Super::BeginPlay();
}

void UAC_FuelTank::AddFuel(int AddingValue)
{
	if (AddingValue < 0) return;
	
	if (CurrentFuelValue + AddingValue <= MaximalFuelValue)
		CurrentFuelValue += AddingValue;
	else
		CurrentFuelValue = MaximalFuelValue;
	
	F_FuelValue.Broadcast(CurrentFuelValue);
}

void UAC_FuelTank::ConsumeFuel(int ConsumeValue)
{
	if (ConsumeValue > 0) return;
	
	if (CurrentFuelValue - ConsumeValue >= 0)
		CurrentFuelValue -= ConsumeValue;
	else
	{
		CurrentFuelValue = MinimalFuelValue;
		F_NoFuel.Broadcast();
	}
	F_FuelValue.Broadcast(CurrentFuelValue);
}

