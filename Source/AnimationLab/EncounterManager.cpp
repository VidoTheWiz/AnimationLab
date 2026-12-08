#include "EncounterManager.h"
#include "HealthComponent.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "TimerManager.h"

AEncounterManager::AEncounterManager()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AEncounterManager::BeginPlay()
{
    Super::BeginPlay();

    if (bAutoStart)
    {
        StartEncounter();
    }
}

void AEncounterManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bEncounterStarted &&
        !bEncounterCompleted &&
        !bWaitingForNextWave)
    {
        CheckEnemies();
    }
}

void AEncounterManager::StartEncounter()
{
    if (bEncounterStarted || Waves.IsEmpty() ||
        SpawnPoints.IsEmpty())
    {
        return;
    }

    bEncounterStarted = true;
    bEncounterCompleted = false;

    CurrentWave = 0;

    SpawnWave();
}

void AEncounterManager::SpawnWave()
{
    bWaitingForNextWave = false;

    if (!Waves.IsValidIndex(CurrentWave))
    {
        CompleteEncounter();
        return;
    }

    ActiveEnemies.Empty();

    const FEncounterWave& Wave = Waves[CurrentWave];

    if (!Wave.EnemyClass || Wave.EnemyCount <= 0)
    {
        bEncounterStarted = false;
        UE_LOG(LogTemp, Error,
            TEXT("Invalid encounter wave configuration."));
        return;
    }

    for (int32 i = 0; i < Wave.EnemyCount; i++)
    {
        AActor* SpawnPoint =
            SpawnPoints[i % SpawnPoints.Num()];

        if (!IsValid(SpawnPoint))
        {
            continue;
        }

        FActorSpawnParameters SpawnParams;

        SpawnParams.SpawnCollisionHandlingOverride =
            ESpawnActorCollisionHandlingMethod::
            AdjustIfPossibleButDontSpawnIfColliding;

        AActor* Enemy = GetWorld()->SpawnActor<AActor>(
            Wave.EnemyClass,
            SpawnPoint->GetActorLocation(),
            SpawnPoint->GetActorRotation(),
            SpawnParams
        );

        if (IsValid(Enemy))
        {
            UHealthComponent* Health =
                Enemy->FindComponentByClass<UHealthComponent>();

            if (!Health)
            {
                Enemy->Destroy();
                continue;
            }

            if (APawn* EnemyPawn = Cast<APawn>(Enemy))
            {
                if (!EnemyPawn->GetController())
                {
                    EnemyPawn->SpawnDefaultController();
                }
            }

            ActiveEnemies.Add(Enemy);
        }
    }

    EnemiesRemaining = ActiveEnemies.Num();

    if (EnemiesRemaining != Wave.EnemyCount)
    {
        bEncounterStarted = false;

        UE_LOG(LogTemp, Error,
            TEXT("Not all enemies spawned. Check spawn points."));

        return;
    }

    /*if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            4.0f,
            FColor::Yellow,
            FString::Printf(
                TEXT("Wave %d Started! Enemies: %d"),
                CurrentWave + 1,
                EnemiesRemaining
            )
        );
    }*/
}

void AEncounterManager::CheckEnemies()
{
    for (int32 i = ActiveEnemies.Num() - 1; i >= 0; i--)
    {
        AActor* Enemy = ActiveEnemies[i];

        if (!IsValid(Enemy))
        {
            ActiveEnemies.RemoveAt(i);
            continue;
        }

        UHealthComponent* Health =
            Enemy->FindComponentByClass<UHealthComponent>();

        if (Health && Health->bIsDead)
        {
            ActiveEnemies.RemoveAt(i);
        }
    }

    EnemiesRemaining = ActiveEnemies.Num();

    if (EnemiesRemaining == 0)
    {
        CurrentWave++;

        if (CurrentWave >= Waves.Num())
        {
            CompleteEncounter();
            return;
        }

        bWaitingForNextWave = true;

        /*if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1,
                3.0f,
                FColor::Green,
                TEXT("Wave Complete!")
            );
        }*/

        GetWorldTimerManager().SetTimer(
            WaveTimerHandle,
            this,
            &AEncounterManager::SpawnWave,
            FMath::Max(0.01f, TimeBetweenWaves),
            false
        );
    }
}

void AEncounterManager::CompleteEncounter()
{
    bEncounterCompleted = true;
    EnemiesRemaining = 0;

    OnEncounterCompleted.Broadcast();

    /*if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            5.0f,
            FColor::Green,
            TEXT("Encounter Completed!")
        );
    }*/
}