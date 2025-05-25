// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STE_MyGame_FindPlayer.h"
#include "MyGame/MyGame_EnemyCharacter.h"
#include "MyGame/MyGame_EnemyController.h"

void USTE_MyGame_FindPlayer::Tick(FStateTreeExecutionContext& Context, const float DeltaTime)
{
	Super::Tick(Context, DeltaTime);

	if (AMyGame_EnemyCharacter* Enemy = Cast<AMyGame_EnemyCharacter>(ThisActor)) {
		if (AMyGame_EnemyController* AIController = Cast<AMyGame_EnemyController>(Enemy->GetController())) {
			bPlayerFound = AIController->bHasLineOfSight;
			FoundPlayer = AIController->PlayerActor;
			if (FoundPlayer) {
				FoundPlayerLocation = FoundPlayer->GetActorLocation();
			}
			//else {
			//	FoundCollectibleLocation = FVector(0.f, 0.f, 0.f); // TODO: Bad
			//}

		}
	}
}
