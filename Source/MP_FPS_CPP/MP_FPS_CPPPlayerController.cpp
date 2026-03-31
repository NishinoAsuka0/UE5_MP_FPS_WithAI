// Copyright Epic Games, Inc. All Rights Reserved.


#include "MP_FPS_CPPPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "MP_FPS_CPP.h"
#include "PlayerState/MP_PlayerState.h"
#include "Widgets/Input/SVirtualJoystick.h"

void AMP_FPS_CPPPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// only spawn touch controls on local player controllers
	if (ShouldUseTouchControls() && IsLocalPlayerController())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogMP_FPS_CPP, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
	
	if (!IsLocalController()) return;
	
	PickUpCountWidget = CreateWidget<UMP_PickUpCountWidget>(this, PickUpCountWidgetClass);
	if (IsValid(PickUpCountWidget))
	{
		PickUpCountWidget->AddToViewport();
	}
	
	if (HasAuthority())
	{
		AMP_PlayerState* MP_PlayerState = GetPlayerState<AMP_PlayerState>();
		if (!IsValid(MP_PlayerState)) return;
	
		MP_PlayerState->pickupCountChanged.AddDynamic(this, &ThisClass::OnPickupCountChanged);
	}
}

void AMP_FPS_CPPPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
}

bool AMP_FPS_CPPPlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}

void AMP_FPS_CPPPlayerController::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	if (!IsLocalController()) return;
	AMP_PlayerState* MP_PlayerState = GetPlayerState<AMP_PlayerState>();
	if (!IsValid(MP_PlayerState)) return;
	
	MP_PlayerState->pickupCountChanged.AddDynamic(this, &ThisClass::OnPickupCountChanged);
}

void AMP_FPS_CPPPlayerController::OnPickupCountChanged(int32 count)
{
	if (!IsValid(PickUpCountWidget)) return;
	PickUpCountWidget->SetPickUpCount(count);
}
