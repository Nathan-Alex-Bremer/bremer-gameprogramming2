// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyGame_PuzzleRecipientBase.generated.h"

UCLASS()
class AMyGame_PuzzleRecipientBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyGame_PuzzleRecipientBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Puzzle Control")
	int32 CurrentInputs = 0;

	UPROPERTY(EditAnywhere, Category = "Puzzle Control")
	int32 InputThreshold = 1;

public:
	UFUNCTION()
	void UpdateInputs(int32 InputChange);

	UFUNCTION()
	virtual void OnInputThresholdReached();

};
