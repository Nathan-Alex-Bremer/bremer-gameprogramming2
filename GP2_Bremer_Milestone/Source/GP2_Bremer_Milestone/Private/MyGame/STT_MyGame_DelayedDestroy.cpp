// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STT_MyGame_DelayedDestroy.h"
#include "MyGame/MyGame_EnemyCharacter.h"

EStateTreeRunStatus USTT_MyGame_DelayedDestroy::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	// Cast to EnemyCharacter
	if (AMyGame_EnemyCharacter* EnemyCharacter = Cast<AMyGame_EnemyCharacter>(ThisActor)) {
		UE_LOG(LogTemp, Display, TEXT("Delayed Destroy status running!"));
		EnemyCharacter->DelayedDestroy();
		return EStateTreeRunStatus::Succeeded; // This is all we need to do
	}

	// If somehow the cast failed, return failure
	return EStateTreeRunStatus::Failed;
}
