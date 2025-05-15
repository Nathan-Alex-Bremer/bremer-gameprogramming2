// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MyGame_PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

UCLASS()
class AMyGame_PlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyGame_PlayerCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UCameraComponent> Camera;


	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> PawnContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

private:
	UPROPERTY(VisibleAnywhere, Category = "Data")
	int32 CharacterID;
	
	UPROPERTY(EditAnywhere, Category = "Data")
	int32 BaseHealth;

	UPROPERTY(EditAnywhere, Category = "Data")
	int32 CurrentHealth;

	UPROPERTY(EditAnywhere, Category = "Data")
	float Cooldown;

	UPROPERTY(EditAnywhere, Category = "Data")
	int32 State;

public:
	void ChangeHealth(int32 HealthChange);

	void ChangeState(int32 StateChange);

	void ChangeCooldown(float NewCooldown);

	int32 GetHealth();

	int32 GetState();

	float GetCooldown();

	int32 GetID();

private:
	// Defining callback functions
	// Passing in data via Value variable
	void MoveCallback(const FInputActionValue& Value); // const = it's not being modified, & = we're passing in the object itself not a copy
	void LookCallback(const FInputActionValue& Value);
	void JumpCallback(const FInputActionValue& Value);
};
