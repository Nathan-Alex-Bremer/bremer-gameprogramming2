// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab3/Lab03Actor.h"
#include "Lab3/Lab03SceneComponent.h"

// Sets default values
ALab03Actor::ALab03Actor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("My Static Mesh"));

	LabComponent = CreateDefaultSubobject<ULab03SceneComponent>(TEXT("My Lab 03 Component"));
	SetRootComponent(LabComponent);

	StaticMesh->SetupAttachment(GetRootComponent());
}

// Called when the game starts or when spawned
void ALab03Actor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALab03Actor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

