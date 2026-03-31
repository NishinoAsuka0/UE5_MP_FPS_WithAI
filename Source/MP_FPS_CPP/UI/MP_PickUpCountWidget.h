// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "MP_PickUpCountWidget.generated.h"

/**
 * 
 */
UCLASS()
class MP_FPS_CPP_API UMP_PickUpCountWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetPickUpCount(int32 NewPickUpCount) const;
private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_PickUpCount;
};
