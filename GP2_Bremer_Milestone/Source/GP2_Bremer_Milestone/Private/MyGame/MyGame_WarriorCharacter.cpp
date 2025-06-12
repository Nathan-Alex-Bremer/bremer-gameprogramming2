// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_WarriorCharacter.h"
#include "MyGame/MyGame_GameModeBase.h"
#include "MyGame/MyGame_EnemyCharacter.h"
#include "MyGame/MyGame_EnemySpawner.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Components/AudioComponent.h"

AMyGame_WarriorCharacter::AMyGame_WarriorCharacter()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// TODO: Initialize hitboxes for collision
	Attack1Hitbox = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Attack 1 Hitbox"));
	Attack1Hitbox->SetupAttachment(GetRootComponent());
	Attack1Hitbox->SetCollisionProfileName(TEXT("NoCollision")); // Default to no collision, set to OverlapAllDynamic when active
	Attack1Hitbox->SetVisibility(false); // Make invisible on start

	Attack2Hitbox = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Attack 2 Hitbox"));
	Attack2Hitbox->SetupAttachment(GetRootComponent());
	Attack2Hitbox->SetCollisionProfileName(TEXT("NoCollision")); // Default to no collision, set to OverlapAllDynamic when active
	Attack2Hitbox->SetVisibility(false); // Make invisible on start

	Attack3Hitbox = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Attack 3 Hitbox"));
	Attack3Hitbox->SetupAttachment(GetRootComponent());
	Attack3Hitbox->SetCollisionProfileName(TEXT("NoCollision")); // Default to no collision, set to OverlapAllDynamic when active
	Attack3Hitbox->SetVisibility(false); // Make invisible on start

}

void AMyGame_WarriorCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Set up collision callback
	Attack1Hitbox->OnComponentBeginOverlap.AddDynamic(this, &AMyGame_WarriorCharacter::OnPrimitiveComponentBeginOverlapCallback);
	Attack2Hitbox->OnComponentBeginOverlap.AddDynamic(this, &AMyGame_WarriorCharacter::OnPrimitiveComponentBeginOverlapCallback);
	Attack3Hitbox->OnComponentBeginOverlap.AddDynamic(this, &AMyGame_WarriorCharacter::OnPrimitiveComponentBeginOverlapCallback);
}

void AMyGame_WarriorCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Keep cooldown updating here for shield instead
	// This is ugly but OH WELL
	if (bIsShielding) {
		AttackTimer = 0.2f;
		ChangeCooldown(GetWorld()->GetDeltaSeconds()); // Reset cooldown essentially

		// Update Cooldown in PlayerState
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->PlayerSetCooldown(GetCharacterID(), GetWorld()->GetDeltaSeconds());
		}
	}
	}
	

void AMyGame_WarriorCharacter::Attack1Callback(const FInputActionValue& Value)
{
	Super::Attack1Callback(Value);
	UE_LOG(LogTemp, Display, TEXT("Warrior Attack 1?"));

	if (GetCooldown() == 0.f) {
		UE_LOG(LogTemp, Display, TEXT("Warrior Attack 1 fired!"));
		// Enable attack hitbox and visibility
		Attack1Hitbox->SetCollisionProfileName(TEXT("OverlapAllDynamic")); // Default to no collision, set to OverlapAllDynamic when active
		Attack1Hitbox->SetVisibility(true); // Make invisible on start

		// Play attack sound
		if (Attack1Sound != nullptr) {
			AudioComponent->SetSound(Attack1Sound);
			AudioComponent->Play();
		}

		// Set current attack and cooldown
		CurrentAttack = 1;
		AttackTimer = 0.2f;
		ChangeCooldown(0.35f);

		// Update Cooldown in PlayerState
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->PlayerSetCooldown(GetCharacterID(), 0.35f);
		}
	}
	
}

