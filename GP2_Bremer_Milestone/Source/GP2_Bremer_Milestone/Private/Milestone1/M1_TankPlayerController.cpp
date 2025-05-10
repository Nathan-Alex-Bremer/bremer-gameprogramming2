// Fill out your copyright notice in the Description page of Project Settings.


#include "Milestone1/M1_TankPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Milestone2/M2_GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"

void AM1_TankPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Get the EILP Subsystem from the Local Player
	if (UEnhancedInputLocalPlayerSubsystem* EILPSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		// Use subsystem to add our mapping context with a higher priority this time
		EILPSubsystem->AddMappingContext(TankControllerContext, 100);
	}

	GameMode = Cast<AM2_GameModeBase>(UGameplayStatics::GetGameMode(this));
	/*
	if (GameMode = Cast<AM2_GameModeBase>(UGameplayStatics::GetGameMode(this))) {
		GameMode->OnGameWin.AddUObject(this, &AM1_TankPlayerController::OnGameWin);
	}
	*/
	

	HUDWidget = CreateWidget(this, HUDClass);

	if (HUDWidget) {
		HUDWidget->AddToViewport();
	}

	
}

void AM1_TankPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent)) {
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Triggered, this, &AM1_TankPlayerController::PauseCallback);
	}
}

void AM1_TankPlayerController::PauseCallback(const FInputActionValue& Value)
{
	if (IsPaused()) { SetPause(false); }
	else { Pause(); }
}

/*
void AM1_TankPlayerController::OnGameWin()
{

}

void AM1_TankPlayerController::OnGameLose()
{

}
*/

