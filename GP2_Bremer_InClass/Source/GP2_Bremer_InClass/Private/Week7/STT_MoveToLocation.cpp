// Fill out your copyright notice in the Description page of Project Settings.


#include "Week7/STT_MoveToLocation.h"
#include "AIController.h"

EStateTreeRunStatus USTT_MoveToLocation::Tick(FStateTreeExecutionContext& Context, const float DeltaTime)
{
	// If we've arrived at TargetLocation
	if (FVector::Distance(ThisActor->GetActorLocation(), TargetLocation) < 100.f) {
		// Finish Task with a Success!
		return EStateTreeRunStatus::Succeeded;
	}
	else {
		// Cast ThisActor to a Pawn so we can get its Controller
		if (APawn* ActorAsPawn = Cast<APawn>(ThisActor)) {
			if (AAIController* AIController = Cast<AAIController>(ActorAsPawn->GetController())) {
				// Tell the AIController to move our Pawn to the TargetLocation
				AIController->MoveToLocation(TargetLocation);

				// Indicate the Task is still in progress
				return EStateTreeRunStatus::Running;
			}
		}
	}

	// If something went wrong, the Task has failed - we should never reach this! If we do, something has gone very wrong.
	UE_LOG(LogTemp, Warning, TEXT("STT_MoveToLocation should never reach this line! Task failed!"))
	return EStateTreeRunStatus::Failed;
}
