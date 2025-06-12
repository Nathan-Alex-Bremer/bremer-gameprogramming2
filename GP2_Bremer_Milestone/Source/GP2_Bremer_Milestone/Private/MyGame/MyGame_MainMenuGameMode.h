// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGame_MainMenuGameMode.generated.h"

class AMyGame_MainMenuPlayerController;
/**
 * 
 */
UCLASS()
class AMyGame_MainMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMyGame_MainMenuGameMode();

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Credits Tracking")
	bool ShowCredits = false;

private:
	UPROPERTY(EditAnywhere, Category = "References")
	TObjectPtr<AMyGame_MainMenuPlayerController> PlayerController;

	UPROPERTY(EditAnywhere, Category = "References")
	FString FirstLevelName = "MyGame_Level1";

public:
	UFUNCTION(BlueprintCallable, Category = "Menu Functions")
	void StartGame();
	
};
