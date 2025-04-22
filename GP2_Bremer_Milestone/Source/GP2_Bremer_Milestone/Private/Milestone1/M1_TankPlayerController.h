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
class UM1_TankProjectile;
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

private:
	void PauseCallback(const FInputActionValue& Value);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<UM1_TankProjectile> ProjectileClass;
};
