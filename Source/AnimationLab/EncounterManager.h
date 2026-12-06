#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EncounterManager.generated.h"

USTRUCT(BlueprintType)
struct FEncounterWave
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> EnemyClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 EnemyCount = 3;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(
	FOnEncounterCompleted
);

UCLASS()
class ANIMATIONLAB_API AEncounterManager : public AActor
{
	GENERATED_BODY()

public:
	AEncounterManager();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly,
		Category = "Encounter")
	TArray<FEncounterWave> Waves;

	UPROPERTY(EditAnywhere, BlueprintReadOnly,
		Category = "Encounter")
	TArray<AActor*> SpawnPoints;

	UPROPERTY(EditAnywhere, BlueprintReadOnly,
		Category = "Encounter")
	float TimeBetweenWaves = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly,
		Category = "Encounter")
	bool bAutoStart = true;

	UPROPERTY(BlueprintReadOnly, Category = "Encounter")
	int32 CurrentWave = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Encounter")
	int32 EnemiesRemaining = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Encounter")
	bool bEncounterCompleted = false;

	UPROPERTY(BlueprintAssignable, Category = "Encounter")
	FOnEncounterCompleted OnEncounterCompleted;

	UFUNCTION(BlueprintCallable, Category = "Encounter")
	void StartEncounter();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TArray<AActor*> ActiveEnemies;

	FTimerHandle WaveTimerHandle;

	bool bEncounterStarted = false;
	bool bWaitingForNextWave = false;

	void SpawnWave();
	void CheckEnemies();
	void CompleteEncounter();
};