// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_EnemyCharacter.h"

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
	
}

// Called every frame
void AMyGame_EnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMyGame_EnemyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

