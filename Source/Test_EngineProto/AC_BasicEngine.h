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
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegate_Overheat, bool, bIsOverheated);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegate_CurrentTemperatureC, float, CurrentTemperatureC);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TEST_ENGINEPROTO_API UAC_BasicEngine : public UActorComponent
{
	GENERATED_BODY()
	FTimerHandle EngineWorkTimerHandle;
	FTimerHandle EngineCoolingTimerHandle;

public:	

	UAC_BasicEngine();
	EEngineState EngineState;
	
	FDelegate_EngineState F_EngineState;
	
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY()
	UAC_FuelTank* FuelTank;
	
	FDelegate_Overheat F_Overheat;
	bool bIsOverheated = false;
	
	FDelegate_CurrentTemperatureC F_CurrentTemperatureC;

	UFUNCTION()
	void StartEngine();
	UFUNCTION()
	void StopEngine();

private:
	void EngineWork();
	
	void CoolDown();
	
	UFUNCTION()
	void SetStatusNoFuel();
	
	UFUNCTION()
	float CalculateFuelUsage();
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine Settings | Temperature", meta = (ClampMin = "1", ClampMax = "100"))
	float MinTemperatureC = 20;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Engine Settings | Temperature")
	float CurrentTemperatureC =  20;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine Settings | Temperature", meta = (ClampMin = "1", ClampMax = "100"))
	float MaxTemperatureC = 100;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine Settings | Temperature", meta = (ClampMin = "1", ClampMax = "100"))
	float MaxWorkingTemperatureC = 80;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine Settings | Temperature", meta = (ClampMin = "0", ClampMax = "100"))
	float TemperatureRaiseCSec = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine Settings | Temperature", meta = (ClampMin = "0", ClampMax = "100"))
	float TemperatureDropCSec = 5;
	
	UPROPERTY()
	int MinLoadPercent = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Engine Settings | Workload", meta = (ClampMin = "1", ClampMax = "100"))
	int CurrentLoadPercent = 20;
	UPROPERTY()
	int MaxLoadPercent = 100;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine Settings | Fuel usage", meta = (ClampMin = "0"))
	float ZeroPercentFuelUsageL = 0.2f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Engine Settings | Fuel usage")
	float CurrentFuelUsageL = 0.2f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine Settings | Fuel usage", meta = (ClampMin = "0"))
	float HundredPercentFuelUsageL = 1.0f;
};
