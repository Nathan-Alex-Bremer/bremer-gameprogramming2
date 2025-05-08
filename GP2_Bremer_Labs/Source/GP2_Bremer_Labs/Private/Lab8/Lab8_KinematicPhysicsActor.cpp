// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab8/Lab8_KinematicPhysicsActor.h"

// Sets default values
ALab8_KinematicPhysicsActor::ALab8_KinematicPhysicsActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));

	SetRootComponent(StaticMesh);

}

// Called when the game starts or when spawned
void ALab8_KinematicPhysicsActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALab8_KinematicPhysicsActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Just moves object in direction MoveDirection

	FVector NewMovement = (MoveDirection * MoveSpeed * DeltaTime);

	AddActorWorldOffset(NewMovement, true);

}

