#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KBotHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;
class UVerticalBox;
class UBorder;

UCLASS()
class KBOT_API UKBotHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void AddKillFeedEntry(const FString& KillerName, const FString& VictimName, const FString& WeaponName);

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void UpdateHUD();

	UPROPERTY()
	TObjectPtr<UProgressBar> HealthBar;

	UPROPERTY()
	TObjectPtr<UTextBlock> HealthText;

	UPROPERTY()
	TObjectPtr<UTextBlock> AmmoText;

	UPROPERTY()
	TObjectPtr<UTextBlock> TicketsText;

	UPROPERTY()
	TObjectPtr<UVerticalBox> KillFeedBox;

	UPROPERTY()
	TObjectPtr<UBorder> CrosshairDot;
};
