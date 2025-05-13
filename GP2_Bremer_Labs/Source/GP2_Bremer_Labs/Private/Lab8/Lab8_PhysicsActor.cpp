// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab8/Lab8_PhysicsActor.h"

// Sets default values
ALab8_PhysicsActor::ALab8_PhysicsActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);

}

// Called when the game starts or when spawned
void ALab8_PhysicsActor::BeginPlay()
{
	Super::BeginPlay();

	CurrentMoveDelay = MoveDelay;
	
}

// Called every frame
void ALab8_PhysicsActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Make the object move in a given direction on a delay via a force
	CurrentMoveDelay -= DeltaTime;

	StaticMesh->AddForce(MoveDirection * MovePower, NAME_None, true);

	/*
	if (CurrentMoveDelay <= 0.f) {
		StaticMesh->AddForce(MoveDirection * MovePower, NAME_None, true);

		CurrentMoveDelay = MoveDelay;
	}
	*/
	

}

