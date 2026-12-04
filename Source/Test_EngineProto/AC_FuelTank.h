#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_FuelTank.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegate_FuelValue, int, FuelValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegate_NoFuel);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TEST_ENGINEPROTO_API UAC_FuelTank : public UActorComponent
{
	GENERATED_BODY()

public:	
	
	UAC_FuelTank();
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadWrite)
	int CurrentFuelValue = 10;
	UPROPERTY(BlueprintReadWrite)
	int MaximalFuelValue = 10;
	
private:
	const int MinimalFuelValue = 0;
	
public:
	
	int GetFuelValue() const { return CurrentFuelValue; }
	bool HasFuel() const { return CurrentFuelValue > MinimalFuelValue; }
	void SetInitialFuelValue(int InitialValue) { CurrentFuelValue = InitialValue; }
	
	void AddFuel(int AddingValue);
	void ConsumeFuel(int ConsumeValue);
	
	FDelegate_FuelValue F_FuelValue;
	FDelegate_NoFuel F_NoFuel;
};