void AMyGame_WarriorCharacter::Attack2Callback(const FInputActionValue& Value)
{
	Super::Attack2Callback(Value);
	UE_LOG(LogTemp, Display, TEXT("Warrior Attack 2?"));

	if (GetCooldown() == 0.f) {
		UE_LOG(LogTemp, Display, TEXT("Warrior Attack 2 fired!"));
		// Enable attack hitbox and visibility
		Attack2Hitbox->SetCollisionProfileName(TEXT("OverlapAllDynamic")); // Default to no collision, set to OverlapAllDynamic when active
		Attack2Hitbox->SetVisibility(true); // Make invisible on start

		// Play attack sound
		if (Attack2Sound != nullptr) {
			AudioComponent->SetSound(Attack2Sound);
			AudioComponent->Play();
		}

		// Set current attack and cooldown
		CurrentAttack = 2;
		AttackTimer = 0.15f;
		ChangeCooldown(0.4f);

		// Update Cooldown in PlayerState
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->PlayerSetCooldown(GetCharacterID(), 0.4f);
		}
	}
}

void AMyGame_WarriorCharacter::Attack3OngoingCallback(const FInputActionValue& Value)
{
	Super::Attack3Callback(Value);
	/*
	UE_LOG(LogTemp, Display, TEXT("Warrior Defend?"));

	if (GetCooldown() == 0.f or CurrentAttack == 3) {
		if (CurrentAttack == 0) {
			UE_LOG(LogTemp, Display, TEXT("Warrior Defend ongoing!"));
			// Enable attack hitbox and visibility
			Attack3Hitbox->SetCollisionProfileName(TEXT("BlockNonWalls")); // Default to no collision, set to OverlapAllDynamic when active
			Attack3Hitbox->SetVisibility(true); // Make invisible on start

			// Play attack sound
			if (Attack3Sound != nullptr) {
				AudioComponent->SetSound(Attack3Sound);
				AudioComponent->Play();
			}

			// Set current attack and cooldown
			CurrentAttack = 3;
		}
		
		AttackTimer = 0.2f;
		ChangeCooldown(GetWorld()->GetDeltaSeconds()); // Reset cooldown essentially

		// Update Cooldown in PlayerState
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->PlayerSetCooldown(GetCharacterID(), GetWorld()->GetDeltaSeconds());
		}
	}
	*/
	
}

void AMyGame_WarriorCharacter::Attack3Callback(const FInputActionValue& Value) // Fires on Triggered
{
	Super::Attack3Callback(Value);
	UE_LOG(LogTemp, Display, TEXT("Warrior Defend?"));

	// If not currently shielding, toggle on
	if (not bIsShielding) {
		if (GetCooldown() == 0.f or CurrentAttack == 3) {
			if (CurrentAttack == 0) {
				UE_LOG(LogTemp, Display, TEXT("Warrior Defend ongoing!"));
				bIsShielding = true;
				// Enable attack hitbox and visibility
				Attack3Hitbox->SetCollisionProfileName(TEXT("BlockNonWalls")); // Default to no collision, set to OverlapAllDynamic when active
				Attack3Hitbox->SetVisibility(true); // Make invisible on start

				// Play attack sound
				if (Attack3Sound != nullptr) {
					AudioComponent->SetSound(Attack3Sound);
					AudioComponent->Play();
				}

				// Set current attack and cooldown
				CurrentAttack = 3;
			}

			AttackTimer = 0.2f;
			ChangeCooldown(GetWorld()->GetDeltaSeconds()); // Reset cooldown essentially

			// Update Cooldown in PlayerState
			if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
				GameMode->PlayerSetCooldown(GetCharacterID(), GetWorld()->GetDeltaSeconds());
			}
		}
	}
	
	else {
		UE_LOG(LogTemp, Display, TEXT("Warrior Defend finished!"));
		bIsShielding = false;
		// Enable attack hitbox and visibility
		Attack3Hitbox->SetCollisionProfileName(TEXT("NoCollision")); // Default to no collision, set to OverlapAllDynamic when active
		Attack3Hitbox->SetVisibility(false); // Make invisible on start

		// Play attack sound
		AudioComponent->Stop();

		// Set current attack and cooldown
		AttackTimer = 0.2f;
		ChangeCooldown(0.5f);

		// Update Cooldown in PlayerState
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->PlayerSetCooldown(GetCharacterID(), 0.5f);
		}
	}
	
}

