// Fill out your copyright notice in the Description page of Project Settings.


#include "MP_MultyPlayersUtils.h"

#include "Interaction/MP_Player.h"

void UMP_MultyPlayersUtils::PrintLocalNetRole(AActor* Actor)
{
	if (Actor->HasAuthority())
	{
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Has Authority."), *Actor->GetName());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Does Not Have Authority."), *Actor->GetName());
	}
	switch (Actor->GetLocalRole())
	{
	case ROLE_None:
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Local Role: ROLE_None"), *Actor->GetName());
		break;
	case ROLE_SimulatedProxy:
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Local Role: ROLE_SimulatedProxy"), *Actor->GetName());
		break;
	case ROLE_AutonomousProxy:
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Local Role: ROLE_AutonomousProxy"), *Actor->GetName());
		break;
	case ROLE_Authority:
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Local Role: ROLE_Authority"), *Actor->GetName());
		break;
	default:
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Local Role: Unknown"), *Actor->GetName());
		break;
	}
}

void UMP_MultyPlayersUtils::PrintRemoteNetRole(AActor* Actor)
{
	if (Actor->HasAuthority())
	{
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Has Authority."), *Actor->GetName());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Does Not Have Authority."), *Actor->GetName());
	}
	switch (Actor->GetRemoteRole())
	{
	case ROLE_None:
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Remote Role: ROLE_None"), *Actor->GetName());
		break;
	case ROLE_SimulatedProxy:
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Remote Role: ROLE_SimulatedProxy"), *Actor->GetName());
		break;
	case ROLE_AutonomousProxy:
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Remote Role: ROLE_AutonomousProxy"), *Actor->GetName());
		break;
	case ROLE_Authority:
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Remote Role: ROLE_Authority"), *Actor->GetName());
		break;
	default:
		UE_LOG(LogTemp, Warning, TEXT("Actor [%s] Remote Role: Unknown"), *Actor->GetName());
		break;
	}
}

void UMP_MultyPlayersUtils::PrintCurArmor(AActor* Actor)
{
	if (Actor->Implements<UMP_Player>())
	{
		GEngine->AddOnScreenDebugMessage(-1,5.f, FColor::Green, FString::Printf(TEXT("Armor : %f"), IMP_Player::Execute_GetArmor(Actor)));
	}
}
