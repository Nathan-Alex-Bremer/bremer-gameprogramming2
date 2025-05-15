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
	Super::BeginPlay();

	if (!GameState) {
		GameState = GetGameState<AMyGame_GameStateBase>();

		// Setting up PlayerState stuff
		PlayerState = Cast<AMyGame_PlayerState>(GameState->PlayerArray[0]); // TODO: Does this even work

		// Initialize GameState variables
	}
}

void AMyGame_GameModeBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMyGame_GameModeBase::PlayerChangeHealth(int32 Player, int32 HealthChange)
{
	AMyGame_PlayerCharacter* ChangePlayer = PlayerState->PlayerCharacters[Player];
	ChangePlayer->ChangeHealth(HealthChange);

	if (PlayerState->ActivePlayer == ChangePlayer->GetID()) {
		PlayerState->CurrentPlayerHealth += HealthChange;
	}

	// TODO: Handle case where character dies!
}

void AMyGame_GameModeBase::SwapPlayer(int32 NewPlayer)
{
}

void AMyGame_GameModeBase::PlayerSetCooldown(int32 Player, float Cooldown)
{
	AMyGame_PlayerCharacter* ChangePlayer = PlayerState->PlayerCharacters[Player];
	ChangePlayer->ChangeCooldown(Cooldown);

	if (PlayerState->ActivePlayer == ChangePlayer->GetID()) {
		PlayerState->CurrentPlayerCooldown += Cooldown;
	}
}

void AMyGame_GameModeBase::SetGameState(int32 NewState)
{
	// Since we can only change the currently active player's state, we can do this a bit differently
	AMyGame_PlayerCharacter* ChangePlayer = PlayerState->PlayerCharacters[PlayerState->ActivePlayer];
	ChangePlayer->ChangeState(NewState);
	PlayerState->CurrentPlayerState = NewState;
}

void AMyGame_GameModeBase::AddPlayerCharacter(AMyGame_PlayerCharacter* Character)
{
}
