// Fill out your copyright notice in the Description page of Project Settings.


#include "Week3/PlayerControllerExample.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

void APlayerControllerExample::BeginPlay()
{
	Super::BeginPlay();

	// Get the EILP Subsystem from the Local Player
	if (UEnhancedInputLocalPlayerSubsystem* EILPSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer())) 
	{
		// Use subsystem to add our mapping context with a higher priority this time
		EILPSubsystem->AddMappingContext(ControllerContext, 100);
	}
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