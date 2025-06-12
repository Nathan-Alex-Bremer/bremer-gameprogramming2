// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STT_MyGame_RotateTowardPoint.h"
#include "AIController.h"

EStateTreeRunStatus USTT_MyGame_RotateTowardPoint::Tick(FStateTreeExecutionContext& Context, const float DeltaTime)
{

	// Cast Actor to Pawn so we can get its AI Controller
	if (APawn* ActorAsPawn = Cast<APawn>(ThisActor)) {
		if (AAIController* AIController = Cast<AAIController>(ActorAsPawn->GetController())) {
			// Then rotate toward the target
			// TODO: Does this even work???
			FVector VectorToTarget = (TargetLocation - ThisActor->GetActorLocation()).GetSafeNormal2D();
			ActorAsPawn->SetActorRotation(VectorToTarget.Rotation());

			return EStateTreeRunStatus::Succeeded;
		}
	}

	// Something went wrong if we reach this point!
	return EStateTreeRunStatus::Failed;
}
