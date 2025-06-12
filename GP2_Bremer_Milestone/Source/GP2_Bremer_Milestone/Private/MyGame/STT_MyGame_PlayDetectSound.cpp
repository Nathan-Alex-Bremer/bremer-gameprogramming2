// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STT_MyGame_PlayDetectSound.h"
#include "MyGame/MyGame_EnemyCharacter.h"

EStateTreeRunStatus USTT_MyGame_PlayDetectSound::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	if (AMyGame_EnemyCharacter* Enemy = Cast<AMyGame_EnemyCharacter>(ThisActor)) {
		Enemy->DetectPlayer();
	}
	return EStateTreeRunStatus::Running;
}
