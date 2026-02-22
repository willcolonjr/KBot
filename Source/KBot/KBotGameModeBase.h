#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "KBotGameModeBase.generated.h"

class AKBotWeaponBase;
class AKBotPlayerController;

UCLASS()
class KBOT_API AKBotGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AKBotGameModeBase();

	virtual void BeginPlay() override;
	virtual void RestartPlayer(AController* NewPlayer) override;

	virtual void HandlePlayerDeath(AController* VictimController, AController* KillerController);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Loadout")
	TSubclassOf<AKBotWeaponBase> DefaultWeaponClass;

	UPROPERTY(EditDefaultsOnly, Category = "Respawn")
	float RespawnDelay = 5.f;

	UPROPERTY(EditDefaultsOnly, Category = "Bots")
	int32 BotsPerTeam = 4;

	void DestroyPlayerPawn(AController* Controller);
	void SpawnBots();
};
