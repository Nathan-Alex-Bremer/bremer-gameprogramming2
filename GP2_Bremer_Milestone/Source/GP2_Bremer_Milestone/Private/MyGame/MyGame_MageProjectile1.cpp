// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_MageProjectile1.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
AMyGame_MageProjectile1::AMyGame_MageProjectile1()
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
void AMyGame_MageProjectile1::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMyGame_MageProjectile1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyGame_MageProjectile1::FireInDirection(const FVector& ShootDirection)
{
	ProjectileMovement->Velocity = ShootDirection * MoveSpeed;
}

