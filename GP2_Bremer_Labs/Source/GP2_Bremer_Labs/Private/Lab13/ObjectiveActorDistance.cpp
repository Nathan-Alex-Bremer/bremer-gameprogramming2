// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab13/ObjectiveActorDistance.h"
#include "Lab13/Components/ObjectiveComponent.h"

// Sets default values
AObjectiveActorDistance::AObjectiveActorDistance()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);

	Objective = CreateDefaultSubobject<UObjectiveComponent>(TEXT("Objective"));
}

// Called when the game starts or when spawned
void AObjectiveActorDistance::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AObjectiveActorDistance::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (GetActorLocation().X > 1000.f) {
		Objective->CompleteObjective();
	}
}

