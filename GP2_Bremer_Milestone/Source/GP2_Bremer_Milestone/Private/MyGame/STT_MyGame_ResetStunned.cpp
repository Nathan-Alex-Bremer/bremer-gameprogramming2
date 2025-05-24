// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STT_MyGame_ResetStunned.h"
#include "MyGame/MyGame_EnemyCharacter.h"

EStateTreeRunStatus USTT_MyGame_ResetStunned::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	if (AMyGame_EnemyCharacter* Enemy = Cast<AMyGame_EnemyCharacter>(ThisActor)) {
		Enemy->SetIsStunned(false);
	}
	return EStateTreeRunStatus::Running;
}
