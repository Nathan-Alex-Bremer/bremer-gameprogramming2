// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_WinTriggerBox.h"
#include "MyGame/MyGame_PlayerCharacter.h"
#include "MyGame/MyGame_GameModeBase.h"

// Sets default values
AMyGame_WinTriggerBox::AMyGame_WinTriggerBox()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);
	StaticMesh->SetCollisionProfileName(TEXT("Trigger"));

}

// Called when the game starts or when spawned
void AMyGame_WinTriggerBox::BeginPlay()
{
	Super::BeginPlay();

	// Subscribing callback functions to collision event delegates
	OnActorBeginOverlap.AddDynamic(this, &AMyGame_WinTriggerBox::OnActorBeginOverlapCallback);
	OnActorEndOverlap.AddDynamic(this, &AMyGame_WinTriggerBox::OnActorEndOverlapCallback);
	
}

// Called every frame
void AMyGame_WinTriggerBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyGame_WinTriggerBox::OnActorBeginOverlapCallback(AActor* OverlappedActor, AActor* OtherActor)
{
	if (AMyGame_PlayerCharacter* Player = Cast<AMyGame_PlayerCharacter>(OtherActor)) {
		CurrentOverlappingPlayers += 1;
		UE_LOG(LogTemp, Display, TEXT("Player has entered win box, num players in box is now: %d"), CurrentOverlappingPlayers);
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->CheckWin(CurrentOverlappingPlayers);
		}
	}
}

void AMyGame_WinTriggerBox::OnActorEndOverlapCallback(AActor* OverlappedActor, AActor* OtherActor)
{
	if (AMyGame_PlayerCharacter* Player = Cast<AMyGame_PlayerCharacter>(OtherActor)) {
		CurrentOverlappingPlayers -= 1;
		UE_LOG(LogTemp, Display, TEXT("Player has exited win box, num players in box is now: %d"), CurrentOverlappingPlayers);
	}
}

