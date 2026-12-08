// Copyright Epic Games, Inc. All Rights Reserved.

#include "AnimationLabCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "AnimationLab.h"
#include "Engine/Engine.h"
#include "CombatComponent.h"

AAnimationLabCharacter::AAnimationLabCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
	
	CombatComponent =
	CreateDefaultSubobject<UCombatComponent>(
		TEXT("CombatComponent")
	);
}

void AAnimationLabCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		
		// Attacking
		if (AttackAction)
		{
			EnhancedInputComponent->BindAction(
				AttackAction,
				ETriggerEvent::Started,
				this,
				&AAnimationLabCharacter::StartAttack
			);
		}
		
		// Sprinting
		if (SprintAction)
		{
			EnhancedInputComponent->BindAction(
				SprintAction, ETriggerEvent::Started,
				this, &AAnimationLabCharacter::StartSprint);

			EnhancedInputComponent->BindAction(
				SprintAction, ETriggerEvent::Completed,
				this, &AAnimationLabCharacter::StopSprint);

			EnhancedInputComponent->BindAction(
				SprintAction, ETriggerEvent::Canceled,
				this, &AAnimationLabCharacter::StopSprint);
		}

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAnimationLabCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AAnimationLabCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AAnimationLabCharacter::Look);
	}
	else
	{
		UE_LOG(LogAnimationLab, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AAnimationLabCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AAnimationLabCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AAnimationLabCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AAnimationLabCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AAnimationLabCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AAnimationLabCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}


void AAnimationLabCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Get the character's current velocity
	FVector Velocity = GetVelocity();

	// Calculate horizontal movement speed
	Speed = Velocity.Size2D();

	// Calculate movement direction relative to character rotation
	FVector LocalVelocity = GetActorTransform().InverseTransformVectorNoScale(Velocity);

	Direction = FMath::RadiansToDegrees(
		FMath::Atan2(LocalVelocity.Y, LocalVelocity.X)
	);

	// Check whether the character is jumping or falling
	bIsAirborne = GetCharacterMovement()->IsFalling();
	
	/*if (GEngine && IsLocallyControlled())
	{
		GEngine->AddOnScreenDebugMessage(
			1,
			0.0f,
			FColor::Cyan,
			FString::Printf(
				TEXT("Speed: %.1f\nDirection: %.1f\nAirborne: %s\nSprinting: %s"),
				Speed,
				Direction,
				bIsAirborne ? TEXT("True") : TEXT("False"),
				bIsSprinting ? TEXT("True") : TEXT("False")
			)
		);
	}*/
}

void AAnimationLabCharacter::StartSprint()
{
	bIsSprinting = true;
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void AAnimationLabCharacter::StopSprint()
{
	bIsSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AAnimationLabCharacter::StartAttack()
{
	if (CombatComponent)
	{
		// Face the camera direction before attacking
		if (Controller)
		{
			FRotator CameraRotation = Controller->GetControlRotation();

			FRotator AttackRotation = FRotator(
				0.0f,
				CameraRotation.Yaw,
				0.0f
			);

			SetActorRotation(AttackRotation);
		}

		// Existing attack functionality
		CombatComponent->Attack();
	}
}