#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_FuelTank.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegate_FuelValue, float, FuelValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegate_NoFuel);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TEST_ENGINEPROTO_API UAC_FuelTank : public UActorComponent
{
	GENERATED_BODY()

public:	
	
	UAC_FuelTank();
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fuel Tank Settings", meta = (ClampMin = "1", ClampMax = "100"))
	float CurrentFuelValue = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fuel Tank Settings", meta = (ClampMin = "1", ClampMax = "100"))
	float MaximalFuelValue = 10;
	
private:
	const int MinimalFuelValue = 0;
	
public:
	
	int GetFuelValue() const { return CurrentFuelValue; }
	bool HasFuel() const { return CurrentFuelValue > MinimalFuelValue; }
	void SetInitialFuelValue(int InitialValue) { CurrentFuelValue = InitialValue; }
	
	void AddFuel(float AddingValue);
	void ConsumeFuel(float ConsumeValue);
	
	FDelegate_FuelValue F_FuelValue;
	FDelegate_NoFuel F_NoFuel;
};
