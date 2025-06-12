// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_PlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "MyGame/MyGame_GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"

void AMyGame_PlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Get the EILP Subsystem from the Local Player
	if (UEnhancedInputLocalPlayerSubsystem* EILPSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		// Use subsystem to add our mapping context with a higher priority this time
		EILPSubsystem->AddMappingContext(ControllerContext, 100);
	}

	// Set up HUD
	HUDWidget = CreateWidget(this, HUDClass);

	if (HUDWidget) {
		HUDWidget->AddToViewport();
	}

	// Set up win/loss screen
	WinLossWidget = CreateWidget(this, WinLossClass);

	if (WinLossWidget) {
		WinLossWidget->AddToViewport();
		WinLossWidget->SetVisibility(ESlateVisibility::Collapsed);
	}

	// Set up win/loss screen
	PauseMenuWidget = CreateWidget(this, PauseMenuClass);

	if (PauseMenuWidget) {
		PauseMenuWidget->AddToViewport();
		PauseMenuWidget->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AMyGame_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Triggered, this, &AMyGame_PlayerController::PauseCallback);
		EnhancedInputComponent->BindAction(SwapAction, ETriggerEvent::Triggered, this, &AMyGame_PlayerController::SwapCallback);
		UE_LOG(LogTemp, Display, TEXT("Action should be bound!"));
	}
}

void AMyGame_PlayerController::PauseCallback(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Display, TEXT("Pause Input"));

	// APlayerController functions that pause the game
	if (IsPaused()) { 
		SetPause(false);
		PauseMenuWidget->SetVisibility(ESlateVisibility::Collapsed);
		SetShowMouseCursor(false);
	}
	else { 
		Pause(); 
		PauseMenuWidget->SetVisibility(ESlateVisibility::Visible);
		SetShowMouseCursor(true);
	}
}

void AMyGame_PlayerController::SwapCallback(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Display, TEXT("Swap Input"));
	if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
		GameMode->SwapPlayer();
	}

}
