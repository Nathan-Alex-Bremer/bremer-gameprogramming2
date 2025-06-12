// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_GameModeBase.h"
#include "MyGame/MyGame_GameStateBase.h"
#include "MyGame/MyGame_PlayerState.h"
#include "MyGame/MyGame_PlayerCharacter.h"
#include "MyGame/MyGame_PlayerController.h"
#include "Blueprint/UserWidget.h"
#include "MyGame/MyGame_WarriorCharacter.h"
#include "MyGame/MyGame_MageCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "MyGame/MyGame_CameraActor.h"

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
		
		InitializeValues();
		
	}
}

void AMyGame_GameModeBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// TODO: So inefficient! Fix later!
	if (AMyGame_PlayerCharacter* ActivePlayer = PlayerState->PlayerCharacters[PlayerState->ActivePlayer]) {
		CameraActor->SetActorLocation(FVector(ActivePlayer->GetActorLocation().X - 300, ActivePlayer->GetActorLocation().Y, ActivePlayer->GetActorLocation().Z + 880));
	}
	
}

void AMyGame_GameModeBase::InitializeValues()
{
	// In its own function so everything can be initialized as soon as is necessary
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
			PlayerState->CurrentPlayerClass = DefaultPlayerCharacter->GetClass();

			// Increment ID assigner variable
			CurrentID++;

			// Update number of player characters in PlayerState
			PlayerState->NumPlayers += 1;

			// Spawn in camera
			FVector CameraSpawnLocation = FVector(DefaultPlayerCharacter->GetActorLocation().X - 300, DefaultPlayerCharacter->GetActorLocation().Y, DefaultPlayerCharacter->GetActorLocation().Z + 880);
			if (CameraActorType) {
				CameraActor = GetWorld()->SpawnActor<AMyGame_CameraActor>(CameraActorType, CameraSpawnLocation, FirstSpawnRotation);
			}
		}

		// Spawn in other characters manually

		for (int i = 0; i < PlayerCharacterTypes.Num(); i++) {
			AMyGame_PlayerCharacter* NewCharacter = GetWorld()->SpawnActor<AMyGame_PlayerCharacter>(PlayerCharacterTypes[i], FirstSpawnLocation, FirstSpawnRotation);

			// Initialize and attach to list of current characters
			if (NewCharacter) {
				PlayerState->PlayerCharacters.Add(NewCharacter);

				NewCharacter->SetCharacterID(CurrentID);
				CurrentID++;

				// Update number of player characters in PlayerState
				PlayerState->NumPlayers += 1;

				// Update next spawning position
				FirstSpawnLocation.X += 100.f;
			}
		}

	}
}

void AMyGame_GameModeBase::PlayerChangeHealth(int32 Player, int32 HealthChange)
{
	AMyGame_PlayerCharacter* ChangePlayer = PlayerState->PlayerCharacters[Player];
	ChangePlayer->ChangeHealth(HealthChange);
	UE_LOG(LogTemp, Display, TEXT("Player %d Health: %d"), ChangePlayer->GetCharacterID(), ChangePlayer->GetHealth());

	if (PlayerState->ActivePlayer == ChangePlayer->GetCharacterID()) {
		PlayerState->CurrentPlayerHealth += HealthChange;
	}

	// TODO: Handle case where character dies!
	if (ChangePlayer->GetHealth() <= 0) {
		UE_LOG(LogTemp, Display, TEXT("A player has died!"));
		GameState->GameStatus = 1;

		// OnGameLose.Broadcast();
		PlayerController->WinLossWidget->SetVisibility(ESlateVisibility::Visible);
		UGameplayStatics::SetGamePaused(this, true);
	}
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
		PlayerState->CurrentPlayerClass = NewPlayerCharacter->GetClass();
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
		PlayerState->CurrentPlayerCooldown = Cooldown;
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

void AMyGame_GameModeBase::CheckWin(int32 CurrentSafePlayers)
{
	if (CurrentSafePlayers == PlayerState->NumPlayers) {
		if (GameState->DefeatedSpawners >= SpawnersToWin) {
			UE_LOG(LogTemp, Display, TEXT("All player characters have reached the end of the level!"));
			GameState->GameStatus = 2;

			// OnGameLose.Broadcast();
			PlayerController->WinLossWidget->SetVisibility(ESlateVisibility::Visible);
			UGameplayStatics::SetGamePaused(this, true);
		}
		
	}
}

void AMyGame_GameModeBase::UpdatePuzzleTrigger(int32 TriggerID, int32 Change)
{

}

void AMyGame_GameModeBase::UpdateDefeatedSpawners()
{
	GameState->DefeatedSpawners += 1;
}

void AMyGame_GameModeBase::UnpauseButton()
{
	
	if (IsPaused()) { 
		UGameplayStatics::SetGamePaused(this, false); 
		PlayerController->PauseMenuWidget->SetVisibility(ESlateVisibility::Collapsed);
		PlayerController->SetShowMouseCursor(false);
	}

	// TODO: Hide pause menu
}

void AMyGame_GameModeBase::QuitButton()
{
	// TODO: Go to main menu, hide pause menu
	PlayerController->PauseMenuWidget->SetVisibility(ESlateVisibility::Collapsed);
	PlayerController->WinLossWidget->SetVisibility(ESlateVisibility::Collapsed);
	PlayerController->SetShowMouseCursor(false);
	UGameplayStatics::OpenLevel(this, TEXT("MyGame_MainMenu"));
	
}

void AMyGame_GameModeBase::RestartButton()
{
	// TODO: Hide pause menu
	PlayerController->PauseMenuWidget->SetVisibility(ESlateVisibility::Collapsed);
	PlayerController->WinLossWidget->SetVisibility(ESlateVisibility::Collapsed);
	PlayerController->SetShowMouseCursor(false);
	UGameplayStatics::SetGamePaused(this, false); // TODO: Is this necessary
	UGameplayStatics::OpenLevel(this, TEXT("MyGame_ForestLevel"));
}

TArray<AMyGame_PlayerCharacter*> AMyGame_GameModeBase::GetPlayerCharacters()
{
	// Safeguarding against nonexistant PlayerState
	// This is really dumb! There's gotta be a better way to ensure GameModeBase's BeginPlay() runs before any calls
	if (!PlayerState) {
		InitializeValues();
	}
	return PlayerState->PlayerCharacters;
	
}
