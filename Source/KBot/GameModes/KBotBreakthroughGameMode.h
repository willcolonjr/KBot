#pragma once

#include "CoreMinimal.h"
#include "KBotGameModeBase.h"
#include "KBotBreakthroughGameMode.generated.h"

class AKBotBreakthroughSector;

UCLASS()
class KBOT_API AKBotBreakthroughGameMode : public AKBotGameModeBase
{
	GENERATED_BODY()

public:
	AKBotBreakthroughGameMode();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintPure)
	int32 GetAttackerTickets() const { return AttackerTickets; }

	UFUNCTION(BlueprintPure)
	int32 GetCurrentSectorIndex() const { return CurrentSectorIndex; }

	UFUNCTION(BlueprintPure)
	int32 GetTotalSectors() const { return Sectors.Num(); }

	UFUNCTION(BlueprintCallable)
	void OnPlayerKilled(AController* Killer, AController* Victim);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	int32 StartingAttackerTickets = 350;

	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	int32 TicketBonusPerSector = 100;

	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	int32 KillTicketCost = 1;

	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	float RespawnDelayAttacker = 8.f;

	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	float RespawnDelayDefender = 12.f;

	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	int32 MaxPlayers = 128;

	UPROPERTY()
	TArray<TObjectPtr<AKBotBreakthroughSector>> Sectors;

	int32 AttackerTickets;
	int32 CurrentSectorIndex = 0;

	void AdvanceToNextSector();
	void OnSectorCaptured(int32 SectorIndex);
	void AttackersWin();
	void DefendersWin();
};
