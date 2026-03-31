// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "MP_GameMode.generated.h"

/**
 * 
 */
UCLASS()
class MP_FPS_CPP_API AMP_GameMode : public AGameMode
{
	GENERATED_BODY()
public:
	AMP_GameMode();
	
	virtual void StartMatch() override;
protected:
	virtual void BeginPlay() override;
	
	virtual void PostLogin(APlayerController* NewPlayer) override;
private:
	FTimerHandle MatchTimer;
	UPROPERTY(EditDefaultsOnly)
	float MatchStartTime;
	
	void StartDelayFinish();
};
