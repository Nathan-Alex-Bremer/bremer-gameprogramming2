// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ExampleCPPActor.generated.h"

UCLASS()
class AExampleCPPActor : public AActor
{
	GENERATED_BODY()

#pragma region Unreal Functions
public:	
	// Sets default values for this actor's properties
	AExampleCPPActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 VisibleAnywhereInt = 12; // VisibleAnywhere = can be read in all contexts, BlueprintReadWrite = we are allowed to get/set this value in blueprint code

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 EditAnyWhereInt = 22;

#pragma endregion

private:
	UPROPERTY(EditAnywhere, Category = "Movement")
	float MoveSpeed = 100.f;

	// Example properties - how are we allowed to interact with these in the editor?

	UPROPERTY(VisibleInstanceOnly)
	int32 VisibleInstanceOnlyInt = 11;

	UPROPERTY(VisibleDefaultsOnly)
	int32 VisibleDefaultsOnly = 5;

	UPROPERTY(EditInstanceOnly)
	int32 EditInstanceOnlyInt = 9;

	UPROPERTY(EditDefaultsOnly)
	int32 EditDefaultOnlyInt = 14;

private:
	UFUNCTION(BlueprintCallable)
	void DoThing();

	UFUNCTION(BlueprintPure)
	int32 ReturnThing(int32 A, int32 B);
};
