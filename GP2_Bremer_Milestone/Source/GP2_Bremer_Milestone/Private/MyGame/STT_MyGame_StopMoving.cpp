// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STT_MyGame_StopMoving.h"
#include "AIController.h"

EStateTreeRunStatus USTT_MyGame_StopMoving::Tick(FStateTreeExecutionContext& Context, const float DeltaTime)
{
	if (APawn* ActorAsPawn = Cast<APawn>(ThisActor)) {
		if (AAIController* AIController = Cast<AAIController>(ActorAsPawn->GetController())) {
			// Then move and let the state tree know we're still going
			AIController->StopMovement();

			return EStateTreeRunStatus::Running;
		}
	}

	// Something went wrong if we reach this point!
	return EStateTreeRunStatus::Failed;
}
