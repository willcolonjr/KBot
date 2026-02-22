#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "KBotPlayerState.generated.h"

UCLASS()
class KBOT_API AKBotPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AKBotPlayerState();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable)
	void AddKill() { Kills++; }

	UFUNCTION(BlueprintCallable)
	void AddDeath() { Deaths++; }

	UFUNCTION(BlueprintCallable)
	void AddAssist() { Assists++; }

	UFUNCTION(BlueprintPure)
	int32 GetKills() const { return Kills; }

	UFUNCTION(BlueprintPure)
	int32 GetDeaths() const { return Deaths; }

	UFUNCTION(BlueprintPure)
	int32 GetAssists() const { return Assists; }

	UFUNCTION(BlueprintPure)
	int32 GetSquadID() const { return SquadID; }

	UFUNCTION(BlueprintCallable)
	void SetSquadID(int32 NewID) { SquadID = NewID; }

	UFUNCTION(BlueprintPure)
	int32 GetTeamID() const { return TeamID; }

	UFUNCTION(BlueprintCallable)
	void SetTeamID(int32 NewID) { TeamID = NewID; }

protected:
	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 Kills;

	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 Deaths;

	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 Assists;

	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 SquadID;

	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 TeamID;
};
