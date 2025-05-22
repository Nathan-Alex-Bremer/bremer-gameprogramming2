// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab10/STE_FindCollectible.h"
#include "AIController.h"
#include "Lab10/Lab10EnemyController.h"
#include "Lab10/BP_Lab10Enemy.h"

void USTE_FindCollectible::Tick(FStateTreeExecutionContext& Context, const float DeltaTime)
{

	if (ABP_Lab10Enemy* Enemy = Cast<ABP_Lab10Enemy>(ThisActor)) {
		if (ALab10EnemyController* AIController = Cast<ALab10EnemyController>(Enemy->GetController())) {
			bCollectibleFound = AIController->bHasLineOfSight;
			FoundCollectible = AIController->CollectibleActor;
			if (FoundCollectible) {
				FoundCollectibleLocation = FoundCollectible->GetActorLocation();
			}
			//else {
			//	FoundCollectibleLocation = FVector(0.f, 0.f, 0.f); // TODO: Bad
			//}
			
		}
	}
	
}
