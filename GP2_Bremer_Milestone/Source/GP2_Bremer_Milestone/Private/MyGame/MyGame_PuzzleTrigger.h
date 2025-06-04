// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyGame_PuzzleTrigger.generated.h"

class AMyGame_PuzzleRecipientBase;

UCLASS()
class AMyGame_PuzzleTrigger : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMyGame_PuzzleTrigger();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> StaticMesh;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Collision")
	FCollisionProfileName CollisionProfile;

	int32 CurrentOverlappingPlayers = 0;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<AMyGame_PuzzleRecipientBase> Recipient;

private:
	UFUNCTION()
	void OnActorBeginOverlapCallback(AActor* OverlappedActor, AActor* OtherActor);

	UFUNCTION()
	void OnActorEndOverlapCallback(AActor* OverlappedActor, AActor* OtherActor);

};
