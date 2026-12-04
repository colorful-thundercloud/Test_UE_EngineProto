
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

void UAC_BasicEngine::StartEngine()
{
	
}

void UAC_BasicEngine::StopEngine()
{
	
}

void UAC_BasicEngine::CoolDown()
{
	
}

void UAC_BasicEngine::SetStatusNoFuel()
{
	EngineState = NoFuel;
}

