// Fill out your copyright notice in the Description page of Project Settings.


#include "Week6/ComplexCollisionExample.h"

// Sets default values
AComplexCollisionExample::AComplexCollisionExample()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);
	StaticMesh->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	// StaticMesh->SetCollisionProfileName(CollisionProfile.Name, true); // Alternate, if we want to switch at runtime or do other stuff
}

// Called when the game starts or when spawned
void AComplexCollisionExample::BeginPlay()
{
	Super::BeginPlay();

	// Subscribing callback functions to collision event delegates
	OnActorBeginOverlap.AddDynamic(this, &AComplexCollisionExample::OnActorBeginOverlapCallback);
	
	StaticMesh->OnComponentBeginOverlap.AddDynamic(this, &AComplexCollisionExample::OnPrimitiveComponentBeginOverlapCallback);
}

// Called every frame
void AComplexCollisionExample::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AComplexCollisionExample::OnActorBeginOverlapCallback(AActor* OverlappedActor, AActor* OtherActor)
{
	UE_LOG(LogTemp, Display, TEXT("Actor %s overlapped %s"), *OverlappedActor->GetName(), *OtherActor->GetName());
}

void AComplexCollisionExample::OnPrimitiveComponentBeginOverlapCallback(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Display, TEXT("Component %s overlapped %s"), *OverlappedComponent->GetName(), *OtherComp->GetName());
}

