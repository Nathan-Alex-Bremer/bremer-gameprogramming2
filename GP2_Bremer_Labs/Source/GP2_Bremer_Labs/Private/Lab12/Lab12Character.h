// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Lab12Character.generated.h"

// Forward Declarations
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class USpringArmComponent;
class UCameraComponent;
class UAnimMontage;

UCLASS()
class ALab12Character : public ACharacter
{
	GENERATED_BODY()

#pragma region Unreal Functions
public:
	// Sets default values for this character's properties
	ALab12Character();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
#pragma endregion

private:
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	TObjectPtr<UAnimMontage> FireReloadMontage;

#pragma region Inputs

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> CharacterContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> FireAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ReloadAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> SprintAction;

#pragma endregion

	bool bIsSprinting = false;

private:
#pragma region Input Callbacks

	// Function used as a callback from an Input Action event
	void MoveCallback(const FInputActionValue& Value);
	void LookCallback(const FInputActionValue& Value);
	void FireCallback(const FInputActionValue& Value);
	void ReloadCallback(const FInputActionValue& Value);
	void SprintOngoingCallback(const FInputActionValue& Value);
	void SprintTriggeredCallback(const FInputActionValue& Value);

#pragma endregion


};
