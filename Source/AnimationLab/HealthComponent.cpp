#include "HealthComponent.h"
#include "GameFramework/Actor.h"
#include "Engine/Engine.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	MaxHealth = FMath::Max(1.0f, MaxHealth);
	CurrentHealth = MaxHealth;
	bIsDead = false;

	if (GetOwner())
	{
		GetOwner()->OnTakeAnyDamage.AddDynamic(
			this,
			&UHealthComponent::HandleDamage
		);
	}
}

void UHealthComponent::HandleDamage(
	AActor* DamagedActor,
	float Damage,
	const UDamageType* DamageType,
	AController* InstigatedBy,
	AActor* DamageCauser)
{
	if (bIsDead || Damage <= 0.0f || !GetOwner())
	{
		return;
	}

	CurrentHealth = FMath::Clamp(
		CurrentHealth - Damage,
		0.0f,
		MaxHealth
	);

	/*if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			3.0f,
			FColor::Yellow,
			FString::Printf(
				TEXT("%s | Health: %.0f / %.0f"),
				*GetOwner()->GetName(),
				CurrentHealth,
				MaxHealth
			)
		);
	}*/

	if (CurrentHealth <= 0.0f)
	{
		bIsDead = true;

		GetOwner()->SetActorEnableCollision(false);
		GetOwner()->SetActorHiddenInGame(true);
		GetOwner()->SetActorTickEnabled(false);

		/*if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1,
				3.0f,
				FColor::Red,
				TEXT("Target Defeated!")
			);
		}*/
	}
};