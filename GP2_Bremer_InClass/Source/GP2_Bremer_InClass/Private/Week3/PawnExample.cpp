// Fill out your copyright notice in the Description page of Project Settings.


#include "Week3/PawnExample.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

// Sets default values
APawnExample::APawnExample()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create and setup StaticMesh
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);

}

// Called when the game starts or when spawned
void APawnExample::BeginPlay()
{
	Super::BeginPlay();
	
	// Boilerplate code we can basically just copy-paste
	// To get a referense to local subsystem
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller)) {
		if (UEnhancedInputLocalPlayerSubsystem* EILPSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
			EILPSubsystem->AddMappingContext(PawnContext, 0);
		}
		
	}

}

// Called every frame
void APawnExample::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void APawnExample::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		// Binding input actions to callback functions
		// Input action binding to, event to trigger on, object to execute function on, pointer to function
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APawnExample::MoveCallback);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APawnExample::LookCallback);
	}

}

void APawnExample::MoveCallback(const FInputActionValue& Value)
{
	// Retrieving our input values from our Value object
	FVector2D MoveInput = Value.Get<FVector2D>();

	UE_LOG(LogTemp, Display, TEXT("Move Input: %s"), *MoveInput.ToString()); // Don't forget that *
}

void APawnExample::LookCallback(const FInputActionValue& Value) 
{
	FVector2D LookInput = Value.Get<FVector2D>();
	UE_LOG(LogTemp, Display, TEXT("Look Input: %s"), *LookInput.ToString());
}
