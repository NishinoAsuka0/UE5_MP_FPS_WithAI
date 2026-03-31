// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SphereComponent.h"
#include "Interaction/MP_Player.h"
#include "MP_PicklUp.generated.h"

class UStaticMeshComponent;
class USphereComponent;

UCLASS()
class MP_FPS_CPP_API AMP_PicklUp : public AActor
{
	GENERATED_BODY()

public:
	AMP_PicklUp();
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
protected:
	virtual void BeginPlay() override;
	
private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent>SphereMesh;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent>SphereCollision;
	
	UPROPERTY(EditAnywhere)
	float healthVal = 100.0f;
};
