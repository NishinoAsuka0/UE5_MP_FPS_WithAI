// Copyright Epic Games, Inc. All Rights Reserved.

#include "MP_FPS_CPPCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "MP_FPS_CPP.h"
#include "Actors/MP_Actor.h"
#include "GameState/MP_GameState.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "PlayerState/MP_PlayerState.h"

AMP_FPS_CPPCharacter::AMP_FPS_CPPCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
	
	HealthComponent = CreateDefaultSubobject<UMP_HealthComponent>(TEXT("HealthComponent"));
	HealthComponent->SetIsReplicated(true);
}

USkeletalMeshComponent* AMP_FPS_CPPCharacter::GetSkeletonMesh_Implementation() const
{
	return GetMesh();
}

void AMP_FPS_CPPCharacter::GrantArmor_Implementation(float ArmorAmount)
{
	Armor = ArmorAmount;
	GEngine->AddOnScreenDebugMessage(-1,5.f, FColor::Green, FString::Printf(TEXT("Armor : %f"), Armor));
}

float AMP_FPS_CPPCharacter::GetArmor_Implementation()
{
	return this->Armor;
}

void AMP_FPS_CPPCharacter::IncrementPickUpCount_Implementation()
{
	++PickUpCount;
}

void AMP_FPS_CPPCharacter::IncrementHealthNum_Implementation(float increaseNum)
{
	if (IsValid(HealthComponent))
	{
		HealthComponent->SetHealthNum(HealthComponent->GetHealthNum() + increaseNum);
	}
}

void AMP_FPS_CPPCharacter::TravelToDestination()
{
	if (HasAuthority())
	{
		GetWorld()->ServerTravel(FString("DesMap"));
	}
}

void AMP_FPS_CPPCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMP_FPS_CPPCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AMP_FPS_CPPCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMP_FPS_CPPCharacter::Look);
		
		//test
		EnhancedInputComponent->BindAction(GeneralAction, ETriggerEvent::Completed, this, &AMP_FPS_CPPCharacter::OnGeneralInput);
		
		//关卡无缝
		EnhancedInputComponent->BindAction(ServerTravel, ETriggerEvent::Started, this, &AMP_FPS_CPPCharacter::TravelToDestination);
	}
	else
	{
		UE_LOG(LogMP_FPS_CPP, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AMP_FPS_CPPCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AMP_FPS_CPPCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AMP_FPS_CPPCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AMP_FPS_CPPCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AMP_FPS_CPPCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AMP_FPS_CPPCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

void AMP_FPS_CPPCharacter::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	//DOREPLIFETIME(ThisClass, Armor);
	DOREPLIFETIME(ThisClass, PickUpCount);
	
	DOREPLIFETIME_CONDITION(ThisClass, Armor, COND_AutonomousOnly);
}

void AMP_FPS_CPPCharacter::OnGeneralInput()
{
	//GEngine->AddOnScreenDebugMessage(-1,5.f, FColor::Green, FString::Printf(TEXT("Armor : %f"), Armor));
	
	AMP_PlayerState* MPPlayerState =GetController()->GetPlayerState<AMP_PlayerState>();
	if (!IsValid(MPPlayerState))	return;
	GEngine->AddOnScreenDebugMessage(-1,8.f, FColor::Blue, FString::Printf(TEXT("NumPickUps : %d"), MPPlayerState->GetNumPickUps()));
}

void AMP_FPS_CPPCharacter::OnRep_Armor()
{
	GEngine->AddOnScreenDebugMessage(-1,5.f, FColor::Orange, FString::Printf(TEXT("Armor : %f"), Armor));
}

void AMP_FPS_CPPCharacter::OnRep_PickUp()
{
	GEngine->AddOnScreenDebugMessage(-1,5.f, FColor::Black, FString::Printf(TEXT("PickUpCount : %d"), PickUpCount));
}

void AMP_FPS_CPPCharacter::OnRPCDelayTimer()
{
	/*
	if (HasAuthority())
	{
		Client_PrintMessage("This should run on the owning client");
	}
	*/
	
	if (HasAuthority())
	{
		//FActorSpawnParameters SpawnInfo;
		//SpawnInfo.Owner = this;
		//GetWorld()->SpawnActor<AMP_Actor>(GetActorLocation(), GetActorRotation(), SpawnInfo);
		Multicast_PrintMessage("print this on the server and all relevant clients");
	}
}

bool AMP_FPS_CPPCharacter::Server_PrintMessage_Validate(const FString& Message)
{
	return !Message.IsEmpty();
}

void AMP_FPS_CPPCharacter::Server_PrintMessage_Implementation(const FString& Message)
{
	FString MessageString = HasAuthority()? "Server: ": "Client : ";
	MessageString += Message;
	GEngine->AddOnScreenDebugMessage(-1,5.f, FColor::Purple, MessageString);
}

void AMP_FPS_CPPCharacter::Multicast_PrintMessage_Implementation(const FString& Message)
{
	FString MessageString = HasAuthority()? "Server: ": "Client : ";
	MessageString += Message;
	GEngine->AddOnScreenDebugMessage(-1,5.f, FColor::Cyan, MessageString);
}

void AMP_FPS_CPPCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorldTimerManager().SetTimer(RPCDelayTimer, this, &AMP_FPS_CPPCharacter::OnRPCDelayTimer, 4.0f, false);
}

void AMP_FPS_CPPCharacter::Client_PrintMessage_Implementation(const FString& Message)
{
	FString MessageString = HasAuthority()? "Server: ": "Client : ";
	MessageString += Message;
	GEngine->AddOnScreenDebugMessage(-1,5.f, FColor::Yellow, MessageString);
}
