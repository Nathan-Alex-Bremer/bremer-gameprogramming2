// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_PuzzleTrigger.h"
#include "MyGame/MyGame_PlayerCharacter.h"
#include "MyGame/MyGame_GameModeBase.h"
#include "MyGame/MyGame_PuzzleRecipientBase.h"

// Sets default values
AMyGame_PuzzleTrigger::AMyGame_PuzzleTrigger()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);
	StaticMesh->SetCollisionProfileName(TEXT("Trigger"));

}

// Called when the game starts or when spawned
void AMyGame_PuzzleTrigger::BeginPlay()
{
	Super::BeginPlay();

	// Subscribing callback functions to collision event delegates
	OnActorBeginOverlap.AddDynamic(this, &AMyGame_PuzzleTrigger::OnActorBeginOverlapCallback);
	OnActorEndOverlap.AddDynamic(this, &AMyGame_PuzzleTrigger::OnActorEndOverlapCallback);

}

// Called every frame
void AMyGame_PuzzleTrigger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyGame_PuzzleTrigger::OnActorBeginOverlapCallback(AActor* OverlappedActor, AActor* OtherActor)
{
	if (AMyGame_PlayerCharacter* Player = Cast<AMyGame_PlayerCharacter>(OtherActor)) {
		
		UE_LOG(LogTemp, Display, TEXT("Player has entered win box, num players in box is now: %d"), CurrentOverlappingPlayers);

		// If no player was in the trigger before, tell recipient the trigger is active
		if (CurrentOverlappingPlayers == 0) {
			if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
				Recipient->UpdateInputs(1);
			}
		}

		CurrentOverlappingPlayers += 1;
	}
}

void AMyGame_PuzzleTrigger::OnActorEndOverlapCallback(AActor* OverlappedActor, AActor* OtherActor)
{
	if (AMyGame_PlayerCharacter* Player = Cast<AMyGame_PlayerCharacter>(OtherActor)) {
		CurrentOverlappingPlayers -= 1;
		UE_LOG(LogTemp, Display, TEXT("Player has exited win box, num players in box is now: %d"), CurrentOverlappingPlayers);

		// If there is no longer a player in the trigger box, tell recipient the trigger is no longer active
		if (CurrentOverlappingPlayers == 0) {
			if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
				Recipient->UpdateInputs(-1);
			}
		}
	}
}
