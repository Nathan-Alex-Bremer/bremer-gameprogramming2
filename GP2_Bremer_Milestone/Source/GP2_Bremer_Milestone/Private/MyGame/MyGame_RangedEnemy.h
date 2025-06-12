// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MyGame/MyGame_EnemyCharacter.h"
#include "MyGame_RangedEnemy.generated.h"

class AMyGame_EnemyProjectile;
/**
 * 
 */
UCLASS()
class AMyGame_RangedEnemy : public AMyGame_EnemyCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyGame_RangedEnemy();

public:
	virtual void Attack() override;

private:
	// Unique components (hitboxes)
	// Location where projectiles are spawned
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<USceneComponent> SpellPosition;

	UPROPERTY(EditAnywhere, Category = "Projectiles")
	TSubclassOf<AMyGame_EnemyProjectile> AttackProjectileClass;
	
};
