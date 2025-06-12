// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MyGame_PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class AMyGame_GameModeBase;
struct FInputActionValue;
class UAIPerceptionStimuliSourceComponent;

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

public:
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UAIPerceptionStimuliSourceComponent> StimuliSource;

private:
	/*
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UCameraComponent> Camera;
	*/
	


	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> PawnContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> Attack1Action;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> Attack2Action;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> Attack3Action;
	
	// TODO: Just keep one reference to the GameMode if we see a big performance drain
	/*
	UPROPERTY(VisibleAnywhere, Category = "References")
	TObjectPtr<AMyGame_GameModeBase> GameMode;
	*/

protected:
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UAudioComponent> AudioComponent;

	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<USoundBase> Attack1Sound;

	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<USoundBase> Attack2Sound;

	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<USoundBase> Attack3Sound;

	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<USoundBase> HurtSound;

	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<USoundAttenuation> AttenuationSettings;
	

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

	UPROPERTY(EditAnywhere, Category = "Data")
	FString PlayerClass;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Attack Data")
	int32 CurrentAttack = 0;

	UPROPERTY(VisibleAnywhere, Category = "Attack Data")
	float AttackTimer = 0.f;

public:
	void ChangeHealth(int32 HealthChange);

	void ChangeState(int32 StateChange);

	void ChangeCooldown(float NewCooldown);

	void SetCharacterID(int32 NewID);

	int32 GetHealth();

	int32 GetState();

	float GetCooldown();

	int32 GetCharacterID();

	void SetClass(FString NewClass);

	FString GetClass();

private:
	// Defining callback functions
	// Passing in data via Value variable
	void MoveCallback(const FInputActionValue& Value); // const = it's not being modified, & = we're passing in the object itself not a copy
	void LookCallback(const FInputActionValue& Value);
	void JumpCallback(const FInputActionValue& Value);

protected:
	virtual void Attack1Callback(const FInputActionValue& Value);
	virtual void Attack2Callback(const FInputActionValue& Value);
	virtual void Attack3Callback(const FInputActionValue& Value);
	virtual void Attack3OngoingCallback(const FInputActionValue& Value); // Until I can figure out why this doesn't work in Warrior definition

	virtual void ResetAttack(int32 AttackValue);
};
