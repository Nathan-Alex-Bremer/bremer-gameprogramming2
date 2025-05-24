// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STE_MyGame_IsStunned.h"
#include "MyGame/MyGame_EnemyCharacter.h"
#include "MyGame/MyGame_EnemyController.h"

void USTE_MyGame_IsStunned::Tick(FStateTreeExecutionContext& Context, const float DeltaTime)
{
	Super::Tick(Context, DeltaTime);

	if (AMyGame_EnemyCharacter* Enemy = Cast<AMyGame_EnemyCharacter>(ThisActor)) {
		bEnemyIsStunned = Enemy->GetIsStunned();
		EnemyStunLength = Enemy->GetStunLength();
	}
}
