
#include "AC_BasicEngine.h"

#include "AC_FuelTank.h"

UAC_BasicEngine::UAC_BasicEngine()
{
	PrimaryComponentTick.bCanEverTick = false;
	EngineState = Off;
}

void UAC_BasicEngine::BeginPlay()
{
	Super::BeginPlay();
	
	if (AActor* Owner = GetOwner())
	{
		FuelTank = Owner->FindComponentByClass<UAC_FuelTank>();
		
		if (FuelTank == nullptr)
		{
			EngineState = NoFuelTank;
			F_EngineState.Broadcast(EngineState);
			return;
		}
		if (!FuelTank->HasFuel())
			EngineState = NoFuel;
		else
			EngineState = Off;
		
		FuelTank->F_NoFuel.AddUniqueDynamic(this, &UAC_BasicEngine::SetStatusNoFuel);
		
		F_EngineState.Broadcast(EngineState);
		return;
	}
	
	EngineState = NoFuelTank;
	F_EngineState.Broadcast(EngineState);
}

void UAC_BasicEngine::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	
	GetWorld()->GetTimerManager().ClearTimer(EngineWorkTimerHandle);
	GetWorld()->GetTimerManager().ClearTimer(EngineCoolingTimerHandle);
}

void UAC_BasicEngine::StartEngine()
{
	if (FuelTank == nullptr) return;
	
	if (!FuelTank->HasFuel())
	{
		EngineState = NoFuel;
		F_EngineState.Broadcast(EngineState);
		return;
	}
	
	if (CurrentTemperatureC >= MaxWorkingTemperatureC)
	{
		bIsOverheated = true;
		F_Overheat.Broadcast(bIsOverheated);
		return;
	}
	
	CurrentFuelUsageL = CalculateFuelUsage();
	
	GetWorld()->GetTimerManager().ClearTimer(EngineCoolingTimerHandle);
	GetWorld()->GetTimerManager().SetTimer(EngineWorkTimerHandle, this, &UAC_BasicEngine::EngineWork, 1.0f, true, 1.0f);
	EngineState = On;
	F_EngineState.Broadcast(On);
}

void UAC_BasicEngine::StopEngine()
{
	if (FuelTank == nullptr) return;
	
	if (EngineState == On)
	{
		EngineState = Off;
		F_EngineState.Broadcast(Off);
	}
	
	GetWorld()->GetTimerManager().ClearTimer(EngineWorkTimerHandle);
	GetWorld()->GetTimerManager().SetTimer(EngineCoolingTimerHandle, this, &UAC_BasicEngine::CoolDown, 1.0f, true, 1.0f);
}

void UAC_BasicEngine::EngineWork()
{
	FuelTank->ConsumeFuel(CurrentFuelUsageL);
	if (!FuelTank->HasFuel())
	{
		EngineState = NoFuel;
		F_EngineState.Broadcast(EngineState);
		StopEngine();
	}
	
	if (CurrentTemperatureC + TemperatureRaiseCSec <= MaxTemperatureC)
		CurrentTemperatureC += TemperatureRaiseCSec;
	else CurrentTemperatureC = MaxTemperatureC;
	
	if (CurrentTemperatureC >= MaxTemperatureC)
	{
		bIsOverheated = true;
		F_Overheat.Broadcast(bIsOverheated);
		StopEngine();
		return;
	}
		
	EngineState = On;
	F_EngineState.Broadcast(On);
	F_CurrentTemperatureC.Broadcast(CurrentTemperatureC);
}

void UAC_BasicEngine::CoolDown()
{
	if (CurrentTemperatureC - TemperatureDropCSec >= MinTemperatureC)
		CurrentTemperatureC -= TemperatureDropCSec;
	else
	{
		CurrentTemperatureC = MinTemperatureC;
		GetWorld()->GetTimerManager().ClearTimer(EngineCoolingTimerHandle);
	}
	if (CurrentTemperatureC >= MaxWorkingTemperatureC)
		bIsOverheated = true;
	else 
		bIsOverheated = false;
	
	F_Overheat.Broadcast(bIsOverheated);
	F_CurrentTemperatureC.Broadcast(CurrentTemperatureC);
}

void UAC_BasicEngine::SetStatusNoFuel()
{
	StopEngine();
	EngineState = NoFuel;
	F_EngineState.Broadcast(EngineState);
}

float UAC_BasicEngine::CalculateFuelUsage()
{
	return ((CurrentLoadPercent / 100.0f) * (HundredPercentFuelUsageL - ZeroPercentFuelUsageL)) + ZeroPercentFuelUsageL;
}

