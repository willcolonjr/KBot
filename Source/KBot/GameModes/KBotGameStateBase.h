#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "KBotGameStateBase.generated.h"

class AKBotCapturePoint;

USTRUCT(BlueprintType)
struct FCapturePointInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString PointName;

	UPROPERTY(BlueprintReadOnly)
	int32 OwningTeam = -1;

	UPROPERTY(BlueprintReadOnly)
	float CaptureProgress = 0.f;
};

UCLASS()
class KBOT_API AKBotGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	AKBotGameStateBase();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void OnCapturePointUpdated(AKBotCapturePoint* Point);
	void EndMatch(int32 WinningTeam);

	UFUNCTION(BlueprintPure)
	int32 GetTeam0Tickets() const { return Team0Tickets; }

	UFUNCTION(BlueprintPure)
	int32 GetTeam1Tickets() const { return Team1Tickets; }

	UFUNCTION(BlueprintPure)
	float GetMatchTimeRemaining() const { return MatchTimeRemaining; }

	UFUNCTION(BlueprintPure)
	bool IsMatchOver() const { return bMatchOver; }

	UFUNCTION(BlueprintPure)
	int32 GetWinningTeam() const { return WinningTeamID; }

	UFUNCTION(BlueprintPure)
	const TArray<FCapturePointInfo>& GetCapturePointInfos() const { return CapturePointInfos; }

	void SetTeamTickets(int32 TeamID, int32 Tickets);

protected:
	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 Team0Tickets;

	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 Team1Tickets;

	UPROPERTY(Replicated, BlueprintReadOnly)
	float MatchTimeRemaining;

	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bMatchOver;

	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 WinningTeamID;

	UPROPERTY(Replicated, BlueprintReadOnly)
	TArray<FCapturePointInfo> CapturePointInfos;
};
