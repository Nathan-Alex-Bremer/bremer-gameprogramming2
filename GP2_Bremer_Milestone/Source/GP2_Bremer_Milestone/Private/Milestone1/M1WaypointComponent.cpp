// Fill out your copyright notice in the Description page of Project Settings.


#include "Milestone1/M1WaypointComponent.h"
#include "Shared/TankGameBPLib.h"

// Sets default values for this component's properties
UM1WaypointComponent::UM1WaypointComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UM1WaypointComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* OwningActor = GetOwner();
	WaypointCount = Waypoints.Num();

	// If we have at least one point, set initial position
	if (WaypointCount > 0) {
		
		OwningActor->SetActorLocation(Waypoints[0]);
	}

	// If we have at least two points, set second point as initial destination
	if (WaypointCount > 1) {
		CurrentWaypoint = 1;
		Destination = Waypoints[1];
	}
	else {
		Destination = OwningActor->GetActorLocation();
		// TODO: Print error
	}
	
}


// Called every frame
void UM1WaypointComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AActor* OwningActor = GetOwner();
	FVector CurrentLocation = OwningActor->GetActorLocation();

	if (FVector::Dist(CurrentLocation, Destination) < 0.5f) {
		// Set up next destination waypoint
		if (CurrentWaypoint == (WaypointCount - 1)) {
			CurrentWaypoint = 0;
		}
		else {
			CurrentWaypoint++;
		}

		Destination = Waypoints[CurrentWaypoint];
		UE_LOG(LogTemp, Display, TEXT("Destination reached, next destination: %s"), *Destination.ToString());
	}

	OwningActor->SetActorLocation(UTankGameBPLib::MoveTowards(CurrentLocation, Destination, (MoveSpeed * DeltaTime)));
}

