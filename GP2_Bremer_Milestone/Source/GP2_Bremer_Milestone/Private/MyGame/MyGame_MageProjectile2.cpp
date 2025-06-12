// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_MageProjectile2.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "MyGame/MyGame_EnemyCharacter.h"
#include "MyGame/MyGame_EnemySpawner.h"

// Sets default values
AMyGame_MageProjectile2::AMyGame_MageProjectile2()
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
void AMyGame_MageProjectile2::BeginPlay()
{
	Super::BeginPlay();

	// Set up collision callback
	StaticMesh->OnComponentBeginOverlap.AddDynamic(this, &AMyGame_MageProjectile2::OnPrimitiveComponentBeginOverlapCallback);
	
}

// Called every frame
void AMyGame_MageProjectile2::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyGame_MageProjectile2::FireInDirection(const FVector& ShootDirection)
{
	ProjectileMovement->Velocity = ShootDirection * MoveSpeed;
}

void AMyGame_MageProjectile2::OnPrimitiveComponentBeginOverlapCallback(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// If other actor is enemy
	if (AMyGame_EnemyCharacter* Enemy = Cast<AMyGame_EnemyCharacter>(OtherActor)) {
		// Apply damage based on hitbox type
		if (OverlappedComponent->GetName() == TEXT("Static Mesh")) {
			UE_LOG(LogTemp, Display, TEXT("Enemy colliding with projectile Hitbox!"));
			Enemy->ChangeDamage(-5);
		}
	}

	if (AMyGame_EnemySpawner* EnemySpawner = Cast<AMyGame_EnemySpawner>(OtherActor)) {

		EnemySpawner->ChangeHealth(-3);
		UE_LOG(LogTemp, Display, TEXT("Enemy Spawner colliding with Projectile Hitbox!"));

	}
}

