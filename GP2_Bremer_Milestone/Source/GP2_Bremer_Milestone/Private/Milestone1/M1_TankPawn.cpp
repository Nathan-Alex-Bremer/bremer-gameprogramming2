// Fill out your copyright notice in the Description page of Project Settings.


#include "Milestone1/M1_TankPawn.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "M1_TankProjectile.h"
#include "Camera/CameraComponent.h"
#include "Milestone2/M2_GameModeBase.h"
#include "Milestone2/M2_GameStateBase.h"
#include "Milestone2/M2_PlayerState.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AM1_TankPawn::AM1_TankPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body Mesh"));
	SetRootComponent(StaticMesh);

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Turret Mesh"));
	TurretMesh->SetupAttachment(StaticMesh);

	BarrelPosition = CreateDefaultSubobject<USceneComponent>(TEXT("Barrel Position"));
	BarrelPosition->SetupAttachment(TurretMesh);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->bUsePawnControlRotation = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
}

// Called when the game starts or when spawned
void AM1_TankPawn::BeginPlay()
{
	Super::BeginPlay();
	
	// Boilerplate code we can basically just copy-paste
	// (So I'm doing that)
	// To get a referense to local subsystem
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller)) {
		if (UEnhancedInputLocalPlayerSubsystem* EILPSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
			EILPSubsystem->AddMappingContext(TankPawnContext, 0);
		}
		if (!(PlayerState = PlayerController->GetPlayerState<AM2_PlayerState>())) {
			UE_LOG(LogTemp, Display, TEXT("Unable to get GameMode AM2_PlayerState"));
		}
	}

	

	if (!(GameMode = Cast<AM2_GameModeBase>(UGameplayStatics::GetGameMode(this)))) {
		UE_LOG(LogTemp, Display, TEXT("Unable to get GameMode AM2_GameModeBase"));
	}

	if (!(GameState = Cast<AM2_GameStateBase>(UGameplayStatics::GetGameState(this)))) {
		UE_LOG(LogTemp, Display, TEXT("Unable to get GameState AM2_GameStateBase"));
	}
}

// Called every frame
void AM1_TankPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update current Gas based on whether or not we're boosting
	// We can't do this in the callback functions because otherwise our gas won't recharge when we're not pressing the button!
	GameMode->UpdateGas(IsBoosting);

	// Handle jumping movement
	if (IsJumping) {
		// Calculate movement
		CurrentJumpSpeed = CurrentJumpSpeed - (980.f * DeltaTime);
		FVector MoveDirection = (GetActorUpVector() * CurrentJumpSpeed);

		// Add player movement and check grounded
		FHitResult Hit;
		AddActorWorldOffset(MoveDirection, true, &Hit);

		// If we hit something and it's an upward-facing surface, we're on the ground again
		if (Hit.Normal.Z > 0) {
			IsJumping = false;
			CurrentJumpSpeed = 0.f;
		}

	}

	// Handle jump cooldown
	if (CurrentJumpCooldown > 0.f) {
		CurrentJumpCooldown -= DeltaTime;
		if (CurrentJumpCooldown < 0.f) {
			CurrentJumpCooldown = 0.f;
		}
	}
}

// Called to bind functionality to input
void AM1_TankPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AM1_TankPawn::LookCallback);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AM1_TankPawn::MoveCallback);
		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Triggered, this, &AM1_TankPawn::ShootCallback);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &AM1_TankPawn::JumpCallback);
		EnhancedInputComponent->BindAction(BoostAction, ETriggerEvent::Ongoing, this, &AM1_TankPawn::BoostOngoingCallback);
		EnhancedInputComponent->BindAction(BoostAction, ETriggerEvent::Triggered, this, &AM1_TankPawn::BoostTriggeredCallback);
	}
}

void AM1_TankPawn::LookCallback(const FInputActionValue& Value)
{
	// Retrieve input values from Value object
	FVector2D LookInput = Value.Get<FVector2D>();

	UE_LOG(LogTemp, Display, TEXT("Look Input: %s"), *LookInput.ToString());

	// Rotate look direction based on input
	AddControllerYawInput(LookInput.X);
	AddControllerPitchInput(LookInput.Y);

	// Rotate turret
	RotateTurret();
}

void AM1_TankPawn::MoveCallback(const FInputActionValue& Value)
{
	// Retrieve input values from Value object
	FVector2D MoveInput = Value.Get<FVector2D>();

	UE_LOG(LogTemp, Display, TEXT("Move Input: %s"), *MoveInput.ToString());

	// Get DeltaTime
	float DeltaTime = GetWorld()->GetDeltaSeconds();

	// Apply boost modifier
	float AdjustedMoveSpeed = MoveSpeed;
	if (IsBoosting && PlayerState->GasRemaining > 0.f) {
		AdjustedMoveSpeed *= 2;
	}

	// Pawn movement
	FVector MoveDirection = (GetActorForwardVector() * MoveInput.Y * AdjustedMoveSpeed * DeltaTime);
	AddActorWorldOffset(MoveDirection, true);

	// Pawn rotation
	FQuat RotationAmount = FQuat(GetActorUpVector(), FMath::DegreesToRadians(RotateSpeed) * MoveInput.X * DeltaTime);
	AddActorWorldRotation(RotationAmount, true);

	// Rotate turret
	RotateTurret();
}

void AM1_TankPawn::ShootCallback(const FInputActionValue& Value)
{
	FVector BarrelLocation = BarrelPosition->GetComponentLocation();
	FRotator BarrelRotation = BarrelPosition->GetComponentRotation();

	AM1_TankProjectile* TankProjectile = GetWorld()->SpawnActor<AM1_TankProjectile>(ProjectileClass, BarrelLocation, BarrelRotation);
	if (TankProjectile) {
		FVector LaunchDirection = BarrelRotation.Vector();
		LaunchDirection.Z = 0.f;
		LaunchDirection = LaunchDirection.GetSafeNormal();
		TankProjectile->FireInDirection(LaunchDirection);
	}

	UE_LOG(LogTemp, Display, TEXT("Shooting!"));
	GameMode->ReduceAmmo();
}

void AM1_TankPawn::BoostOngoingCallback(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Display, TEXT("Start boosting"));
	IsBoosting = true;
}

void AM1_TankPawn::BoostTriggeredCallback(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Display, TEXT("Stop boosting"));
	IsBoosting = false;
}

void AM1_TankPawn::JumpCallback(const FInputActionValue& Value)
{
	AActor* OwningActor = GetOwner();

	if (CurrentJumpCooldown == 0.f) {
		UE_LOG(LogTemp, Display, TEXT("Jump!"));

		IsJumping = true;

		CurrentJumpSpeed = JumpSpeed;

		CurrentJumpCooldown = JumpCooldown;
	}

}

void AM1_TankPawn::RotateTurret()
{
	// Do nothing without a PlayerController
	if (Controller == nullptr) { return; }

	// Treat Rotator as Matrix, get the X axis from that Matrix
	// Getting forward direction of control rotation (without vertical offset)
	FVector ForwardDirection = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::X);

	// Remove vertical component of direction vector
	ForwardDirection.Z = 0.f;
	ForwardDirection.Normalize();

	// Update turret rotation
	TurretMesh->SetWorldRotation(ForwardDirection.Rotation());
}

