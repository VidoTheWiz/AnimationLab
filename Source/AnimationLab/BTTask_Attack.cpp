#include "BTTask_Attack.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "CombatComponent.h"
#include "HealthComponent.h"
#include "GameFramework/Pawn.h"

UBTTask_Attack::UBTTask_Attack()
{
	NodeName = TEXT("Attack Target");
}

EBTNodeResult::Type UBTTask_Attack::ExecuteTask(
	UBehaviorTreeComponent& OwnerComp,
	uint8* NodeMemory)
{
	AAIController* Controller = OwnerComp.GetAIOwner();

	if (!Controller || !Controller->GetPawn())
	{
		return EBTNodeResult::Failed;
	}

	APawn* Enemy = Controller->GetPawn();

	UHealthComponent* Health =
		Enemy->FindComponentByClass<UHealthComponent>();

	if (Health && Health->bIsDead)
	{
		return EBTNodeResult::Failed;
	}

	UBlackboardComponent* BB =
		OwnerComp.GetBlackboardComponent();

	if (!BB)
	{
		return EBTNodeResult::Failed;
	}

	AActor* Target = Cast<AActor>(
		BB->GetValueAsObject(TEXT("TargetActor"))
	);

	UCombatComponent* Combat =
		Enemy->FindComponentByClass<UCombatComponent>();

	if (!IsValid(Target) || !Combat)
	{
		return EBTNodeResult::Failed;
	}

	if (!Controller->LineOfSightTo(Target) ||
		FVector::Dist(
			Enemy->GetActorLocation(),
			Target->GetActorLocation()
		) > Combat->AttackRange)
	{
		return EBTNodeResult::Failed;
	}

	Controller->StopMovement();

	Combat->Attack(Target);

	return EBTNodeResult::Succeeded;
}