// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "M2_GameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class AM2_GameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	float TimeRemaining = -1.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	int32 EnemiesRemaining = -1;

	// UPROPERTY(VisibleAnywhere, Category = "Game Rules")
	// int32 AmmoRemaining = -1;

	// UPROPERTY(VisibleAnywhere, Category = "Game Rules")
	// float GasRemaining = -1.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	int32 GameStatus = 0;
};
