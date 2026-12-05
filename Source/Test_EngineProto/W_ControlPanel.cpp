#include "W_ControlPanel.h"

#include "AC_BasicEngine.h"
#include "AC_FuelTank.h"
#include "Components/Button.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"


void UW_ControlPanel::NativeConstruct()
{
	Super::NativeConstruct();

	Btn_ChooseA->OnClicked.AddDynamic(this, &UW_ControlPanel::ChooseEngineA);
	Btn_ChooseB->OnClicked.AddDynamic(this, &UW_ControlPanel::ChooseEngineB);
	Slider_Load->OnValueChanged.AddDynamic(this, &UW_ControlPanel::OnSliderLoadValueChanged);
}

void UW_ControlPanel::LinkEnginesToWidget(UAC_BasicEngine* NewEngineA, UAC_BasicEngine* NewEngineB)
{
	EngineA = NewEngineA;
	EngineB = NewEngineB;

	CurrentEngine = EngineA;
	SubscribeToCurrentEngineEvents();
}

void UW_ControlPanel::ChooseEngineA()
{
	if (CurrentEngine == EngineA) return;

	UnsubscribeFromPreviousEngineEvents();
	CurrentEngine = EngineA;
	SubscribeToCurrentEngineEvents();
}

void UW_ControlPanel::ChooseEngineB()
{
	if (CurrentEngine == EngineB) return;

	UnsubscribeFromPreviousEngineEvents();
	CurrentEngine = EngineB;
	SubscribeToCurrentEngineEvents();
}

void UW_ControlPanel::SubscribeToCurrentEngineEvents()
{
	if (CurrentEngine == nullptr) return;

	if (CurrentEngine == EngineA)
		Txt_ActiveEngine->SetText(FText::FromString("A"));
	else
		Txt_ActiveEngine->SetText(FText::FromString("B"));

	Btn_StartEngine->OnClicked.AddDynamic(CurrentEngine, &UAC_BasicEngine::StartEngine);
	Btn_StopEngine->OnClicked.AddDynamic(CurrentEngine, &UAC_BasicEngine::StopEngine);
	
	CurrentEngine->F_EngineState.AddUniqueDynamic(this, &UW_ControlPanel::SetText_EngineStatus);
	CurrentEngine->F_Overheat.AddUniqueDynamic(this, &UW_ControlPanel::SetText_IsOverheated);
	CurrentEngine->F_CurrentTemperatureC.AddUniqueDynamic(this, &UW_ControlPanel::SetText_EngineTemperature);
	
	if (CurrentEngine->FuelTank != nullptr)
	{
		CurrentEngine->FuelTank->F_FuelValue.AddUniqueDynamic(this, &UW_ControlPanel::SetText_EngineFuel);
		CurrentEngine->FuelTank->F_NoFuel.AddUniqueDynamic(this, &UW_ControlPanel::SetText_NoFuelWarning);
	}
	
	SetInitialInfo();
}

void UW_ControlPanel::UnsubscribeFromPreviousEngineEvents()
{
	Btn_StartEngine->OnClicked.Clear();
	Btn_StopEngine->OnClicked.Clear();
	
	CurrentEngine->F_EngineState.Clear();
	CurrentEngine->F_Overheat.Clear();
	CurrentEngine->F_CurrentTemperatureC.Clear();
	
	if (CurrentEngine->FuelTank == nullptr) return;
	CurrentEngine->FuelTank->F_FuelValue.Clear();
	CurrentEngine->FuelTank->F_NoFuel.Clear();
}

void UW_ControlPanel::SetInitialInfo()
{
	SetText_EngineStatus(CurrentEngine->EngineState);
	SetText_IsOverheated(CurrentEngine->bIsOverheated);
	SetText_EngineTemperature(CurrentEngine->CurrentTemperatureC);
	SetText_EngineLoad(CurrentEngine->CurrentLoadPercent);
	
	if (CurrentEngine->FuelTank == nullptr) SetText_EngineFuel(0);
	else SetText_EngineFuel(CurrentEngine->FuelTank->CurrentFuelValue);
}

void UW_ControlPanel::OnSliderLoadValueChanged(float NewValue)
{
	if (CurrentEngine == nullptr) return;
		
	CurrentEngine->CurrentLoadPercent = NewValue;
	SetText_EngineLoad(CurrentEngine->CurrentLoadPercent);
}

void UW_ControlPanel::SetText_EngineStatus(EEngineState EngineState)
{
	switch (EngineState)
	{
	case Off:
		{
			CurrentEngineStatus = TEXT("Выключен");
			CurrentEngineWarning = "";
			break;
		}
	case On:
		{
			CurrentEngineStatus = TEXT("Работает");
			CurrentEngineWarning = "";
			break;
		}
	case NoFuel:
		{
			CurrentEngineStatus = TEXT("Выключен");
			CurrentEngineWarning = TEXT("Нет топлива");
			break;
		}
	case NoFuelTank:
		{
			CurrentEngineStatus = TEXT("Выключен");
			CurrentEngineWarning = TEXT("Нет топливного бака");
			break;
		}
	default: 
		{
			CurrentEngineStatus = TEXT("Выключен");
			CurrentEngineWarning = TEXT("Нет предупреждений");
			break;
		}
	}
	PrintEngineStatusAndFuel();
	PrintEngineWarnings();
}

void UW_ControlPanel::SetText_IsOverheated(bool IsOverheated)
{
	if (IsOverheated) Txt_Overheat->SetVisibility(ESlateVisibility::Visible);
	else Txt_Overheat->SetVisibility(ESlateVisibility::Hidden);
	
	PrintEngineWarnings();
}

void UW_ControlPanel::SetText_EngineFuel(float EngineFuel)
{
	CurrentEngineFuel = EngineFuel;
	PrintEngineStatusAndFuel();
}

void UW_ControlPanel::SetText_EngineLoad(float EngineLoad)
{
	CurrentEngineLoad = EngineLoad;
	PrintEngineLoadAndTemperature();
}

void UW_ControlPanel::SetText_EngineTemperature(float EngineTemperature)
{
	CurrentEngineTemperature = EngineTemperature;
	PrintEngineLoadAndTemperature();
}

void UW_ControlPanel::SetText_NoFuelWarning()
{
	if (CurrentEngineWarning == "") CurrentEngineWarning = TEXT("Нет топлива");
	else if (!CurrentEngineWarning.Contains("Нет топлива")) CurrentEngineWarning += TEXT("; Нет топлива");
	
	PrintEngineWarnings();
}

void UW_ControlPanel::PrintEngineStatusAndFuel()
{
	Txt_StatusAndFuel->SetText(FText::FromString(FString::Printf(TEXT("%s; %.2fл"), *CurrentEngineStatus, CurrentEngineFuel)));
}

void UW_ControlPanel::PrintEngineLoadAndTemperature()
{
	Txt_LoadAndTemperature->SetText(FText::FromString(FString::Printf(TEXT("%d%%; %.2f°C"), CurrentEngineLoad, CurrentEngineTemperature)));
}

void UW_ControlPanel::PrintEngineWarnings()
{
	Txt_Warnings->SetText(FText::FromString(CurrentEngineWarning));
}
