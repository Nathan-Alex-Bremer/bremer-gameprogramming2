// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab10/STT_FindNextLocation.h"
#include "StateTreeExecutionContext.h"
#include "NavigationSystem.h"

EStateTreeRunStatus USTT_FindNextLocation::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	FVector ActorLocation = ThisActor->GetActorLocation();

	// Grab current navigation system
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());

	if (NavSys && NavSys->GetRandomReachablePointInRadius(ActorLocation, WanderRadius, NewRandomLocation)) {
		UE_LOG(LogTemp, Log, TEXT("Random Reachable Point: %s"), *NewRandomLocation.Location.ToString());
		return EStateTreeRunStatus::Succeeded;
	}
	else {
		UE_LOG(LogTemp, Warning, TEXT("Failed to find a reachable point."));
		return EStateTreeRunStatus::Failed;
	}

}
