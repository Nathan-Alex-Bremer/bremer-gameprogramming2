// Fill out your copyright notice in the Description page of Project Settings.


#include "Milestone2/M2_GameModeBase.h"
#include "Milestone1/M1_TankPawn.h"
#include "Milestone1/M1_TankPlayerController.h"
#include "Milestone2/M2_GameStateBase.h"
#include "Milestone2/M2_PlayerState.h"
#include "Kismet/GameplayStatics.h"

AM2_GameModeBase::AM2_GameModeBase()
{
	PrimaryActorTick.bCanEverTick = true;

	DefaultPawnClass = AM1_TankPawn::StaticClass();
	PlayerControllerClass = AM1_TankPlayerController::StaticClass();
	GameStateClass = AM2_GameStateBase::StaticClass();
}

void AM2_GameModeBase::BeginPlay()
{
	Super::BeginPlay();

	if (!M2GameState) { AM2_GameModeBase::SetupGameComponents(); }

	// M2GameState->AmmoRemaining = StartingAmmo;
	// M2GameState->GasRemaining = StartingGas;
}

void AM2_GameModeBase::Tick(float DeltaTime)
{
	if (M2GameState->TimeRemaining > 0) {
		M2GameState->TimeRemaining -= DeltaTime;
		UE_LOG(LogTemp, Display, TEXT("Time: %f"), M2GameState->TimeRemaining);

		if (M2GameState->TimeRemaining <= 0) {
			UE_LOG(LogTemp, Display, TEXT("Time's Up!"));
			M2GameState->GameStatus = 1;

			// OnGameLose.Broadcast();
			UGameplayStatics::SetGamePaused(this, true);
		}
	}
}

void AM2_GameModeBase::ReduceAmmo()
{
	M2PlayerState->AmmoRemaining -= 1;
	UE_LOG(LogTemp, Display, TEXT("Ammo: %d"), M2PlayerState->AmmoRemaining);
	if (M2PlayerState->AmmoRemaining == 0) {
		UE_LOG(LogTemp, Display, TEXT("Out of ammo!"));
		M2GameState->GameStatus = 1;

		// OnGameLose.Broadcast();
		UGameplayStatics::SetGamePaused(this, true);
	}
}

void AM2_GameModeBase::ReduceEnemyCount()
{
	M2GameState->EnemiesRemaining -= 1;
	UE_LOG(LogTemp, Display, TEXT("Enemies left: %d"), M2GameState->EnemiesRemaining);
	if (M2GameState->EnemiesRemaining == 0) {
		UE_LOG(LogTemp, Display, TEXT("You win!"));
		M2GameState->GameStatus = 2;

		// OnGameWin.Broadcast();
		UGameplayStatics::SetGamePaused(this, true);
	}
}

void AM2_GameModeBase::IncreaseEnemyCount()
{
	if (!M2GameState) { AM2_GameModeBase::SetupGameComponents(); }
	M2GameState->EnemiesRemaining += 1;
	UE_LOG(LogTemp, Display, TEXT("Added enemy! Enemies left: %d"), M2GameState->EnemiesRemaining);
}

void AM2_GameModeBase::UpdateGas(bool IsBoosting)
{
	float DeltaTime = GetWorld()->GetDeltaSeconds();
	if (IsBoosting) {
		M2PlayerState->GasRemaining -= (30.f * DeltaTime);
		if (M2PlayerState->GasRemaining < 0.f) {
			M2PlayerState->GasRemaining = 0.f;
		}
		UE_LOG(LogTemp, Display, TEXT("Gas Remaining: %f"), M2PlayerState->GasRemaining);
	}
	else {
		M2PlayerState->GasRemaining += (15.f * DeltaTime);
		if (M2PlayerState->GasRemaining > 100.f) {
			M2PlayerState->GasRemaining = 100.f;
		}
	}
}

void AM2_GameModeBase::SetupGameComponents()
{
	if (!M2GameState) {
		M2GameState = GetGameState<AM2_GameStateBase>();

		// Setting up PlayerState stuff
		M2PlayerState = Cast<AM2_PlayerState>(M2GameState->PlayerArray[0]); // TODO: Does this even work

		M2GameState->TimeRemaining = GameTime;
		M2GameState->EnemiesRemaining = StartingEnemies;


		M2PlayerState->AmmoRemaining = StartingAmmo;
		M2PlayerState->GasRemaining = StartingGas;
	}
	
}
