// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MP_FPS_LANMenu.generated.h"

class UButton;
/**
 * 
 */
class UEditableTextBox;


UCLASS()
class MP_FPS_CPP_API UMP_FPS_LANMenu : public UUserWidget
{
	GENERATED_BODY()

private:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UEditableTextBox> TextBox_IpAddress;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Host;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Join;
	
	//设置关卡
	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> HostingLevel;
	
	UFUNCTION()
	void HostButtonClicked();

	UFUNCTION()
	void JoinButtonClicked();
	
public:
	virtual void NativeOnInitialized() override;
};
