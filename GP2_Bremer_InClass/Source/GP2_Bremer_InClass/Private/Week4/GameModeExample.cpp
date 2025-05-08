// Fill out your copyright notice in the Description page of Project Settings.


#include "Week4/GameModeExample.h"
#include "Week3/PawnExample.h"
#include "Week3/PlayerControllerExample.h"
#include "Week4/GameStateExample.h"
#include "Kismet/GameplayStatics.h" // Kismet is the old name for Blueprints
#include "Week4/GameInstanceExample.h"
#include "Week4/PlayerStateExample.h"

AGameModeExample::AGameModeExample()
{
	// The actor will not tick without this!
	PrimaryActorTick.bCanEverTick = true;

	// Initializing some of the default classes of our GameMode (blueprint can override these)
	// This variable specifies a class, so grab a reference to the class
	DefaultPawnClass = APawnExample::StaticClass();
	PlayerControllerClass = APlayerControllerExample::StaticClass();
	GameStateClass = AGameStateExample::StaticClass();
	PlayerStateClass = APlayerStateExample::StaticClass();
}

void AGameModeExample::BeginPlay()
{
	Super::BeginPlay();

	// Grab a reference to the GameState casted to AGameStateExample type
	GameStateExample = GetGameState<AGameStateExample>();
	
	// Initialize time remaining when game starts, just in case
	GameStateExample->TimeRemaining = GameTime;

	// Grab a reference to our casted GameInstanceExample
	UGameInstanceExample* GameInstanceExample = GetWorld()->GetGameInstance<UGameInstanceExample>();

	// If data hasn't been initialized...
	if (GameInstanceExample->PersistentPlayerLives == -1) {
		// Initialize it!
		GameInstanceExample->PersistentPlayerLives = InitialPlayerLives;
	}

	// Update GameState to reflect the number of lives carried over from last level
	GameStateExample->CurrentPlayerLives = GameInstanceExample->PersistentPlayerLives;

	// Bind delegates when we generate our CBOs(?), not at runtime
	// Kind of like binding from input system, because this is actually the same exact thing

	// Bind OnGameOverCallback to FGameOver (single delegate)
	OnGameOver.BindUObject(this, &AGameModeExample::OnGameOverCallback);
}

void AGameModeExample::Tick(float DeltaTime)
{
	// While there's time left
	if (GameStateExample->TimeRemaining > 0.f) {
		// Count down the timer
		GameStateExample->TimeRemaining -= DeltaTime;
		UE_LOG(LogTemp, Display, TEXT("Time remaining: %f"), GameStateExample->TimeRemaining);

		// If time has now run out
		if (GameStateExample->TimeRemaining <= 0) {
			
			// End the game (restart level)
			GameStateExample->TimeRemaining = 0.f;
			UE_LOG(LogTemp, Display, TEXT("Ran out of time!"));

			// End the game
			OnGameOver.Execute(); // Alt, ExecuteIfBound() only executes if there's something listening

			// Decrement the number of lives
			UGameInstanceExample* GameInstanceExample = GetWorld()->GetGameInstance<UGameInstanceExample>();
			GameInstanceExample->PersistentPlayerLives -= 1;
			// Update GameState to reflect the number of lives carried over from last level
			GameStateExample->CurrentPlayerLives = GameInstanceExample->PersistentPlayerLives;

			// If we still have lives left
			if (GameInstanceExample->PersistentPlayerLives > 0) {
				// Unload current level, load new one
			// As opposed to LoadLevel, which loads a new level additively - lets you have multiple open at once
			// Load the Week 4 level
				UGameplayStatics::OpenLevel(this, TEXT("Week4"));
			}
			else {
				//Un-initialize the persistent life count for our next game, because the game is ending
				GameInstanceExample->PersistentPlayerLives = -1;

				// This is where we'd load back to the main menu or something
				UE_LOG(LogTemp, Display, TEXT("Game Over!"));
			}
		}
	}
}

void AGameModeExample::OnGameOverCallback()
{
	UE_LOG(LogTemp, Display, TEXT("Game Over Callback"));
}
