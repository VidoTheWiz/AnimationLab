#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BossComponent.generated.h"

class UHealthComponent;
class UCombatComponent;
class UCharacterMovementComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBossEnraged);

UCLASS(ClassGroup=(Custom),
	meta=(BlueprintSpawnableComponent))
class ANIMATIONLAB_API UBossComponent
	: public UActorComponent
{
	GENERATED_BODY()

public:

	UBossComponent();

	virtual void TickComponent(
		float DeltaTime,
		ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction
	) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly,
		Category = "Boss",
		meta = (ClampMin = "0.01", ClampMax = "0.99"))
	float EnrageHealthThreshold = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly,
		Category = "Boss")
	float EnragedDamage = 25.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly,
		Category = "Boss")
	float EnragedMovementSpeed = 450.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly,
		Category = "Boss")
	float EnragedAttackCooldown = 0.8f;

	UPROPERTY(BlueprintReadOnly, Category = "Boss")
	bool bIsEnraged = false;

	UPROPERTY(BlueprintAssignable, Category = "Boss")
	FOnBossEnraged OnBossEnraged;

protected:

	virtual void BeginPlay() override;

private:

	UPROPERTY()
	UHealthComponent* HealthComponent;

	UPROPERTY()
	UCombatComponent* CombatComponent;

	UPROPERTY()
	UCharacterMovementComponent* MovementComponent;

	void EnterEnragedPhase();
};