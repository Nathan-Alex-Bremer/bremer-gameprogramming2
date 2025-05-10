// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "M1_TankPlayerController.generated.h"

/**
 * 
 */

class UInputMappingContext;
class UInputAction;
class AM2_GameModeBase;
class UUserWidget;
struct FInputActionValue;

UCLASS()
class AM1_TankPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:

	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;


private:

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> TankControllerContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> PauseAction;

	TObjectPtr<AM2_GameModeBase> GameMode;

private:
	void PauseCallback(const FInputActionValue& Value);

private:
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> HUDClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> HUDWidget;

	/*
	void OnGameWin();
	void OnGameLose();
	*/
};
