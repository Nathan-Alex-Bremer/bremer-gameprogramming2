// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab2/WaypointComponent.h"
#include "LabsBPLib.h"

// Sets default values for this component's properties
UWaypointComponent::UWaypointComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UWaypointComponent::BeginPlay()
{
	Super::BeginPlay();

	// Initialize points
	Waypoints.Add(FVector(100.f, 200.f, 100.f));
	WaypointCount += 1;

	Waypoints.Add(FVector(200.f, 500.f, 600.f));
	WaypointCount += 1;

	Waypoints.Add(FVector(300.f, -300.f, 300.f));
	WaypointCount += 1;

	// Set current position to next waypoint
	AActor* OwningActor = GetOwner();
	
	if (WaypointCount > 0) {
		OwningActor->SetActorLocation(Waypoints[0]);
	}

	if (WaypointCount > 1) {
		Destination = Waypoints[1];
		CurrentWaypoint = 1;
	}
	else {
		Destination = OwningActor->GetActorLocation();
	}
	
}


// Called every frame
void UWaypointComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AActor* OwningActor = GetOwner();
	FVector CurrentLocation = OwningActor->GetActorLocation();

	if (FVector::Dist(CurrentLocation, Destination) < 5.f) {
		// Update CurrentWaypoint to proper next target
		if (CurrentWaypoint == (WaypointCount - 1)) {
			CurrentWaypoint = 0;
		}
		else {
			CurrentWaypoint += 1;
		}

		// Update destination to next (now current) target waypoint
		Destination = Waypoints[CurrentWaypoint];
	}

	OwningActor->SetActorLocation(ULabsBPLib::MoveTowards(CurrentLocation, Destination, (MoveSpeed * DeltaTime)));
	// ...
}

