#pragma once

#include "CoreMinimal.h"
#include "KBotGameModeBase.h"
#include "KBotConquestGameMode.generated.h"

class AKBotCapturePoint;

UCLASS()
class KBOT_API AKBotConquestGameMode : public AKBotGameModeBase
{
	GENERATED_BODY()

public:
	AKBotConquestGameMode();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintPure)
	int32 GetTeamTickets(int32 TeamID) const;

	UFUNCTION(BlueprintCallable)
	void OnPlayerKilled(AController* Killer, AController* Victim);

	void OnCapturePointTaken(AKBotCapturePoint* Point, int32 NewTeamID);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Conquest")
	int32 StartingTickets = 800;

	UPROPERTY(EditDefaultsOnly, Category = "Conquest")
	float TicketBleedInterval = 3.f;

	UPROPERTY(EditDefaultsOnly, Category = "Conquest")
	int32 TicketBleedAmount = 1;

	UPROPERTY(EditDefaultsOnly, Category = "Conquest")
	int32 KillTicketCost = 1;

	UPROPERTY(EditDefaultsOnly, Category = "Conquest")
	int32 MaxPlayers = 128;

	UPROPERTY(EditDefaultsOnly, Category = "Conquest")
	float ConquestRespawnDelay = 10.f;

	UPROPERTY()
	TArray<TObjectPtr<AKBotCapturePoint>> CapturePoints;

	TMap<int32, int32> TeamTickets; // TeamID -> Tickets

	FTimerHandle TicketBleedTimer;

	void TicketBleed();
	void CheckWinCondition();
	void SyncTicketsToGameState();
	int32 CountCapturedPoints(int32 TeamID) const;
};
