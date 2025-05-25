// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MyGame_EnemyCharacter.generated.h"

UCLASS()
class AMyGame_EnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyGame_EnemyCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	UFUNCTION()
	void OnPrimitiveComponentBeginOverlapCallback(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void ResetAttack();



private:
	// Unique components (hitboxes)
	UPROPERTY(EditAnywhere, Category = "Hitboxes")
	TObjectPtr<UStaticMeshComponent> AttackHitbox;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UAudioComponent> AudioComponent;

	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<USoundBase> AttackSound;

	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<USoundBase> HurtSound;

	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<USoundAttenuation> AttenuationSettings;

	// Handling attack timing
	bool bIsAttacking = false;
	float AttackTimer = 0.f;

	bool bIsStunned = false;
	UPROPERTY(EditAnywhere, Category = "Stats")
	float StunLength = 1.0f;

public:
	UPROPERTY(EditAnywhere, Category = "Stats")
	int32 BaseHealth = 10;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	int32 CurrentHealth;


public:

	// Custom Functions

	UFUNCTION()
	void Attack();

	UFUNCTION()
	void ChangeDamage(float DamageChange);

	UFUNCTION()
	bool GetIsStunned();

	UFUNCTION()
	void SetIsStunned(bool Stun);

	UFUNCTION()
	float GetStunLength();

	UFUNCTION()
	void DelayedDestroy();

	UFUNCTION()
	void DestroySelf();

};
