// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_WarriorCharacter.h"
#include "MyGame/MyGame_GameModeBase.h"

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
}

void AMyGame_WarriorCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AMyGame_WarriorCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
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

		// Set current attack and cooldown
		CurrentAttack = 1;
		AttackTimer = 0.2f;
		ChangeCooldown(2.f);

		// Update Cooldown in PlayerState
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->PlayerSetCooldown(GetCharacterID(), 2.0f);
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

		// Set current attack and cooldown
		CurrentAttack = 2;
		AttackTimer = 0.15f;
		ChangeCooldown(3.f);

		// Update Cooldown in PlayerState
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->PlayerSetCooldown(GetCharacterID(), 3.0f);
		}
	}
}

void AMyGame_WarriorCharacter::Attack3Callback(const FInputActionValue& Value)
{
	Super::Attack3Callback(Value);
	UE_LOG(LogTemp, Display, TEXT("Warrior Attack 3!"));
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
