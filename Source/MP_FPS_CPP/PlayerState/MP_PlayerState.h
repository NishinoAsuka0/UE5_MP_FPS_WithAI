// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MP_PlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPickupCountChanged, int32, Count);
/**
 * 
 */
UCLASS()
class MP_FPS_CPP_API AMP_PlayerState : public APlayerState
{
	GENERATED_BODY()
public:
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	int32 GetNumPickUps() const
	{
		return NumPickUps;
	}
	void SetNumPickUps(int32 NewNumPickUps);
	FPickupCountChanged pickupCountChanged;
private:
	UPROPERTY(ReplicatedUsing = OnRep_NumPickUpChanged)
	int32 NumPickUps;
	
	UFUNCTION()
	void OnRep_NumPickUpChanged();
};
