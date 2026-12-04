// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_ControlPanel.generated.h"

class UAC_BasicEngine;

UCLASS()
class TEST_ENGINEPROTO_API UW_ControlPanel : public UUserWidget
{
	GENERATED_BODY()
	
	UPROPERTY()
	UAC_BasicEngine* CurrentEngine;
	
	UPROPERTY()
	UAC_BasicEngine* EngineA;
	
	UPROPERTY()
	UAC_BasicEngine* EngineB;
	
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* Txt_ActiveObject;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Txt_StatusAndFuel;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Txt_LoadAndTemperature;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Txt_Warnings;
	
	UPROPERTY(meta = (BindWidget))
	class UButton* Btn_ChooseA;
	
	UPROPERTY(meta = (BindWidget))
	UButton* Btn_ChooseB;
	
	UPROPERTY(meta = (BindWidget))
	UButton* Btn_StartEngine;
	
	UPROPERTY(meta = (BindWidget))
	UButton* Btn_StopEngine;
	
	UPROPERTY(meta = (BindWidget))
	class USlider* Slider_Workload;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Txt_WorkloadValue;
	
	UFUNCTION(BlueprintCallable)
	void LinkEnginesToWidget(UAC_BasicEngine* NewEngineA, UAC_BasicEngine* NewEngineB);
	
	void SetInitialData();
	
	void ActivateEngineA();
	void ActivateEngineB();
	void SubscribeToCurrentEngineEvents();
};
