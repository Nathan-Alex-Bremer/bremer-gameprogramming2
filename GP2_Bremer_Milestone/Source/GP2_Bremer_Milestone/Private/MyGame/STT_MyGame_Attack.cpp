// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STT_MyGame_Attack.h"
#include "MyGame/MyGame_EnemyCharacter.h"

EStateTreeRunStatus USTT_MyGame_Attack::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	// Cast to EnemyCharacter
	if (AMyGame_EnemyCharacter* EnemyCharacter = Cast<AMyGame_EnemyCharacter>(ThisActor)) {
		EnemyCharacter->Attack();
		return EStateTreeRunStatus::Running; // Implemented so we can have a little delay between attacking and shasing/attacking again
	}

	// If somehow the cast failed, return failure
	return EStateTreeRunStatus::Failed;
}
