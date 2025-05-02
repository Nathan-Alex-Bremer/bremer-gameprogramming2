// Fill out your copyright notice in the Description page of Project Settings.


#include "Milestone2/M2_GameModeBase.h"
#include "Milestone1/M1_TankPawn.h"
#include "Milestone1/M1_TankPlayerController.h"
#include "Milestone2/M2_GameStateBase.h"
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

	M2GameState = GetGameState<AM2_GameStateBase>();

	M2GameState->TimeRemaining = GameTime;
	M2GameState->EnemiesRemaining = StartingEnemies;
	M2GameState->AmmoRemaining = StartingAmmo;
}

void AM2_GameModeBase::Tick(float DeltaTime)
{
	if (M2GameState->TimeRemaining > 0) {
		M2GameState->TimeRemaining -= DeltaTime;
		UE_LOG(LogTemp, Display, TEXT("Time: %f"), M2GameState->TimeRemaining);

		if (M2GameState->TimeRemaining <= 0) {
			UE_LOG(LogTemp, Display, TEXT("Time's Up!"));
			M2GameState->GameStatus = 1;
		}
	}
}

void AM2_GameModeBase::ReduceAmmo()
{
	M2GameState->AmmoRemaining -= 1;
	UE_LOG(LogTemp, Display, TEXT("Ammo: %d"), M2GameState->AmmoRemaining);
	if (M2GameState->AmmoRemaining == 0) {
		UE_LOG(LogTemp, Display, TEXT("Out of ammo!"));
		M2GameState->GameStatus = 1;
	}
}

void AM2_GameModeBase::ReduceEnemyCount()
{
	M2GameState->EnemiesRemaining -= 1;
	UE_LOG(LogTemp, Display, TEXT("Enemies left: %d"), M2GameState->EnemiesRemaining);
	if (M2GameState->EnemiesRemaining == 0) {
		UE_LOG(LogTemp, Display, TEXT("You win!"));
		M2GameState->GameStatus = 2;
	}
}
