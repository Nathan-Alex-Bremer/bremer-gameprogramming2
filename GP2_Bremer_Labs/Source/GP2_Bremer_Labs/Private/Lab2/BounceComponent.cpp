// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab2/BounceComponent.h"

// Sets default values for this component's properties
UBounceComponent::UBounceComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UBounceComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* OwningActor = GetOwner();
	OwningActor->SetActorLocation(Position1);

	Position2 = Position1 + FVector(0.f, 0.f, BounceDistance);

	Destination = Position2;
	
}


// Called every frame
void UBounceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Change BounceDistance if it's changed in the editor?
	Position2 = Position1 + FVector(0.f, 0.f, BounceDistance);

	AActor* OwningActor = GetOwner();
	FVector CurrentPosition = OwningActor->GetActorLocation();

	// Get distance between current and target position, if it's below 5 then move on
	FVector Difference = (CurrentPosition - Destination);
	if (FMath::Abs(Difference.Z) <= 5.f) {
		if (Destination == Position2) {
			Destination = Position1;
		}
		else {
			Destination = Position2;
		}
	}

	FVector NewDirection = (Destination - CurrentPosition).GetSafeNormal();
	FVector NewPosition = CurrentPosition + (NewDirection * MoveSpeed * DeltaTime);

	OwningActor->SetActorLocation(NewPosition);
}

