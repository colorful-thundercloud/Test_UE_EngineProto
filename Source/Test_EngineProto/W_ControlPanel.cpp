#include "W_ControlPanel.h"

#include "Components/TextBlock.h"


void UW_ControlPanel::LinkEnginesToWidget(UAC_BasicEngine* NewEngineA, UAC_BasicEngine* NewEngineB)
{
	EngineA = NewEngineA;
	EngineB = NewEngineB;
	
	CurrentEngine = EngineA;
	SubscribeToCurrentEngineEvents();
}

void UW_ControlPanel::ActivateEngineA()
{
	if (CurrentEngine == EngineA) return;
	
	CurrentEngine = EngineA;
	SubscribeToCurrentEngineEvents();
	
}

void UW_ControlPanel::ActivateEngineB()
{
	if (CurrentEngine == EngineB) return;
	
	CurrentEngine = EngineB;
	SubscribeToCurrentEngineEvents();
}

void UW_ControlPanel::SubscribeToCurrentEngineEvents()
{
	if (CurrentEngine == nullptr) return;
	
	if (CurrentEngine == EngineA)
		Txt_ActiveObject->SetText(FText::FromString("A"));
	else
		Txt_ActiveObject->SetText(FText::FromString("B"));
	
	//
	// Txt_StatusAndFuel->SetText(TEXT(""));
	// Txt_LoadAndTemperature;
	// Txt_Warnings;
	// Txt_WorkloadValue;
}


