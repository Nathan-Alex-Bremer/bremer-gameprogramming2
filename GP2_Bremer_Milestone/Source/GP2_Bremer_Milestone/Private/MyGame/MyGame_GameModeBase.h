// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGame_GameModeBase.generated.h"

class AMyGame_GameStateBase;
class AMyGame_PlayerStateBase;

/**
 * 
 */
UCLASS()
class AMyGame_GameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMyGame_GameModeBase();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	// References to Game State stuff
	AMyGame_GameStateBase* GameState;
	AMyGame_PlayerState* PlayerState;

public:
	// Variables - I don't think we have any yet!

private:
	// Functions - None needed yet
	
};
