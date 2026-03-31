// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interaction/MP_Player.h"
#include "Logging/LogMacros.h"
#include "Components/MP_HealthComponent.h"
#include "MP_FPS_CPPCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A simple player-controllable third person character
 *  Implements a controllable orbiting camera
 */
UCLASS(abstract)
class AMP_FPS_CPPCharacter : public ACharacter, public IMP_Player
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MouseLookAction;

public:

	/** Constructor */
	AMP_FPS_CPPCharacter();	
	
	/** 玩家接口 */

	virtual USkeletalMeshComponent* GetSkeletonMesh_Implementation() const override;
	
	virtual void GrantArmor_Implementation(float ArmorAmount) override;
	
	virtual float GetArmor_Implementation() override;
	
	virtual void IncrementPickUpCount_Implementation() override;
	
	virtual void IncrementHealthNum_Implementation(float increaseNum) override;
protected:
	void TravelToDestination();
	/** Initialize input action bindings */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

public:

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

public:

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
	
	////////// 教程 ///////////
public:
	//重写需要复制的变量函数
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
private:
	
	UPROPERTY(ReplicatedUsing = OnRep_Armor)
	float Armor;
	
	UPROPERTY(ReplicatedUsing = OnRep_PickUp)
	int32 PickUpCount;
	
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* GeneralAction;
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* ServerTravel;
	
	
	UPROPERTY(VisibleAnywhere, Category="Person")
	TObjectPtr<UMP_HealthComponent> HealthComponent;
	
	void OnGeneralInput();
	
	UFUNCTION()
	void OnRep_Armor();
	
	UFUNCTION()
	void OnRep_PickUp();
	
	
	//RPC相关
	UFUNCTION(Client, Reliable)
	void Client_PrintMessage(const FString& Message);
	
	FTimerHandle RPCDelayTimer;
	
	void OnRPCDelayTimer();
	
	UFUNCTION(Server, Reliable, WithValidation)
	void Server_PrintMessage(const FString& Message);
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PrintMessage(const FString& Message);
	
	//外挂的  RPC验证相关
protected:
	virtual void BeginPlay() override;
};

