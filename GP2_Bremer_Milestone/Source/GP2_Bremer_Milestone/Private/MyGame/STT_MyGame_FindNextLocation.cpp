// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STT_MyGame_FindNextLocation.h"
#include "StateTreeExecutionContext.h"
#include "NavigationSystem.h"

EStateTreeRunStatus USTT_MyGame_FindNextLocation::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	FVector ActorLocation = ThisActor->GetActorLocation();

	// Grab current navigation system
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());

	FNavLocation Output;
	if (NavSys && NavSys->GetRandomReachablePointInRadius(ActorLocation, WanderRadius, Output)) {
		UE_LOG(LogTemp, Log, TEXT("Random Reachable Point: %s"), *Output.Location.ToString());
		NewRandomLocation = Output.Location;
		return EStateTreeRunStatus::Running;
	}
	else {
		UE_LOG(LogTemp, Warning, TEXT("Failed to find a reachable point."));
		return EStateTreeRunStatus::Failed;
	}
}
