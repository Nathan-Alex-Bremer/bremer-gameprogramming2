// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_PuzzleRecipientBase.h"

// Sets default values
AMyGame_PuzzleRecipientBase::AMyGame_PuzzleRecipientBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyGame_PuzzleRecipientBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMyGame_PuzzleRecipientBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyGame_PuzzleRecipientBase::UpdateInputs(int32 InputChange)
{
	CurrentInputs += InputChange;

	if (CurrentInputs >= InputThreshold) {
		OnInputThresholdReached();
	}
}

void AMyGame_PuzzleRecipientBase::OnInputThresholdReached()
{
	UE_LOG(LogTemp, Display, TEXT("Input Threshold reached!"));
}

