// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyGame_EnemySpawner.generated.h"

class AMyGame_EnemyCharacter;
class AMyGame_RangedEnemy;
class AMyGame_PlayerCharacter;
UCLASS()
class AMyGame_EnemySpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyGame_EnemySpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> StaticMesh;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UMaterialInstance> InactiveMaterial;

	UPROPERTY(EditAnywhere, Category = "Values")
	int32 BaseHealth = 50;

	UPROPERTY(VisibleAnywhere, Category = "Values")
	int32 CurrentHealth = -1;

	UPROPERTY(EditAnywhere, Category = "Summons")
	TSubclassOf<AMyGame_EnemyCharacter> BasicEnemyType;

	UPROPERTY(EditAnywhere, Category = "Summons")
	TSubclassOf<AMyGame_RangedEnemy> RangedEnemyType;

	UPROPERTY(VisibleAnywhere, Category = "Player Tracking")
	TArray<AMyGame_PlayerCharacter*> PlayerCharacters;

public:
	UFUNCTION()
	void SpawnEnemy();

	UFUNCTION()
	void FireProjectile();

	UFUNCTION()
	void ChangeHealth(int32 Amount);

private:
	UFUNCTION()
	void Deactivate();

public:
	UPROPERTY(EditAnywhere, Category = "Summons")
	int32 BaseEnemyCap = 4;

	UPROPERTY(EditAnywhere, Category = "Summons")
	int32 ThreatenedEnemyCap = 6;

	UPROPERTY(VisibleAnywhere, Category = "Summons")
	int32 CurrentEnemyCap = 4;

	UPROPERTY(VisibleAnywhere, Category = "Summons")
	int32 CurrentSpawns = 0;

	UPROPERTY(VisibleAnywhere, Category = "Values")
	bool IsActive = true;

	UPROPERTY(EditAnywhere, Category = "Summons")
	int32 MinSpawnDistance = 200;

	UPROPERTY(EditAnywhere, Category = "Summons")
	int32 MaxSpawnDistance = 800;

};
