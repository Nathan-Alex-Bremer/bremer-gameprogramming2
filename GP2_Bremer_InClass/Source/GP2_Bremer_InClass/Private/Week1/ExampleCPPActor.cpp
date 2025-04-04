// Fill out your copyright notice in the Description page of Project Settings.


#include "Week1/ExampleCPPActor.h"

// Sets default values
AExampleCPPActor::AExampleCPPActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AExampleCPPActor::BeginPlay()
{
	Super::BeginPlay();
	// Update the Actor's Location when the game starts
	// Define position
	FVector NewLocation = FVector(500.f, 200.f, 200.f); // Initialize vector - no "new" keyword, because we're working in Unreal-flavored C++ which handles most of the memory stuff!
	// Set Actor's location
	SetActorLocation(NewLocation);
	
}

// Called every frame
void AExampleCPPActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// If we haven't passed 1000 on the x-axis...
	if (GetActorLocation().X < 1000.f) // Capital X, Y, and Z! 
	{
		// Move the Actor every frame
		FVector Offset = FVector(MoveSpeed * DeltaTime, 0.f, 0.f); // Calculate offset
		AddActorLocalOffset(Offset); // Add offset to Actor
	}
	
}

void AExampleCPPActor::DoThing() 
{
	UE_LOG(LogTemp, Display, TEXT("Do a thing!")); // Macro to write to log - first which log to print to, how to display it (reg/warn/error), and text to write
}

int32 AExampleCPPActor::ReturnThing(int32 A, int32 B)
{
	return A + B;
}

