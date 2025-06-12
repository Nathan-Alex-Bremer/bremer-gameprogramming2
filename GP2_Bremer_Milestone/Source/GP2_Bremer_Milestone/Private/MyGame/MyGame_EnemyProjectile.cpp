// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_EnemyProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "MyGame/MyGame_EnemyCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MyGame/MyGame_PlayerCharacter.h"
#include "MyGame/MyGame_GameModeBase.h"

// Sets default values
AMyGame_EnemyProjectile::AMyGame_EnemyProjectile()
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
void AMyGame_EnemyProjectile::BeginPlay()
{
	Super::BeginPlay();

	StaticMesh->OnComponentHit.AddDynamic(this, &AMyGame_EnemyProjectile::OnHit);
	
}

// Called every frame
void AMyGame_EnemyProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


}

void AMyGame_EnemyProjectile::FireInDirection(const FVector& ShootDirection)
{
	ProjectileMovement->Velocity = ShootDirection * MoveSpeed;
}

void AMyGame_EnemyProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{

	if (AMyGame_PlayerCharacter* Player = Cast<AMyGame_PlayerCharacter>(OtherActor)) {
		// Make sure we're colliding with the target's body and not their hitbox!
		if (OtherComp->GetName() == TEXT("CollisionCylinder")) {
			// Apply damage based on hitbox type
				// Update Health via GameMode
			if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
				UE_LOG(LogTemp, Display, TEXT("Player colliding with Enemy attack hitbox!"));
				GameMode->PlayerChangeHealth(Player->GetCharacterID(), -3);
			}
		}
	}

	// Destroy projectile, even if it didn't hit an enemy
	Destroy();
}

