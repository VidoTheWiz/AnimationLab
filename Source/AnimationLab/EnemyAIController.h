#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyAIController.generated.h"

class UBehaviorTree;

UCLASS()
class ANIMATIONLAB_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()

public:
	AEnemyAIController();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category = "AI")
	UBehaviorTree* BehaviorTreeAsset;

	UPROPERTY(EditAnywhere, Category = "AI")
	float DetectionRange = 1500.0f;

	UPROPERTY(EditAnywhere, Category = "AI")
	float SearchTimeout = 5.0f;

protected:
	virtual void OnPossess(APawn* InPawn) override;

private:
	float TimeSinceSeen = 0.0f;
};