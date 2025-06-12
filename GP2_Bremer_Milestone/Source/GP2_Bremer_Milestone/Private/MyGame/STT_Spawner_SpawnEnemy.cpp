// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STT_Spawner_SpawnEnemy.h"
#include "MyGame/MyGame_EnemySpawner.h"

EStateTreeRunStatus USTT_Spawner_SpawnEnemy::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	// Cast to enemy spawner and call enemy-spawning function
	if (AMyGame_EnemySpawner* EnemySpawner = Cast<AMyGame_EnemySpawner>(ThisActor)) {
		EnemySpawner->SpawnEnemy();
		return EStateTreeRunStatus::Running;
	}

	// This should never happen!
	return EStateTreeRunStatus::Failed;
}
