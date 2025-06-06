// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_MageProjectileHeal.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "MyGame/MyGame_PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AMyGame_MageProjectileHeal::AMyGame_MageProjectileHeal()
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
void AMyGame_MageProjectileHeal::BeginPlay()
{
	Super::BeginPlay();

	StaticMesh->OnComponentHit.AddDynamic(this, &AMyGame_MageProjectileHeal::OnHit);

}

// Called every frame
void AMyGame_MageProjectileHeal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyGame_MageProjectileHeal::FireInDirection(const FVector& ShootDirection)
{
	ProjectileMovement->Velocity = ShootDirection * MoveSpeed;
}

void AMyGame_MageProjectileHeal::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (AMyGame_PlayerCharacter* OtherPlayer = Cast<AMyGame_PlayerCharacter>(OtherActor)) {
		OtherPlayer->ChangeHealth(3);
	}

	// Destroy projectile, even if it didn't hit an enemy
	Destroy();
}

