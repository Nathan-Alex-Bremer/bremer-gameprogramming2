// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_GameModeBase.h"
#include "MyGame/MyGame_GameStateBase.h"
#include "MyGame/MyGame_PlayerState.h"
#include "MyGame/MyGame_PlayerCharacter.h"
#include "MyGame/MyGame_PlayerController.h"

AMyGame_GameModeBase::AMyGame_GameModeBase()
{
	PrimaryActorTick.bCanEverTick = true;

	DefaultPawnClass = AMyGame_PlayerCharacter::StaticClass();
	PlayerControllerClass = AMyGame_PlayerController::StaticClass();
	GameStateClass = AMyGame_GameStateBase::StaticClass();
}

void AMyGame_GameModeBase::BeginPlay()
{
	if (!GameState) {
		GameState = GetGameState<AMyGame_GameStateBase>();

		// Setting up PlayerState stuff
		PlayerState = Cast<AMyGame_PlayerState>(GameState->PlayerArray[0]); // TODO: Does this even work

		// Initialize GameState variables
	}
}

void AMyGame_GameModeBase::Tick(float DeltaTime)
{

}
