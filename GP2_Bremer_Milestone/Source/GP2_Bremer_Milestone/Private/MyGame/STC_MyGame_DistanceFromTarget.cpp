// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/STC_MyGame_DistanceFromTarget.h"

bool USTC_MyGame_DistanceFromTarget::TestCondition(FStateTreeExecutionContext& Context) const
{
	// Returns true if the distance between actor and target location is less than MaxDistance
	return (ThisActor->GetActorLocation() - TargetLocation).Length() <= MaxDistance;
}
