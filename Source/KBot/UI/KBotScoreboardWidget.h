#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KBotScoreboardWidget.generated.h"

class UCanvasPanel;
class UVerticalBox;
class UTextBlock;
class UBorder;

UCLASS()
class KBOT_API UKBotScoreboardWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void RebuildScoreboard();
	UTextBlock* CreateTextCell(const FString& Text, int32 FontSize, FLinearColor Color);

	UPROPERTY()
	TObjectPtr<UCanvasPanel> RootCanvas;

	UPROPERTY()
	TObjectPtr<UBorder> Background;

	UPROPERTY()
	TObjectPtr<UVerticalBox> Team0Column;

	UPROPERTY()
	TObjectPtr<UVerticalBox> Team1Column;

	float RefreshTimer = 0.f;
};
