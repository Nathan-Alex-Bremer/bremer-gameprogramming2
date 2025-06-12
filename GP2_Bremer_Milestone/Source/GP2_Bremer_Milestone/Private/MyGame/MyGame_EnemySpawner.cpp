// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_EnemySpawner.h"
#include "MyGame/MyGame_EnemyCharacter.h"
#include "MyGame/MyGame_RangedEnemy.h"
#include "MyGame/MyGame_PlayerCharacter.h"
#include "MyGame/MyGame_GameModeBase.h"

// Sets default values
AMyGame_EnemySpawner::AMyGame_EnemySpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);

}

// Called when the game starts or when spawned
void AMyGame_EnemySpawner::BeginPlay()
{
	Super::BeginPlay();

	if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
		PlayerCharacters = GameMode->GetPlayerCharacters();
	}

	CurrentHealth = BaseHealth;
	
}

// Called every frame
void AMyGame_EnemySpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	float ClosestPlayer = 9999999.f;
	for (AMyGame_PlayerCharacter* Player : PlayerCharacters) {
		float Distance = FMath::Abs((GetActorLocation() - Player->GetActorLocation()).Length());
		if (Distance < ClosestPlayer) {
			ClosestPlayer = Distance;
		}
	}

	if (ClosestPlayer <= 1500.f) {
		CurrentEnemyCap = ThreatenedEnemyCap;
	}
	else {
		CurrentEnemyCap = BaseEnemyCap;
	}

}

void AMyGame_EnemySpawner::SpawnEnemy()
{
	// Select random nearby location
	int32 XSpawnPos = FMath::RandRange(MinSpawnDistance, MaxSpawnDistance);
	int32 RandSignX = FMath::RandRange(0, 1);
	int32 YSpawnPos = FMath::RandRange(MinSpawnDistance, MaxSpawnDistance);
	int32 RandSignY = FMath::RandRange(0, 1);

	if (RandSignX == 0) { XSpawnPos *= -1; }
	if (RandSignY == 0) { YSpawnPos *= -1; }

	// Spawn in enemy
	int32 RandSpawnValue = FMath::RandRange(0, 3);
	if (RandSpawnValue == 0) {
		AMyGame_RangedEnemy* SpawnedEnemy = GetWorld()->SpawnActor<AMyGame_RangedEnemy>(RangedEnemyType, FVector(GetActorLocation().X + XSpawnPos, GetActorLocation().Y + YSpawnPos, GetActorLocation().Z), FRotator(0.f, 0.f, 0.f));
		if (SpawnedEnemy) {
			SpawnedEnemy->SetOwningSpawner(this);

			CurrentSpawns += 1;
		}
	}
	else {
		AMyGame_EnemyCharacter* SpawnedEnemy = GetWorld()->SpawnActor<AMyGame_EnemyCharacter>(BasicEnemyType, FVector(GetActorLocation().X + XSpawnPos, GetActorLocation().Y + YSpawnPos, GetActorLocation().Z), FRotator(0.f, 0.f, 0.f));
		if (SpawnedEnemy) {
			SpawnedEnemy->SetOwningSpawner(this);

			CurrentSpawns += 1;
		}
	}
	
	
}

void AMyGame_EnemySpawner::FireProjectile()
{
}

void AMyGame_EnemySpawner::ChangeHealth(int32 Amount)
{
	CurrentHealth += Amount;

	if (CurrentHealth <= 0) {
		Deactivate();
	}
}

void AMyGame_EnemySpawner::Deactivate()
{
	IsActive = false;
	StaticMesh->SetMaterial(0, InactiveMaterial);
	if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
		GameMode->UpdateDefeatedSpawners();
	}
}

