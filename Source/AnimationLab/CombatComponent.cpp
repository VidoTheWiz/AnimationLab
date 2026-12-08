#include "CombatComponent.h"
#include "HealthComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Controller.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "TimerManager.h"

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UCombatComponent::Attack(AActor* AttackTarget)
{
	AActor* Owner = GetOwner();

	if (!Owner || !GetWorld() || bIsAttacking)
	{
		return;
	}

	APawn* Pawn = Cast<APawn>(Owner);

	if (!Pawn || !Pawn->GetController())
	{
		return;
	}

	bIsAttacking = true;

	FVector Start;
	FVector End;

	if (IsValid(AttackTarget))
	{
		// AI attack
		Start = Owner->GetActorLocation();

		FVector Direction =
			(AttackTarget->GetActorLocation() - Start)
			.GetSafeNormal();

		End = Start + Direction * AttackRange;
	}
	else
	{
		// Existing player attack
		FRotator Rotation;

		Pawn->GetController()->GetPlayerViewPoint(
			Start, Rotation
		);

		End = Start + Rotation.Vector() * AttackRange;
	}

	FHitResult Hit;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Owner);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		Hit,
		Start,
		End,
		ECC_Visibility,
		Params
	);

	/*DrawDebugLine(
		GetWorld(),
		Start,
		bHit ? Hit.ImpactPoint : End,
		bHit ? FColor::Green : FColor::Red,
		false,
		1.0f,
		0,
		2.0f
	);*/

	if (bHit && IsValid(Hit.GetActor()))
	{
		AActor* Target = Hit.GetActor();
		
		/*if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1,
				3.0f,
				FColor::Cyan,
				FString::Printf(
					TEXT("Hit Actor: %s"),
					*Target->GetName()
				)
			);
		}
		*/

		UHealthComponent* Health =
			Target->FindComponentByClass<UHealthComponent>();

		if (Health && !Health->bIsDead)
		{
			UGameplayStatics::ApplyDamage(
				Target,
				AttackDamage,
				Pawn->GetController(),
				Owner,
				nullptr
			);
		}
	}

	GetWorld()->GetTimerManager().SetTimer(
		AttackTimerHandle,
		this,
		&UCombatComponent::ResetAttack,
		FMath::Max(0.01f, AttackCooldown),
		false
	);
}

void UCombatComponent::ResetAttack()
{
	bIsAttacking = false;
}