// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "M2_GameModeBase.generated.h"

class AM2_GameStateBase;
/**
 * 
 */
UCLASS()
class AM2_GameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AM2_GameModeBase();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	// Reference to GameStateExample object
	AM2_GameStateBase* M2GameState;

public:
	UPROPERTY(EditAnywhere, Category = "Game Rules")
	float GameTime = 120.f; // How much time we start with

	UPROPERTY(EditAnywhere, Category = "Game Rules")
	int32 StartingEnemies = 0;

	UPROPERTY(EditAnywhere, Category = "Game Rules")
	int32 StartingAmmo = 10;

public:
	virtual void ReduceAmmo();

	virtual void ReduceEnemyCount();
	
};
