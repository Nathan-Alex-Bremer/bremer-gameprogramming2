// Fill out your copyright notice in the Description page of Project Settings.


#include "Milestone1/M1_TankProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
AM1_TankProjectile::AM1_TankProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectile Movement"));
	ProjectileMovement->InitialSpeed = MoveSpeed;
	ProjectileMovement->MaxSpeed = MoveSpeed;
}

// Called when the game starts or when spawned
void AM1_TankProjectile::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AM1_TankProjectile::Tick(float DeltaTime)
{
	// Super::Tick(DeltaTime);
	// FVector MoveDirection = (GetActorForwardVector() * MoveSpeed * DeltaTime);

	// AddActorWorldOffset(MoveDirection, true);
	// TODO: Handle collision
	
}

// Called when the object is created
// Taken from Unreal Engine's projectile tutorial, I feel like this should be doable in the constructor though!
void AM1_TankProjectile::FireInDirection(const FVector& ShootDirection)
{
	ProjectileMovement->Velocity = ShootDirection * MoveSpeed;
}

