// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/StateTreeConditionBlueprintBase.h"
#include "STC_MyGame_DistanceFromTarget.generated.h"

/**
 * 
 */
UCLASS()
class USTC_MyGame_DistanceFromTarget : public UStateTreeConditionBlueprintBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> ThisActor;

	UPROPERTY(EditAnywhere, Category = "Input")
	FVector TargetLocation;

	UPROPERTY(EditAnywhere, Category = "Values")
	int32 MaxDistance = 500.f;

public:
	/** @return True if the condition passes. */
	virtual bool TestCondition(FStateTreeExecutionContext& Context) const;
	
};
