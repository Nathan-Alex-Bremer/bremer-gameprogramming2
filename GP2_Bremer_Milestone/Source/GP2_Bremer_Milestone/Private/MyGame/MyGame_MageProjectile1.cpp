// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_MageProjectile1.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "MyGame/MyGame_EnemyCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MyGame/MyGame_EnemySpawner.h"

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

	StaticMesh->OnComponentHit.AddDynamic(this, &AMyGame_MageProjectile1::OnHit);
	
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

void AMyGame_MageProjectile1::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (AMyGame_EnemyCharacter* Enemy = Cast<AMyGame_EnemyCharacter>(OtherActor)) {
		Enemy->ChangeDamage(-3);
		Enemy->FindComponentByClass<UCharacterMovementComponent>()->AddImpulse(GetActorForwardVector() * FVector(300.0f, 300.0f, 0.0f) + FVector(0.0f, 0.0f, 150.0f), true);
	}

	if (AMyGame_EnemySpawner* EnemySpawner = Cast<AMyGame_EnemySpawner>(OtherActor)) {

		EnemySpawner->ChangeHealth(-3);
		UE_LOG(LogTemp, Display, TEXT("Enemy Spawner colliding with Projectile Hitbox!"));

	}

	// Destroy projectile, even if it didn't hit an enemy
	Destroy();
}

