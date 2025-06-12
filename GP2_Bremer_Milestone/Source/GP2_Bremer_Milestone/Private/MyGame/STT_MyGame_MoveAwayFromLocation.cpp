// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STT_MyGame_MoveAwayFromLocation.h"
#include "AIController.h"

EStateTreeRunStatus USTT_MyGame_MoveAwayFromLocation::Tick(FStateTreeExecutionContext& Context, const float DeltaTime)
{
	FVector VectorFromTarget = (ThisActor->GetActorLocation() - TargetLocation).GetSafeNormal();
	FVector AwayTargetLocation = ThisActor->GetActorLocation() + (VectorFromTarget * 500.f);
	// If we're at our destination, we're done!
	if (FVector::Distance(ThisActor->GetActorLocation(), TargetLocation) > 500.f) {
		return EStateTreeRunStatus::Succeeded;
	}

	else {
		// Cast Actor to Pawn so we can get its AI Controller
		if (APawn* ActorAsPawn = Cast<APawn>(ThisActor)) {
			if (AAIController* AIController = Cast<AAIController>(ActorAsPawn->GetController())) {
				// Then move and let the state tree know we're still going
				AIController->MoveToLocation(AwayTargetLocation);

				return EStateTreeRunStatus::Running;
			}
		}
	}

	// Something went wrong if we reach this point!
	return EStateTreeRunStatus::Failed;
}