void AMyGame_WarriorCharacter::ResetAttack(int32 AttackValue)
{
	Super::ResetAttack(AttackValue);
	UE_LOG(LogTemp, Display, TEXT("Resetting Attack!"));
	switch (AttackValue) {
	case 1:
		Attack1Hitbox->SetCollisionProfileName(TEXT("NoCollision"));
		Attack1Hitbox->SetVisibility(false); 
		break;
	case 2:
		Attack2Hitbox->SetCollisionProfileName(TEXT("NoCollision"));
		Attack2Hitbox->SetVisibility(false);
		break;
	default:
		break; // TODO: Figure out what to do with Case 3
	}
}

void AMyGame_WarriorCharacter::OnPrimitiveComponentBeginOverlapCallback(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// TODO: Check that enemy 
	// If other actor is enemy
	if (AMyGame_EnemyCharacter* Enemy = Cast<AMyGame_EnemyCharacter>(OtherActor)) {
		// Make sure we're hitting the enemy and not their hitboxes
		if (OtherComp->GetName() == TEXT("CollisionCylinder")) {
			// Apply damage based on hitbox type
			if (OverlappedComponent->GetName() == TEXT("Attack 1 Hitbox")) {
				UE_LOG(LogTemp, Display, TEXT("Enemy colliding with Attack 1 Hitbox!"));
				Enemy->ChangeDamage(-3);
				Enemy->FindComponentByClass<UCharacterMovementComponent>()->AddImpulse(GetActorForwardVector() * FVector(300.0f, 300.0f, 0.0f) + FVector(0.0f, 0.0f, 150.0f), true);
			}
			if (OverlappedComponent->GetName() == TEXT("Attack 2 Hitbox")) {
				UE_LOG(LogTemp, Display, TEXT("Enemy colliding with Attack 2 Hitbox!"));
				Enemy->ChangeDamage(-5);
				Enemy->FindComponentByClass<UCharacterMovementComponent>()->AddImpulse(GetActorForwardVector() * FVector(450.0f, 450.0f, 0.0f) + FVector(0.0f, 0.0f, 120.0f), true);
			}
			if (OverlappedComponent->GetName() == TEXT("Attack 3 Hitbox")) {
				UE_LOG(LogTemp, Display, TEXT("Enemy colliding with Defend Hitbox!"));
				Enemy->FindComponentByClass<UCharacterMovementComponent>()->AddImpulse(GetActorForwardVector() * FVector(600.0f, 600.0f, 0.0f) + FVector(0.0f, 0.0f, 150.0f), true);
			}
		}
		
	}

	// Alternatively, check for EnemySpawner
	// This is dumb, I should have made this more modular
	if (AMyGame_EnemySpawner* EnemySpawner = Cast<AMyGame_EnemySpawner>(OtherActor)) {

		// Apply damage based on hitbox type
		if (OverlappedComponent->GetName() == TEXT("Attack 1 Hitbox")) {
			UE_LOG(LogTemp, Display, TEXT("Enemy Spawner colliding with Attack 1 Hitbox!"));
			EnemySpawner->ChangeHealth(-3);
		}
		if (OverlappedComponent->GetName() == TEXT("Attack 2 Hitbox")) {
			UE_LOG(LogTemp, Display, TEXT("Enemy Spawner colliding with Attack 2 Hitbox!"));
			EnemySpawner->ChangeHealth(-5);
		}
		if (OverlappedComponent->GetName() == TEXT("Attack 3 Hitbox")) {
			UE_LOG(LogTemp, Display, TEXT("Enemy Spawner colliding with Defend Hitbox!"));
		}

	}
}
