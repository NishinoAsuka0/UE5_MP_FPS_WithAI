// Fill out your copyright notice in the Description page of Project Settings.


#include "MP_GameMode.h"

#include "GameState/MP_GameState.h"

AMP_GameMode::AMP_GameMode()
{
	bDelayedStart = true;
}

void AMP_GameMode::StartMatch()
{
	Super::StartMatch();
	GEngine->AddOnScreenDebugMessage(-1,5.f, FColor::Emerald, FString("The Game is Start"));
}

void AMP_GameMode::BeginPlay()
{
	Super::BeginPlay();
	GetWorldTimerManager().SetTimer(MatchTimer, this, &AMP_GameMode::StartDelayFinish, MatchStartTime, false);
}

void AMP_GameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	AMP_GameState* gamestate = GetGameState<AMP_GameState>();
	if (IsValid(gamestate))
	{
		gamestate->AddTeamMember(NewPlayer);
	}
}

void AMP_GameMode::StartDelayFinish()
{
	StartMatch();
}
