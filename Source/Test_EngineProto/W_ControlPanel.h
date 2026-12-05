// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AC_BasicEngine.h"
#include "Blueprint/UserWidget.h"
#include "W_ControlPanel.generated.h"

class USlider;
class UAC_BasicEngine;

UCLASS()
class TEST_ENGINEPROTO_API UW_ControlPanel : public UUserWidget
{
protected:
	virtual void NativeConstruct() override;

private:
	GENERATED_BODY()

	UPROPERTY()
	UAC_BasicEngine* CurrentEngine;
	
	UPROPERTY()
	UAC_BasicEngine* EngineA;
	
	UPROPERTY()
	UAC_BasicEngine* EngineB;
	
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* Txt_ActiveEngine;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Txt_StatusAndFuel;
	FString CurrentEngineStatus;
	float CurrentEngineFuel;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Txt_LoadAndTemperature;
	int CurrentEngineLoad;
	float CurrentEngineTemperature;
	
	UPROPERTY(meta = (BindWidget))
	USlider* Slider_Load;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Txt_Warnings;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Txt_Overheat;
	FString CurrentEngineWarning;
	
	UPROPERTY(meta = (BindWidget))
	class UButton* Btn_ChooseA;
	
	UPROPERTY(meta = (BindWidget))
	UButton* Btn_ChooseB;
	
	UPROPERTY(meta = (BindWidget))
	UButton* Btn_StartEngine;
	
	UPROPERTY(meta = (BindWidget))
	UButton* Btn_StopEngine;
	
	UFUNCTION(BlueprintCallable)
	void LinkEnginesToWidget(UAC_BasicEngine* NewEngineA, UAC_BasicEngine* NewEngineB);
	
	UFUNCTION()
	void ChooseEngineA();
	UFUNCTION()
	void ChooseEngineB();
	void SubscribeToCurrentEngineEvents();
	void UnsubscribeFromPreviousEngineEvents();
	
	UFUNCTION()
	void SetInitialInfo();
	
	UFUNCTION()
	void OnSliderLoadValueChanged(float NewValue);
	UFUNCTION()
	void SetText_EngineStatus(EEngineState EngineState);
	UFUNCTION()
	void SetText_IsOverheated(bool IsOverheated);
	UFUNCTION()
	void SetText_EngineFuel(float EngineFuel);
	UFUNCTION()
	void SetText_EngineLoad(float EngineLoad);
	UFUNCTION()
	void SetText_EngineTemperature(float EngineTemperature);
	UFUNCTION()
	void SetText_NoFuelWarning();
	
	void PrintEngineStatusAndFuel();
	void PrintEngineLoadAndTemperature();
	void PrintEngineWarnings();
};
