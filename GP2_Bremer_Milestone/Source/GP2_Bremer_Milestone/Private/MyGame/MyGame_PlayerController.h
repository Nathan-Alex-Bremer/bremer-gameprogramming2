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

private:
	void PauseCallback(const FInputActionValue& Value);

};
