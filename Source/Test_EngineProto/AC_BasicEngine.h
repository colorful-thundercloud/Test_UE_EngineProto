#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_BasicEngine.generated.h"


class UAC_FuelTank;


UENUM()
enum EEngineState
{
	Off, On, NoFuelTank, NoFuel
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegate_EngineState, EEngineState, EngineState);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TEST_ENGINEPROTO_API UAC_BasicEngine : public UActorComponent
{
	GENERATED_BODY()

public:	

	UAC_BasicEngine();
	EEngineState EngineState;
	
	FDelegate_EngineState F_EngineState;
	
	virtual void BeginPlay() override;

	UPROPERTY()
	UAC_FuelTank* FuelTank;
	
	bool bIsOverheated = false;

private:

	void StartEngine();
	void StopEngine();
	void CoolDown();
	
	UFUNCTION()
	void SetStatusNoFuel();
	
public:
	UPROPERTY(BlueprintReadWrite, Category = "Temperature", meta = (ClampMin = "1", ClampMax = "100"))
	float MinTemperatureC = 20;
	UPROPERTY(BlueprintReadWrite, Category = "Temperature")
	float CurrentTemperatureC =  20;
	UPROPERTY(BlueprintReadWrite, Category = "Temperature", meta = (ClampMin = "1", ClampMax = "100"))
	float MaxTemperatureC = 100;
	UPROPERTY(BlueprintReadWrite, Category = "Temperature", meta = (ClampMin = "1", ClampMax = "100"))
	float MaxWorkingTemperatureC = 80;
	
	UPROPERTY(BlueprintReadWrite, Category = "Workload", meta = (ClampMin = "1", ClampMax = "100"))
	int MinLoadPercent = 0;
	UPROPERTY(BlueprintReadWrite, Category = "Workload")
	int CurrentLoadPercent = 0;
	UPROPERTY(BlueprintReadWrite, Category = "Workload", meta = (ClampMin = "1", ClampMax = "100"))
	int MaxLoadPercent = 100;
	
	UPROPERTY(BlueprintReadWrite, Category = "Fuel usage", meta = (ClampMin = "0"))
	float ZeroPercentFuelUsageL = 0.2f;
	UPROPERTY(BlueprintReadWrite, Category = "Fuel usage")
	float CurrentFuelUsageL = 0.2f;
	UPROPERTY(BlueprintReadWrite, Category = "Fuel usage", meta = (ClampMin = "0"))
	float HundredPercentFuelUsageL = 1.0f;
};
