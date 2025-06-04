// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MyGame/MyGame_PuzzleRecipientBase.h"
#include "MyGame_PR_Wall.generated.h"

/**
 * 
 */
UCLASS()
class AMyGame_PR_Wall : public AMyGame_PuzzleRecipientBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMyGame_PR_Wall();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> StaticMesh;

public:
	virtual void OnInputThresholdReached() override;
	
};
