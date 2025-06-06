// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MyGame/MyGame_PlayerCharacter.h"
#include "MyGame_MageCharacter.generated.h"

class AMyGame_MageProjectile1;
class AMyGame_MageProjectile2;
class AMyGame_MageProjectileHeal;
/**
 * 
 */
UCLASS()
class AMyGame_MageCharacter : public AMyGame_PlayerCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyGame_MageCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void Attack1Callback(const FInputActionValue& Value) override;
	virtual void Attack2Callback(const FInputActionValue& Value) override;
	virtual void Attack3Callback(const FInputActionValue& Value) override;

	virtual void ResetAttack(int32 AttackValue) override;

private:
	// Unique components (hitboxes)
	// Location where projectiles are spawned
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<USceneComponent> SpellPosition;

	UPROPERTY(EditAnywhere, Category = "Projectiles")
	TSubclassOf<AMyGame_MageProjectile1> Attack1ProjectileClass;

	UPROPERTY(EditAnywhere, Category = "Projectiles")
	TSubclassOf<AMyGame_MageProjectile2> Attack2ProjectileClass;

	UPROPERTY(EditAnywhere, Category = "Projectiles")
	TSubclassOf<AMyGame_MageProjectileHeal> Attack3ProjectileClass;
	
};
