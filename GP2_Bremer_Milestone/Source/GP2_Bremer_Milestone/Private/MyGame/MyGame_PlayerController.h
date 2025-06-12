// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyGame_PlayerController.generated.h"

// Forward declarations
class UInputMappingContext;
class UInputAction;
class UUserWidget;
struct FInputActionValue;
/**
 * 
 */
UCLASS()
class AMyGame_PlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> ControllerContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> PauseAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> SwapAction;

private:
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> HUDClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> HUDWidget;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> WinLossClass;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> PauseMenuClass;

public:

	UPROPERTY()
	TObjectPtr<UUserWidget> WinLossWidget;

	UPROPERTY()
	TObjectPtr<UUserWidget> PauseMenuWidget;

private:
	void PauseCallback(const FInputActionValue& Value);

	void SwapCallback(const FInputActionValue& Value);

};
