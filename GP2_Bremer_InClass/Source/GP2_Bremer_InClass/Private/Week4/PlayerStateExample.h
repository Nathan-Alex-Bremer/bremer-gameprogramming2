// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "PlayerStateExample.generated.h"

/**
 * 
 */
UCLASS()
class APlayerStateExample : public APlayerState
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Category = "Tank Values")
	int32 CurrentAmmo = -1;
};
