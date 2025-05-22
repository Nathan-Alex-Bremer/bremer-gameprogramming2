// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AI/Navigation/NavigationTypes.h"
#include "Blueprint/StateTreeTaskBlueprintBase.h"
#include "CoreMinimal.h"
#include "STT_FindNextLocation.generated.h"

/**
 * 
 */
UCLASS()
class USTT_FindNextLocation : public UStateTreeTaskBlueprintBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> ThisActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State Tree")
	float WanderRadius;

	UPROPERTY(EditAnywhere, Category = "Output")
	FVector NewRandomLocation;

public:
	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) override;
	
};
