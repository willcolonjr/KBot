#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "KBotSquadSubsystem.generated.h"

class AKBotPlayerState;

USTRUCT(BlueprintType)
struct FSquadInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	int32 SquadID = -1;

	UPROPERTY(BlueprintReadOnly)
	int32 TeamID = 0;

	UPROPERTY(BlueprintReadOnly)
	FString SquadName;

	UPROPERTY(BlueprintReadOnly)
	TArray<TObjectPtr<AKBotPlayerState>> Members;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<AKBotPlayerState> Leader;

	UPROPERTY(BlueprintReadOnly)
	bool bIsLocked = false;

	static constexpr int32 MaxMembers = 4;
};

UCLASS()
class KBOT_API UKBotSquadSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable)
	int32 CreateSquad(int32 TeamID, AKBotPlayerState* Leader);

	UFUNCTION(BlueprintCallable)
	bool JoinSquad(int32 SquadID, AKBotPlayerState* Player);

	UFUNCTION(BlueprintCallable)
	void LeaveSquad(AKBotPlayerState* Player);

	UFUNCTION(BlueprintCallable)
	void SetSquadLocked(int32 SquadID, bool bLocked);

	UFUNCTION(BlueprintPure)
	TArray<FSquadInfo> GetSquadsForTeam(int32 TeamID) const;

	UFUNCTION(BlueprintPure)
	FSquadInfo GetSquadInfo(int32 SquadID) const;

	UFUNCTION(BlueprintCallable)
	void SendSquadOrder(int32 SquadID, FVector Location, FString OrderType);

	UFUNCTION(BlueprintCallable)
	AKBotPlayerState* GetBestSpawnTarget(int32 SquadID) const;

protected:
	TArray<FSquadInfo> AllSquads;
	int32 NextSquadID = 0;

	static const TArray<FString> SquadNames;
};
