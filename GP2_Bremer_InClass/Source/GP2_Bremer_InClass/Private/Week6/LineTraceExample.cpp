// Fill out your copyright notice in the Description page of Project Settings.


#include "Week6/LineTraceExample.h"

// Sets default values
ALineTraceExample::ALineTraceExample()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StartPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Start Point"));
	SetRootComponent(StartPoint);
	EndPoint = CreateDefaultSubobject<USceneComponent>(TEXT("End Point"));
	EndPoint->SetupAttachment(StartPoint);
}

// Called when the game starts or when spawned
void ALineTraceExample::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALineTraceExample::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// LineTrace between our two points
	FHitResult Hit;
	FCollisionQueryParams Params;
	//Params.AddIgnoredActor();

	GetWorld()->LineTraceSingleByChannel(
		Hit, 
		StartPoint->GetComponentLocation(), 
		EndPoint->GetComponentLocation(), 
		ECC_GameTraceChannel2,
		Params);

	if (AActor* HitActor = Hit.GetActor()) {
		UE_LOG(LogTemp, Display, TEXT("Hit actor: %s"), *HitActor->GetName());
	}

	// Draw debug line between points!
	DrawDebugLine(GetWorld(), StartPoint->GetComponentLocation(), EndPoint->GetComponentLocation(), FColor::Red);
}

