// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/StateTreeTaskBlueprintBase.h"
#include "STT_MyGame_MoveAwayFromLocation.generated.h"

/**
 * 
 */
UCLASS()
class USTT_MyGame_MoveAwayFromLocation : public UStateTreeTaskBlueprintBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> ThisActor;

	UPROPERTY(EditAnywhere, Category = "Input")
	FVector TargetLocation;

public:
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) override;
	
};
