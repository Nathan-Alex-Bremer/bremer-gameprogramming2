// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab10/STT_MoveToLocation.h"
#include "AIController.h"

EStateTreeRunStatus USTT_MoveToLocation::Tick(FStateTreeExecutionContext& Context, const float DeltaTime)
{
	// If we're at our destination, we're done!
	if (FVector::Distance(ThisActor->GetActorLocation(), TargetLocation) < 100.f) {
		return EStateTreeRunStatus::Succeeded;
	}

	else {
		// Cast Actor to Pawn so we can get its AI Controller
		if (APawn* ActorAsPawn = Cast<APawn>(ThisActor)) {
			if (AAIController* AIController = Cast<AAIController>(ActorAsPawn->GetController())) {
				// Then move and let the state tree know we're still going
				AIController->MoveToLocation(TargetLocation);

				return EStateTreeRunStatus::Running;
			}
		}
	}

	// Something went wrong if we reach this point!
	return EStateTreeRunStatus::Failed;
}
