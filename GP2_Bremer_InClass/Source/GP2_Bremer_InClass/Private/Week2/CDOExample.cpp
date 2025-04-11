// Fill out your copyright notice in the Description page of Project Settings.


#include "Week2/CDOExample.h"
#include "RandomMovementComponent.h"

// Sets default values
ACDOExample::ACDOExample()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create a Static Mesh Component, and store a reference to it in StaticMesh
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("My Static Mesh"));

	// Out StaticMesh is now our root component
	SetRootComponent(StaticMesh);

	// Attach our StaticMesh as a direct child of our pre-existing root component
	// StaticMesh->SetupAttachment(GetRootComponent());

	// No need to set as root component or attach since it's an Actor Component!
	RandomMovement = CreateDefaultSubobject<URandomMovementComponent>(TEXT("My Random Movement"));

}

// Called when the game starts or when spawned
void ACDOExample::BeginPlay()
{
	Super::BeginPlay();

	// Spawn an AActor of type ActorClass at SpawnLocation with no rotation
	FVector SpawnLocation = FVector(200.f, 0.f, 200.f);
	GetWorld()->SpawnActor<AActor>(ActorClass, SpawnLocation, FRotator::ZeroRotator);
	
}

// Called every frame
void ACDOExample::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

