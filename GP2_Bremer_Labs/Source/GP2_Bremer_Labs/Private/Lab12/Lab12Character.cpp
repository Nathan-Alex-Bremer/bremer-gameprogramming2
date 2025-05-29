// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab12/Lab12Character.h"
#include "Components/InputComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Animation/AnimMontage.h"
#include "GameFramework/CharacterMovementComponent.h"


// Sets default values
ALab12Character::ALab12Character()
{
    // Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    // Create the Spring Arm, attach it to the Root component, and rotate it with control rotation
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
    SpringArm->SetupAttachment(GetRootComponent());
    SpringArm->bUsePawnControlRotation = true;

    // Create the Camera and attach it to the Spring Arm
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(SpringArm);

}

// Called when the game starts or when spawned
void ALab12Character::BeginPlay()
{
    Super::BeginPlay();

    // Get the associated PlayerController
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        // Get the Enhanced Input Local Player Subsystem from the PlayerController (and the LocalPlayer)
        if (UEnhancedInputLocalPlayerSubsystem* EILPSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            // Use the subsystem to add the mapping context
            EILPSubsystem->AddMappingContext(CharacterContext, 0);
        }
    }

}

// Called to bind functionality to input
void ALab12Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // Take our PlayerInputComponent (of type UInputComponent) and cast it to a UEnhancedInputComponent
    // This lets us tap into the features of the new Enhanced Input system (vs. the old input system)
    // CastChecked is like Cast, but will crash on failure
    if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
    {
        // Bind Input Actions to Callback Functions
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ALab12Character::MoveCallback);
        EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ALab12Character::LookCallback);
        EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Triggered, this, &ALab12Character::FireCallback);
        EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Triggered, this, &ALab12Character::ReloadCallback);
        EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Ongoing, this, &ALab12Character::SprintOngoingCallback);
        EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Triggered, this, &ALab12Character::SprintTriggeredCallback);
    }

}

void ALab12Character::MoveCallback(const FInputActionValue& Value)
{
    FVector2D MoveInput = Value.Get<FVector2D>();

    // Get the Forward and Right axes of the ControlRotation
    FVector ForwardDirection = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::X);
    FVector RightDirection = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::Y);

    // Add movement 
    AddMovementInput(ForwardDirection, MoveInput.Y);
    AddMovementInput(RightDirection, MoveInput.X);
}


void ALab12Character::LookCallback(const FInputActionValue& Value)
{
    FVector2D LookInput = Value.Get<FVector2D>();

    // LookUp
    AddControllerPitchInput(LookInput.Y);

    // LookRight
    AddControllerYawInput(LookInput.X);
}

void ALab12Character::FireCallback(const FInputActionValue& Value)
{
    if (IsValid(FireReloadMontage)) {
        ACharacter::PlayAnimMontage(FireReloadMontage, 1.0f, TEXT("Fire"));
    }
}

void ALab12Character::ReloadCallback(const FInputActionValue& Value)
{
    if (IsValid(FireReloadMontage)) {
        ACharacter::PlayAnimMontage(FireReloadMontage, 1.0f, TEXT("Reload"));
    }
    
}

void ALab12Character::SprintOngoingCallback(const FInputActionValue& Value)
{
    if (not bIsSprinting) {
        bIsSprinting = true;
        GetCharacterMovement()->MaxWalkSpeed = 600.f;
    }
}

void ALab12Character::SprintTriggeredCallback(const FInputActionValue& Value)
{
    bIsSprinting = false;
    GetCharacterMovement()->MaxWalkSpeed = 250.f;
}
