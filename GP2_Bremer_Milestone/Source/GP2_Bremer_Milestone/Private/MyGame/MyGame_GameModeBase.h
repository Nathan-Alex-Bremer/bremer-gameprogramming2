// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGame_GameModeBase.generated.h"

class AMyGame_GameStateBase;
class AMyGame_PlayerStateBase;
class AMyGame_PlayerCharacter;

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

public:
	// Functions - None needed yet

	void PlayerChangeHealth(int32 Player, int32 HealthChange);
	
	void SwapPlayer(int32 NewPlayer);

	void PlayerSetCooldown(int32 Player, float Cooldown);

	void SetGameState(int32 NewState);

	void AddPlayerCharacter(AMyGame_PlayerCharacter* Character);
};
