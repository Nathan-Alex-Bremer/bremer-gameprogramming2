// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_GameModeBase.h"
#include "MyGame/MyGame_GameStateBase.h"
#include "MyGame/MyGame_PlayerState.h"
#include "MyGame/MyGame_PlayerCharacter.h"
#include "MyGame/MyGame_PlayerController.h"

#include "MyGame/MyGame_WarriorCharacter.h"
#include "MyGame/MyGame_MageCharacter.h"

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

		PlayerController = Cast<AMyGame_PlayerController>(PlayerState->GetOwner());

		// Getting PlayerController (apparently owns the PlayerState)
		if (PlayerController) {

			// Spawn in first character
			if (AMyGame_PlayerCharacter* DefaultPlayerCharacter = Cast<AMyGame_PlayerCharacter>(PlayerController->GetPawn())) {
				// Initialize GameState variables
				PlayerState->ActivePlayer = DefaultPlayerCharacter->GetCharacterID();
				PlayerState->PlayerCharacters.Add(DefaultPlayerCharacter);
				PlayerState->CurrentPlayerHealth = DefaultPlayerCharacter->GetHealth();
				PlayerState->CurrentPlayerCooldown = DefaultPlayerCharacter->GetCooldown();
				PlayerState->CurrentPlayerState = DefaultPlayerCharacter->GetState();
				
				// Increment ID assigner variable
				CurrentID++;
			}

			// Spawn in other characters manually

			for (int i = 0; i < PlayerCharacterTypes.Num(); i++) {
				AMyGame_PlayerCharacter* NewCharacter = GetWorld()->SpawnActor<AMyGame_PlayerCharacter>(PlayerCharacterTypes[i], FirstSpawnLocation, FirstSpawnRotation);

				// Initialize and attach to list of current characters
				if (NewCharacter) {
					PlayerState->PlayerCharacters.Add(NewCharacter);

					NewCharacter->SetCharacterID(CurrentID);
					CurrentID++;

					// Update next spawning position
					FirstSpawnLocation.X += 100.f;
				}
			}

		}

		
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

	if (PlayerState->ActivePlayer == ChangePlayer->GetCharacterID()) {
		PlayerState->CurrentPlayerHealth += HealthChange;
	}

	// TODO: Handle case where character dies!
}

void AMyGame_GameModeBase::SwapPlayer()
{
	// TODO: Grab reference to Pawn we're decoupling from
	// TODO: Make sure that we have in fact changed pawns by comparing old ID to new ID

	// Update active player signifier to next player in array (we do this first so we have an easy ID number)
	PlayerState->ActivePlayer = (PlayerState->ActivePlayer + 1) % PlayerState->PlayerCharacters.Num();
	PlayerController->Possess(PlayerState->PlayerCharacters[PlayerState->ActivePlayer]);

	// Update PlayerState
	if (AMyGame_PlayerCharacter* NewPlayerCharacter = Cast<AMyGame_PlayerCharacter>(PlayerController->GetPawn())) {
		// Initialize GameState variables
		PlayerState->CurrentPlayerHealth = NewPlayerCharacter->GetHealth();
		PlayerState->CurrentPlayerCooldown = NewPlayerCharacter->GetCooldown();
		PlayerState->CurrentPlayerState = NewPlayerCharacter->GetState();
	}
}

void AMyGame_GameModeBase::PlayerSetCooldown(int32 Player, float Cooldown)
{
	
	AMyGame_PlayerCharacter* ChangePlayer = Cast<AMyGame_PlayerCharacter>(PlayerState->PlayerCharacters[PlayerState->ActivePlayer]);

	// PlayerCharacter can handle the cooldown themselves I think
	/*
	ChangePlayer->ChangeCooldown(Cooldown);
	*/
	

	if (PlayerState->ActivePlayer == ChangePlayer->GetCharacterID()) {
		PlayerState->CurrentPlayerCooldown += Cooldown;
	}
}

void AMyGame_GameModeBase::SetGameState(int32 NewState)
{
	// Since we can only change the currently active player's state, we can do this a bit differently
	AMyGame_PlayerCharacter* ChangePlayer = Cast<AMyGame_PlayerCharacter>(PlayerState->PlayerCharacters[PlayerState->ActivePlayer]);
	ChangePlayer->ChangeState(NewState);
	PlayerState->CurrentPlayerState = NewState;
}

void AMyGame_GameModeBase::AddPlayerCharacter(AMyGame_PlayerCharacter* Character)
{
}
