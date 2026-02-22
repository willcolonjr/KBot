#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "KBotTeamSubsystem.generated.h"

class AKBotPlayerState;

UCLASS()
class KBOT_API UKBotTeamSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	int32 AssignTeam(AKBotPlayerState* Player);

	UFUNCTION(BlueprintPure)
	int32 GetTeamPlayerCount(int32 TeamID) const;

	UFUNCTION(BlueprintPure)
	bool AreAllies(const AKBotPlayerState* A, const AKBotPlayerState* B) const;

	UFUNCTION(BlueprintPure)
	bool AreEnemies(const AKBotPlayerState* A, const AKBotPlayerState* B) const;

protected:
	TMap<int32, TArray<TObjectPtr<AKBotPlayerState>>> Teams;
};
