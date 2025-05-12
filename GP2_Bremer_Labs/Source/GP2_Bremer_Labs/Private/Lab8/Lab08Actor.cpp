// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab8/Lab08Actor.h"

// Sets default values
ALab08Actor::ALab08Actor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);
	StaticMesh->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

}

// Called when the game starts or when spawned
void ALab08Actor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALab08Actor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

