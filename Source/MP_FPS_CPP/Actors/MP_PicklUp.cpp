// Fill out your copyright notice in the Description page of Project Settings.


#include "MP_PicklUp.h"

#include "GameFramework/Character.h"
#include "GameFramework/PlayerState.h"
#include "PlayerState/MP_PlayerState.h"


AMP_PicklUp::AMP_PicklUp()
{
	PrimaryActorTick.bCanEverTick = false;
	
	bNetLoadOnClient = true;
	bReplicates = true;
	
	SetRootComponent(CreateDefaultSubobject<USceneComponent>("Root"));
	SphereMesh = CreateDefaultSubobject<UStaticMeshComponent>("SphereMesh");
	SphereMesh->SetupAttachment(RootComponent);
	SphereMesh->SetIsReplicated(true);
	
	SphereCollision = CreateDefaultSubobject<USphereComponent>("SphereCollision");
	SphereCollision->SetupAttachment(RootComponent);
}

void AMP_PicklUp::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);
	
	if (!OtherActor->HasAuthority())	return;
	
	//只在服务端上运行
	if (OtherActor->Implements<UMP_Player>())
	{
		IMP_Player::Execute_IncrementHealthNum(OtherActor, healthVal);
	}
	ACharacter* OtherACharacter = Cast<ACharacter>(OtherActor);
	if (IsValid(OtherACharacter))
	{
		AMP_PlayerState* MP_PlayerState = Cast<AMP_PlayerState>(OtherACharacter->GetPlayerState());
		if (IsValid(MP_PlayerState))
		{
			MP_PlayerState->SetNumPickUps(MP_PlayerState->GetNumPickUps() + 1);
		}
	}
	
	Destroy();
}

void AMP_PicklUp::BeginPlay()
{
	Super::BeginPlay();
	
}


