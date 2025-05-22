// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/StateTreeEvaluatorBlueprintBase.h"
#include "STE_FindCollectible.generated.h"

/**
 * 
 */
UCLASS()
class USTE_FindCollectible : public UStateTreeEvaluatorBlueprintBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> ThisActor;

	UPROPERTY(EditAnywhere, Category = "Output")
	bool bCollectibleFound;

	UPROPERTY(EditAnywhere, Category = "Output")
	TObjectPtr<AActor> FoundCollectible;

	UPROPERTY(EditAnywhere, Category = "Output")
	FVector FoundCollectibleLocation;


public:
	virtual void Tick(FStateTreeExecutionContext& Context, const float DeltaTime) override;
	
};
