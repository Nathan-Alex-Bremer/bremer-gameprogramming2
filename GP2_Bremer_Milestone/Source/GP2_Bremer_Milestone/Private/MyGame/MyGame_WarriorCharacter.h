// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MyGame/MyGame_PlayerCharacter.h"
#include "MyGame_WarriorCharacter.generated.h"

class UBoxComponent;
class UInputComponent;
/**
 * 
 */
UCLASS()
class AMyGame_WarriorCharacter : public AMyGame_PlayerCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyGame_WarriorCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	// virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	virtual void Attack1Callback(const FInputActionValue& Value) override;
	virtual void Attack2Callback(const FInputActionValue& Value) override;
	virtual void Attack3Callback(const FInputActionValue& Value) override;
	virtual void Attack3OngoingCallback(const FInputActionValue& Value) override; // Why can't I just define this here without needing to override???

	virtual void ResetAttack(int32 AttackValue) override;

public:
	
	
private:
	// Unique components (hitboxes)
	UPROPERTY(EditAnywhere, Category = "Hitboxes")
	TObjectPtr<UStaticMeshComponent> Attack1Hitbox;

	UPROPERTY(EditAnywhere, Category = "Hitboxes")
	TObjectPtr<UStaticMeshComponent> Attack2Hitbox;

	UPROPERTY(EditAnywhere, Category = "Hitboxes")
	TObjectPtr<UStaticMeshComponent> Attack3Hitbox;

	UPROPERTY(VisibleAnywhere, Category = "Variables")
	bool bIsShielding = false;

private:
	UFUNCTION()
	void OnPrimitiveComponentBeginOverlapCallback(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);
};
