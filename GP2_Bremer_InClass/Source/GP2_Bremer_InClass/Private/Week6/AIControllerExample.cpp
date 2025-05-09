// Fill out your copyright notice in the Description page of Project Settings.


#include "Week6/AIControllerExample.h"

void AAIControllerExample::BeginPlay()
{
	Super::BeginPlay();

	// Simple move to location behavior to first waypoint
	if (PatrolPoints.Num() == 0) { return; } // Do nothing if no patrol points
	MoveToLocation(PatrolPoints[CurrentPatrolIndex], 10.f);

	// Draw debug spheres at patrol points
	for (size_t i = 0; i < PatrolPoints.Num(); i++) {
		DrawDebugSphere(GetWorld(), PatrolPoints[i], 50.f, 12, FColor::Red, true);
	}
}

void AAIControllerExample::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (PatrolPoints.Num() == 0) { return; } // Do nothing if no patrol points

	// Get controlled pawn
	if (APawn* ControlledPawn = GetPawn()) {
		if (FVector::Dist2D(ControlledPawn->GetActorLocation(), PatrolPoints[CurrentPatrolIndex]) < 100.f) {
			// Increment and loop patrol point
			// I love you modulo!!!
			CurrentPatrolIndex = (CurrentPatrolIndex + 1) % PatrolPoints.Num();
		}
	}

	// Move to the new patrol point
	MoveToLocation(PatrolPoints[CurrentPatrolIndex], 10.f);
}
