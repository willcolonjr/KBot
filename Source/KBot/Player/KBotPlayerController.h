#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "KBotPlayerController.generated.h"

class UKBotHUDWidget;
class UKBotDeployWidget;
class UKBotMinimapWidget;

UCLASS()
class KBOT_API AKBotPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AKBotPlayerController();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	void RequestRespawn();

	UFUNCTION(BlueprintCallable)
	void OpenDeployScreen();

	UFUNCTION(BlueprintCallable)
	void CloseDeployScreen();

	UFUNCTION(Server, Reliable)
	void Server_RequestSquadSpawn(int32 SquadMateIndex);

	UFUNCTION(Client, Reliable)
	void Client_ShowKillFeed(const FString& KillerName, const FString& VictimName, const FString& WeaponName);

	UFUNCTION(Client, Reliable)
	void Client_OnDeath();

	void ShowScoreboard();
	void HideScoreboard();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> DeployScreenClass;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> HUDWidget;

	UPROPERTY()
	TObjectPtr<UUserWidget> DeployScreenWidget;

	UPROPERTY()
	TObjectPtr<UUserWidget> MinimapWidget;

	UPROPERTY()
	TObjectPtr<UUserWidget> ScoreboardWidget;

	bool bScoreboardVisible = false;
};
