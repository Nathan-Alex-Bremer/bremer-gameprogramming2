// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MyGame_PlayerState.generated.h"

class AMyGame_PlayerCharacter;
/**
 * 
 */
UCLASS()
class AMyGame_PlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	int32 ActivePlayer = -1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	TArray<AMyGame_PlayerCharacter*> PlayerCharacters;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	int32 NumPlayers;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	int32 CurrentPlayerHealth = -1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	float CurrentPlayerCooldown = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	int32 CurrentPlayerState = -1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	FString CurrentPlayerClass = "";
};
