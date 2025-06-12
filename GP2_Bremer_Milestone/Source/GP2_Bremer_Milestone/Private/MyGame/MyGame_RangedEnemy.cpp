// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_RangedEnemy.h"
#include "MyGame/MyGame_EnemyProjectile.h"
#include "Components/AudioComponent.h"

AMyGame_RangedEnemy::AMyGame_RangedEnemy()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpellPosition = CreateDefaultSubobject<USceneComponent>(TEXT("Spellcasting Position"));
	SpellPosition->SetupAttachment(GetRootComponent()); // TODO: Maybe handle this better??? Maybe move along with the skeletal mesh somehow
}

void AMyGame_RangedEnemy::Attack()
{
	UE_LOG(LogTemp, Display, TEXT("Enemy Ranged Attack fired!"));
	// Spawn projectile
	FVector SpellLocation = SpellPosition->GetComponentLocation();
	FRotator SpellRotation = SpellPosition->GetComponentRotation();

	AMyGame_EnemyProjectile* AttackProjectile = GetWorld()->SpawnActor<AMyGame_EnemyProjectile>(AttackProjectileClass, SpellLocation, SpellRotation);
	if (AttackProjectile) {
		FVector LaunchDirection = SpellRotation.Vector();
		LaunchDirection.Z = 0.f;
		LaunchDirection = LaunchDirection.GetSafeNormal();
		AttackProjectile->FireInDirection(LaunchDirection);
	}

	// Play attack sound
	if (AttackSound != nullptr) {
		AudioComponent->SetSound(AttackSound);
		AudioComponent->Play();
	}
}
