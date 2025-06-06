// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_MageCharacter.h"
#include "MyGame/MyGame_GameModeBase.h"
#include "MyGame/MyGame_MageProjectile1.h"
#include "MyGame/MyGame_MageProjectile2.h"
#include "MyGame/MyGame_MageProjectileHeal.h"
#include "Components/AudioComponent.h"

AMyGame_MageCharacter::AMyGame_MageCharacter()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpellPosition = CreateDefaultSubobject<USceneComponent>(TEXT("Spellcasting Position"));
	SpellPosition->SetupAttachment(GetRootComponent()); // TODO: Maybe handle this better??? Maybe move along with the skeletal mesh somehow
}

void AMyGame_MageCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AMyGame_MageCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMyGame_MageCharacter::Attack1Callback(const FInputActionValue& Value)
{
	Super::Attack1Callback(Value);
	UE_LOG(LogTemp, Display, TEXT("Mage Attack 1?"));

	if (GetCooldown() == 0.f) {
		UE_LOG(LogTemp, Display, TEXT("Mage Attack 1 fired!"));
		// Spawn projectile
		FVector SpellLocation = SpellPosition->GetComponentLocation();
		FRotator SpellRotation = SpellPosition->GetComponentRotation();

		AMyGame_MageProjectile1* Attack1Projectile = GetWorld()->SpawnActor<AMyGame_MageProjectile1>(Attack1ProjectileClass, SpellLocation, SpellRotation);
		if (Attack1Projectile) {
			FVector LaunchDirection = SpellRotation.Vector();
			LaunchDirection.Z = 0.f;
			LaunchDirection = LaunchDirection.GetSafeNormal();
			Attack1Projectile->FireInDirection(LaunchDirection);
		}

		// Play attack sound
		if (Attack1Sound != nullptr) {
			AudioComponent->SetSound(Attack1Sound);
			AudioComponent->Play();
		}

		// Set current attack and cooldown
		CurrentAttack = 1;
		AttackTimer = 0.1f;
		ChangeCooldown(0.4f);

		// Update Cooldown in PlayerState
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->PlayerSetCooldown(GetCharacterID(), 0.4f);
		}
	}
}

void AMyGame_MageCharacter::Attack2Callback(const FInputActionValue& Value)
{
	Super::Attack2Callback(Value);
	UE_LOG(LogTemp, Display, TEXT("Mage Attack 2?"));

	if (GetCooldown() == 0.f) {
		UE_LOG(LogTemp, Display, TEXT("Mage Attack 2 fired!"));
		// Spawn projectile
		FVector SpellLocation = SpellPosition->GetComponentLocation();
		FRotator SpellRotation = SpellPosition->GetComponentRotation();

		AMyGame_MageProjectile2* Attack2Projectile = GetWorld()->SpawnActor<AMyGame_MageProjectile2>(Attack2ProjectileClass, SpellLocation, SpellRotation);
		if (Attack2Projectile) {
			FVector LaunchDirection = SpellRotation.Vector();
			LaunchDirection.Z = 0.f;
			LaunchDirection = LaunchDirection.GetSafeNormal();
			Attack2Projectile->FireInDirection(LaunchDirection);
		}

		// Play attack sound
		if (Attack1Sound != nullptr) {
			AudioComponent->SetSound(Attack2Sound);
			AudioComponent->Play();
		}

		// Set current attack and cooldown
		CurrentAttack = 1;
		AttackTimer = 0.1f;
		ChangeCooldown(0.75f);

		// Update Cooldown in PlayerState
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->PlayerSetCooldown(GetCharacterID(), 0.75f);
		}
	}
}

void AMyGame_MageCharacter::Attack3Callback(const FInputActionValue& Value)
{
	Super::Attack3Callback(Value);
	UE_LOG(LogTemp, Display, TEXT("Mage Attack 3?"));

	if (GetCooldown() == 0.f) {
		UE_LOG(LogTemp, Display, TEXT("Mage Attack 3 fired!"));
		// Spawn projectile
		FVector SpellLocation = SpellPosition->GetComponentLocation();
		FRotator SpellRotation = SpellPosition->GetComponentRotation();

		AMyGame_MageProjectileHeal* AttackHealProjectile = GetWorld()->SpawnActor<AMyGame_MageProjectileHeal>(Attack3ProjectileClass, SpellLocation, SpellRotation);
		if (AttackHealProjectile) {
			FVector LaunchDirection = SpellRotation.Vector();
			LaunchDirection.Z = 0.f;
			LaunchDirection = LaunchDirection.GetSafeNormal();
			AttackHealProjectile->FireInDirection(LaunchDirection);
		}

		// Play attack sound
		if (Attack1Sound != nullptr) {
			AudioComponent->SetSound(Attack1Sound);
			AudioComponent->Play();
		}

		// Set current attack and cooldown
		CurrentAttack = 1;
		AttackTimer = 0.1f;
		ChangeCooldown(1.0f);

		// Update Cooldown in PlayerState
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->PlayerSetCooldown(GetCharacterID(), 1.0f);
		}
	}
}

void AMyGame_MageCharacter::ResetAttack(int32 AttackValue)
{
	Super::ResetAttack(AttackValue);
}
