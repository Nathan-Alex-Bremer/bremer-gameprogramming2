// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "GameStateExample.generated.h"

/**
 * 
 */
UCLASS()
class AGameStateExample : public AGameStateBase
{
	GENERATED_BODY()
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	float TimeRemaining = -1.f;

	UPROPERTY(VisibleAnywhere, Category = "Game Rules")
	int32 CurrentPlayerLives = -1;
};
