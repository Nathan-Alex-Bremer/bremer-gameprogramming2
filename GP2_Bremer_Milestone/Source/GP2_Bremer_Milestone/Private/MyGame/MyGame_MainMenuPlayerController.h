// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyGame_MainMenuPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class AMyGame_MainMenuPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> MainMenuClass;

public:
	UPROPERTY()
	TObjectPtr<UUserWidget> MainMenuWidget;
	
};
