// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab4/Lab04Pawn.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

// Sets default values
ALab04Pawn::ALab04Pawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Set up components
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(StaticMesh);

	AutoPossessPlayer = EAutoReceiveInput::Player0;

}

// Called when the game starts or when spawned
void ALab04Pawn::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller)) {
		if (UEnhancedInputLocalPlayerSubsystem* EILPSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
			EILPSubsystem->AddMappingContext(PawnContext, 0);
		}

	}
	
}

// Called every frame
void ALab04Pawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ALab04Pawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ALab04Pawn::MoveCallback);
		EnhancedInputComponent->BindAction(SteerAction, ETriggerEvent::Triggered, this, &ALab04Pawn::SteerCallback);
	}

}

void ALab04Pawn::MoveCallback(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Display, TEXT("Moving!"));
	float DeltaTime = GetWorld()->GetDeltaSeconds();

	FVector MoveDirection = (GetActorForwardVector() * MoveSpeed * DeltaTime);
	AddActorWorldOffset(MoveDirection, true);
}

void ALab04Pawn::SteerCallback(const FInputActionValue& Value)
{
	FVector2D MoveInput = Value.Get<FVector2D>();
	UE_LOG(LogTemp, Display, TEXT("Move Input: %s"), *MoveInput.ToString());

	float DeltaTime = GetWorld()->GetDeltaSeconds();

	FQuat YawRotationAmount = FQuat(GetActorUpVector(), FMath::DegreesToRadians(RotateSpeed) * MoveInput.X * DeltaTime);
	AddActorWorldRotation(YawRotationAmount, true);

	FQuat PitchRotationAmount = FQuat(GetActorRightVector(), FMath::DegreesToRadians(RotateSpeed) * MoveInput.Y * DeltaTime);
	AddActorWorldRotation(PitchRotationAmount, true);
}

