// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_MainMenuGameMode.h"
#include "MyGame/MyGame_MainMenuPlayerController.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"

AMyGame_MainMenuGameMode::AMyGame_MainMenuGameMode()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AMyGame_MainMenuGameMode::BeginPlay()
{
	GameState = GetGameState<AGameStateBase>();
	APlayerState* PlayerState = Cast<APlayerState>(GameState->PlayerArray[0]); // TODO: Does this even work
	PlayerController = Cast<AMyGame_MainMenuPlayerController>(PlayerState->GetOwner());
	PlayerController->SetShowMouseCursor(true);
}

void AMyGame_MainMenuGameMode::StartGame()
{
	PlayerController->SetShowMouseCursor(false);
	UGameplayStatics::OpenLevel(this, TEXT("MyGame_ForestLevel"));
}
