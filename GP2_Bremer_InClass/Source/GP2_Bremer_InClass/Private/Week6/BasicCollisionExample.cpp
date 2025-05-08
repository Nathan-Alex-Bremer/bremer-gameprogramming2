// Fill out your copyright notice in the Description page of Project Settings.


#include "Week6/BasicCollisionExample.h"

// Sets default values
ABasicCollisionExample::ABasicCollisionExample()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);
	StaticMesh->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	// StaticMesh->SetCollisionProfileName(CollisionProfile.Name, true); // Alternate, if we want to switch at runtime or do other stuff
}

// Called when the game starts or when spawned
void ABasicCollisionExample::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABasicCollisionExample::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Detect all overlapping actors with our Static Mesh
	// Good for basic stuff but for more involved checks this is not enough
	TArray<AActor*> OverlapActors;
	StaticMesh->GetOverlappingActors(OverlapActors);

	// If any Actors overlap with our Static Mesh, print names
	if (OverlapActors.Num() > 0) {
		for (AActor* Overlap : OverlapActors) {
			UE_LOG(LogTemp, Display, TEXT("Overlapping: %s"), *Overlap->GetName());
		}
	}
}

