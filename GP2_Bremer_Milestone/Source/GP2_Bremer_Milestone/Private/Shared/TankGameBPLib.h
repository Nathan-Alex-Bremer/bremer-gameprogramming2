// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "TankGameBPLib.generated.h"

/**
 * 
 */
UCLASS()
class UTankGameBPLib : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Milestone Movement Functions")
	static FVector MoveTowards(const FVector& StartPos, const FVector& EndPos, float MaxDistance);

};
