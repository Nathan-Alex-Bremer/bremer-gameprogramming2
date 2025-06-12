// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_MainMenuPlayerController.h"
#include "Blueprint/UserWidget.h"

void AMyGame_MainMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Set up HUD
	MainMenuWidget = CreateWidget(this, MainMenuClass);

	if (MainMenuWidget) {
		MainMenuWidget->AddToViewport();
	}
}
