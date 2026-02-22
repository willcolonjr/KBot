#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KBotMinimapWidget.generated.h"

class UCanvasPanel;
class UBorder;
class UImage;

UCLASS()
class KBOT_API UKBotMinimapWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void UpdateMinimap();
	FVector2D WorldToMinimap(const FVector& WorldPos, const FVector& PlayerPos, float PlayerYaw) const;

	UPROPERTY()
	TObjectPtr<UCanvasPanel> MinimapCanvas;

	UPROPERTY()
	TObjectPtr<UBorder> MapBackground;

	UPROPERTY()
	TObjectPtr<UBorder> PlayerArrow;

	UPROPERTY()
	TArray<TObjectPtr<UBorder>> TeammateDots;

	UPROPERTY()
	TArray<TObjectPtr<UBorder>> ObjectiveDots;

	float MinimapSize = 200.f;
	float MinimapWorldRange = 8000.f;
};
