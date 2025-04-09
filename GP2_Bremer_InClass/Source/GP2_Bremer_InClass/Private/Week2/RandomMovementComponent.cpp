// Fill out your copyright notice in the Description page of Project Settings.


#include "Week2/RandomMovementComponent.h"
#include "Shared/ExampleBlueprintFunctionLibrary.h"

// Sets default values for this component's properties
URandomMovementComponent::URandomMovementComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void URandomMovementComponent::BeginPlay()
{
	Super::BeginPlay();

	// Get a random direction
	RandomDirection = UExampleBlueprintFunctionLibrary::GetRandomUnitVector();
}


// Called every frame
void URandomMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Get the Actor that owns this component
	AActor* OwningActor = GetOwner();

	// Get current location of Actor
	FVector CurrentLocation = OwningActor->GetActorLocation();

	// Calculate new location
	FVector NewLocation = CurrentLocation + (RandomDirection * MoveSpeed * DeltaTime);

	// Set owning Actor's new location
	OwningActor->SetActorLocation(NewLocation);
}

