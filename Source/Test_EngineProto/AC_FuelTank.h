#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_FuelTank.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(Delegate_FuelValue, int);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TEST_ENGINEPROTO_API UAC_FuelTank : public UActorComponent
{
	GENERATED_BODY()

public:	
	
	UAC_FuelTank();

private:
	int FuelValue = 10;
	const int MinimalFuelValue = 0;
	int MaximalFuelValue = 10;
	
public:
	
	int GetFuelValue() const { return FuelValue; }
	void SetInitialFuelValue(int InitialValue) { FuelValue = InitialValue; }
	
	int GetMaximalFuelValue() const { return MaximalFuelValue; }
	void SetMaximalFuelValue(int MaxValue) { MaximalFuelValue = MaxValue; }
	
	void AddFuel(int AddingValue);
	void ConsumeFuel(int ConsumeValue);
	
	Delegate_FuelValue F_FuelValue;
};
