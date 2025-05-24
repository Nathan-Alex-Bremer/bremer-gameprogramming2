// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_EnemyCharacter.h"
#include "MyGame/MyGame_PlayerCharacter.h"
#include "MyGame/MyGame_GameModeBase.h"

// Sets default values
AMyGame_EnemyCharacter::AMyGame_EnemyCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// TODO: Initialize hitboxes for collision
	AttackHitbox = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Attack Hitbox"));
	AttackHitbox->SetupAttachment(GetRootComponent());
	AttackHitbox->SetCollisionProfileName(TEXT("NoCollision")); // Default to no collision, set to OverlapAllDynamic when active
	AttackHitbox->SetVisibility(false); // Make invisible on start

}

// Called when the game starts or when spawned
void AMyGame_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = BaseHealth;

	// Set up collision callback
	AttackHitbox->OnComponentBeginOverlap.AddDynamic(this, &AMyGame_EnemyCharacter::OnPrimitiveComponentBeginOverlapCallback);
	
}

// Called every frame
void AMyGame_EnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// Handle Attack timing
	if (bIsAttacking) {
		AttackTimer -= DeltaTime;
		if (AttackTimer <= 0.f) {
			AttackTimer = 0.f;
			ResetAttack();
			bIsAttacking = false;

		}
	}
}

// Called to bind functionality to input
void AMyGame_EnemyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AMyGame_EnemyCharacter::OnPrimitiveComponentBeginOverlapCallback(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// TODO: Check that enemy 
	// If other actor is enemy
	if (AMyGame_PlayerCharacter* Player = Cast<AMyGame_PlayerCharacter>(OtherActor)) {
		// Apply damage based on hitbox type
		if (OverlappedComponent->GetName() == TEXT("Attack Hitbox")) {
			// Update Health via GameMode
			if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
				UE_LOG(LogTemp, Display, TEXT("Player colliding with Enemy attack hitbox!"));
				GameMode->PlayerChangeHealth(Player->GetCharacterID(), -3);
			}
		}
	}
}

void AMyGame_EnemyCharacter::ResetAttack()
{
	AttackHitbox->SetCollisionProfileName(TEXT("NoCollision")); // Default to no collision, set to OverlapAllDynamic when active
	AttackHitbox->SetVisibility(false); // Make invisible on start
}

void AMyGame_EnemyCharacter::Attack()
{
	AttackHitbox->SetCollisionProfileName(TEXT("OverlapAllDynamic")); // Default to no collision, set to OverlapAllDynamic when active
	AttackHitbox->SetVisibility(true); // Make invisible on start
	bIsAttacking = true;
	AttackTimer = 0.1f;
}

void AMyGame_EnemyCharacter::ChangeDamage(float DamageChange)
{
	CurrentHealth += DamageChange;
	UE_LOG(LogTemp, Display, TEXT("Enemy Health: %d"), CurrentHealth);

	// Stun self on taking damage (TODO: If we add like a poison effect or something this should be changed)
	if (DamageChange < 0) {
		SetIsStunned(true);
	}

	// If Health reaches 0, destroy enemy
	if (CurrentHealth <= 0) {
		// TODO: Destroy enemy object
	}
}

bool AMyGame_EnemyCharacter::GetIsStunned()
{
	return bIsStunned;
}

void AMyGame_EnemyCharacter::SetIsStunned(bool Stun)
{
	bIsStunned = Stun;
}

float AMyGame_EnemyCharacter::GetStunLength()
{
	return StunLength;
}

void AMyGame_EnemyCharacter::DelayedDestroy()
{
	UE_LOG(LogTemp, Display, TEXT("Running DelayedDestroy!"));
	FTimerHandle DeathTimerHandle;
	GetWorldTimerManager().SetTimer(DeathTimerHandle, this, &AMyGame_EnemyCharacter::DestroySelf, 1.0f);
}

void AMyGame_EnemyCharacter::DestroySelf()
{
	UE_LOG(LogTemp, Display, TEXT("Running DestroySelf!"));
	// Is this even necessary?
	Destroy();
}

