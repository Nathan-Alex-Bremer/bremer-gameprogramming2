// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_PR_Wall.h"

AMyGame_PR_Wall::AMyGame_PR_Wall()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);
	StaticMesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}

void AMyGame_PR_Wall::BeginPlay()
{
	Super::BeginPlay();
}

void AMyGame_PR_Wall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMyGame_PR_Wall::OnInputThresholdReached()
{
	// When input threshold is reached, make Static Mesh invisible and uninteractible
	StaticMesh->SetCollisionProfileName(TEXT("NoCollision"));
	StaticMesh->SetVisibility(false);
}
