// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGame_GameModeBase.generated.h"

class AMyGame_GameStateBase;
class AMyGame_PlayerState;
class AMyGame_PlayerController;
class AMyGame_PlayerCharacter;
class AMyGame_WarriorCharacter;
class AMyGame_MageCharacter;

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
	TObjectPtr<AMyGame_GameStateBase> GameState;
	TObjectPtr<AMyGame_PlayerState> PlayerState;
	TObjectPtr<AMyGame_PlayerController> PlayerController;

public:
	// Variables - I don't think we have any yet!

public:
	// Functions - None needed yet

	void PlayerChangeHealth(int32 Player, int32 HealthChange);
	
	void SwapPlayer(); // TODO: See if this can be made to work with requests to swap to a specific character

	void PlayerSetCooldown(int32 Player, float Cooldown);

	void SetGameState(int32 NewState);

	void AddPlayerCharacter(AMyGame_PlayerCharacter* Character);

	void CheckWin(int32 CurrentSafePlayers);

	void UpdatePuzzleTrigger(int32 TriggerID, int32 Change);

	UFUNCTION(BlueprintCallable, Category = "UI Interaction")
	void UnpauseButton();

	UFUNCTION(BlueprintCallable, Category = "UI Interaction")
	void QuitButton();

	UFUNCTION(BlueprintCallable, Category = "UI Interaction")
	void RestartButton();

private:

	// Character type references to spawn!
	UPROPERTY(EditAnywhere, Category = "Character Spawning")
	TSubclassOf<AMyGame_WarriorCharacter> WarriorCharacterType;

	UPROPERTY(EditAnywhere, Category = "Character Spawning")
	TSubclassOf<AMyGame_MageCharacter> MageCharacterType;

	UPROPERTY(EditAnywhere, Category = "Character Spawning")
	TArray<TSubclassOf<AMyGame_PlayerCharacter>> PlayerCharacterTypes;

	// TODO: Some way to define an array of characters to spawn in? Would be nicer to have an array of TSubclassOf

	UPROPERTY(EditAnywhere, Category = "Character Spawning")
	FVector FirstSpawnLocation = FVector(0.f, 0.f, 0.f);

	UPROPERTY(EditAnywhere, Category = "Character Spawning")
	FRotator FirstSpawnRotation = FRotator(0.f, 0.f, 0.f);

	UPROPERTY()
	int32 CurrentID = 0;
};
