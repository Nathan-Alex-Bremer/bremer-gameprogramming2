// Fill out your copyright notice in the Description page of Project Settings.


#include "Week3/PlayerControllerExample.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Blueprint/UserWidget.h"

void APlayerControllerExample::BeginPlay()
{
	Super::BeginPlay();

	// Get the EILP Subsystem from the Local Player
	if (UEnhancedInputLocalPlayerSubsystem* EILPSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer())) 
	{
		// Use subsystem to add our mapping context with a higher priority this time
		EILPSubsystem->AddMappingContext(ControllerContext, 100);
	}

	// Create our HUD UI
	HUDWidget = CreateWidget(this, HUDClass);

	// Add created UI to our Player's Viewport
	if (HUDWidget) {
		HUDWidget->AddToViewport();
	}

	// If we want to hide our HUD, we can also remove it from the viewport
	// HUDWidget->RemoveFromParent();
}

void APlayerControllerExample::SetupInputComponent() 
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent)) 
	{
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Triggered, this, &APlayerControllerExample::PauseCallback);
	}
	// Alternatively, CastChecked throws an exception and likely crashes the game if the cast fails
}

void APlayerControllerExample::PauseCallback(const FInputActionValue& Value) 
{
	UE_LOG(LogTemp, Display, TEXT("Pause Input"));

	// APlayerController functions that pause the game
	if (IsPaused()) { SetPause(false); }
	else { Pause(); }
}