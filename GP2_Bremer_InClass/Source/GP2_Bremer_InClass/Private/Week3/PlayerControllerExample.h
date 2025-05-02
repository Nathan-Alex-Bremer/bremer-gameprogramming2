// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PlayerControllerExample.generated.h"


// Forward declarations
class UInputMappingContext;
class UInputAction;
class UUserWidget;
struct FInputActionValue;

/**
 * 
 */
UCLASS()
class APlayerControllerExample : public APlayerController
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

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> HUDClass;

	// We want to keep hold of this pointer and we want it to be garbage collected properly, so we're marking it as UPROPERTY
	UPROPERTY()
	TObjectPtr<UUserWidget> HUDWidget;
};
