#include "EnemyAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "CombatComponent.h"
#include "HealthComponent.h"
#include "BrainComponent.h"

AEnemyAIController::AEnemyAIController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (InPawn && BehaviorTreeAsset)
    {
        RunBehaviorTree(BehaviorTreeAsset);

        if (GetBlackboardComponent())
        {
            GetBlackboardComponent()->SetValueAsVector(
                TEXT("HomeLocation"),
                InPawn->GetActorLocation()
            );
        }
    }
}

void AEnemyAIController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    APawn* Enemy = GetPawn();
    UBlackboardComponent* BB = GetBlackboardComponent();

    if (!Enemy || !BB)
    {
        return;
    }

    UHealthComponent* EnemyHealth =
        Enemy->FindComponentByClass<UHealthComponent>();

    if (EnemyHealth && EnemyHealth->bIsDead)
    {
        StopMovement();
        ClearFocus(EAIFocusPriority::Gameplay);

        if (GetBrainComponent())
        {
            GetBrainComponent()->StopLogic(
                TEXT("Enemy Defeated")
            );
        }

        SetActorTickEnabled(false);

        return;
    }

    APawn* Player =
        UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

    UHealthComponent* PlayerHealth = Player
        ? Player->FindComponentByClass<UHealthComponent>()
        : nullptr;

    bool bCanSeePlayer =
        IsValid(Player) &&
        (!PlayerHealth || !PlayerHealth->bIsDead) &&
        FVector::Dist(
            Enemy->GetActorLocation(),
            Player->GetActorLocation()
        ) <= DetectionRange &&
        LineOfSightTo(Player);

    BB->SetValueAsBool(
        TEXT("CanSeePlayer"), bCanSeePlayer
    );

    if (bCanSeePlayer)
    {
        TimeSinceSeen = 0.0f;

        BB->SetValueAsObject(
            TEXT("TargetActor"), Player
        );

        BB->SetValueAsVector(
            TEXT("LastKnownLocation"),
            Player->GetActorLocation()
        );

        BB->SetValueAsBool(
            TEXT("IsSearching"), true
        );

        UCombatComponent* Combat =
            Enemy->FindComponentByClass<UCombatComponent>();

        bool bInAttackRange = Combat &&
            FVector::Dist(
                Enemy->GetActorLocation(),
                Player->GetActorLocation()
            ) <= Combat->AttackRange;

        BB->SetValueAsBool(
            TEXT("InAttackRange"), bInAttackRange
        );

        SetFocus(Player);
    }
    else
    {
        TimeSinceSeen += DeltaTime;

        BB->ClearValue(TEXT("TargetActor"));

        BB->SetValueAsBool(
            TEXT("InAttackRange"), false
        );

        ClearFocus(EAIFocusPriority::Gameplay);

        if (TimeSinceSeen >= SearchTimeout)
        {
            BB->SetValueAsBool(
                TEXT("IsSearching"), false
            );
        }
    }
}