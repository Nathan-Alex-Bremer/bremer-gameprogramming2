// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Lab03Actor.generated.h"


// Forward declarations
class ULab03SceneComponent;

UCLASS()
class ALab03Actor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALab03Actor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

		/** Fires on completion of an orbit aound a target body */
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Gameplay", DisplayName = "Orbit Completion Function")
	void OrbitCompletionEvent();

private:
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> StaticMesh;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<ULab03SceneComponent> LabComponent;
};
