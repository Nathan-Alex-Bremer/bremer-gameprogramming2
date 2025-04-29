// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "M1_TankPawn.generated.h"

// Forward Declarations
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class AM1_TankProjectile;
class AM2_GameModeBase;
struct FInputActionValue;

UCLASS()
class AM1_TankPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AM1_TankPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:

	// GameMode Reference

	TObjectPtr<AM2_GameModeBase> GameMode;

	// Components

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> StaticMesh;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> TurretMesh;

	// Location where projectiles are spawned
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<USceneComponent> BarrelPosition;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UCameraComponent> Camera;

	// Input

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> TankPawnContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ShootAction;

	// Movement

	UPROPERTY(EditAnywhere, Category = "Movement")
	float MoveSpeed = 30.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float RotateSpeed = 180.f;

	// Spawnable classes

	UPROPERTY(EditAnywhere, Category = "Projectile")
	TSubclassOf<AM1_TankProjectile> ProjectileClass;

private:

	void LookCallback(const FInputActionValue& Value);
	void MoveCallback(const FInputActionValue& Value);
	void ShootCallback(const FInputActionValue& Value);
	void RotateTurret();
};
