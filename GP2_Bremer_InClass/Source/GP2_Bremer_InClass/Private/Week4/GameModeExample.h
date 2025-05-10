// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameModeExample.generated.h"

// Delegate declarations
DECLARE_DELEGATE(FGameOver);

// Forward dec
class AGameStateExample;

/**
 * 
 */
UCLASS()
class AGameModeExample : public AGameModeBase
{
	GENERATED_BODY()

public:
	AGameModeExample();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	// Reference to our Game State Example object
	// TObjectPtr is only for UPROPERTY stuff, we can just use a regular pointer here
	AGameStateExample* GameStateExample;

public:

	UPROPERTY(EditAnywhere, Category = "Game Rules")
	float GameTime = 60.f; // How much time we start with

	UPROPERTY(EditAnywhere, Category = "Game Rules")
	int32 InitialPlayerLives = 3;

	// The Delegate that will broadcast when the game ends
	FGameOver OnGameOver; // Name of instance of delegate

private:
	// Callback function bound to OnGameOver
	// Some types of delegates, like single Delegates, can be handled by C++ directly
	void OnGameOverCallback();
};
