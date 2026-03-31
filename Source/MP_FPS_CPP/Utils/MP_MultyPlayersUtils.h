// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MP_MultyPlayersUtils.generated.h"

/**
 * 
 */
UCLASS()
class MP_FPS_CPP_API UMP_MultyPlayersUtils : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
	UFUNCTION(BlueprintCallable, Category = "MultiPlayers Utilities")
	static void PrintLocalNetRole(AActor* Actor);

	UFUNCTION(BlueprintCallable, Category = "MultiPlayers Utilities")
	static void PrintRemoteNetRole(AActor* Actor);

	UFUNCTION(BlueprintCallable, Category = "Replicated Test")
	static void PrintCurArmor(AActor* Actor);
	
	
};
