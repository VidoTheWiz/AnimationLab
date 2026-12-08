#include "BossComponent.h"
#include "HealthComponent.h"
#include "CombatComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/Engine.h"

UBossComponent::UBossComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UBossComponent::BeginPlay()
{
    Super::BeginPlay();

    AActor* Owner = GetOwner();

    if (!Owner)
    {
        SetComponentTickEnabled(false);
        return;
    }

    HealthComponent =
        Owner->FindComponentByClass<UHealthComponent>();

    CombatComponent =
        Owner->FindComponentByClass<UCombatComponent>();

    ACharacter* Character = Cast<ACharacter>(Owner);

    if (Character)
    {
        MovementComponent =
            Character->GetCharacterMovement();
    }

    if (!HealthComponent ||
        !CombatComponent ||
        !MovementComponent)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Boss is missing required components."));

        SetComponentTickEnabled(false);
    }
}

void UBossComponent::TickComponent(
    float DeltaTime,
    ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(
        DeltaTime,
        TickType,
        ThisTickFunction
    );

    if (!HealthComponent ||
        HealthComponent->bIsDead ||
        bIsEnraged)
    {
        SetComponentTickEnabled(false);
        return;
    }

    if (HealthComponent->MaxHealth <= 0.0f)
    {
        return;
    }

    float HealthPercentage =
        static_cast<float>(HealthComponent->CurrentHealth) /
        static_cast<float>(HealthComponent->MaxHealth);

    if (HealthPercentage <= EnrageHealthThreshold)
    {
        EnterEnragedPhase();
    }
}

void UBossComponent::EnterEnragedPhase()
{
    if (bIsEnraged)
    {
        return;
    }

    bIsEnraged = true;

    CombatComponent->AttackDamage =
        EnragedDamage;

    CombatComponent->AttackCooldown =
        EnragedAttackCooldown;

    MovementComponent->MaxWalkSpeed =
        EnragedMovementSpeed;

    OnBossEnraged.Broadcast();

    /*if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            5.0f,
            FColor::Red,
            TEXT("THE FALLEN GUARDIAN IS ENRAGED!")
        );
    }*/

    SetComponentTickEnabled(false);
}