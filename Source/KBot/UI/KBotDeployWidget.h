#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Player/KBotCharacter.h"
#include "KBotDeployWidget.generated.h"

class UButton;
class UTextBlock;
class UVerticalBox;
class UBorder;

UCLASS()
class KBOT_API UKBotDeployWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;

	UFUNCTION()
	void OnAssaultClicked();

	UFUNCTION()
	void OnMedicClicked();

	UFUNCTION()
	void OnSupportClicked();

	UFUNCTION()
	void OnReconClicked();

	UFUNCTION()
	void OnEngineerClicked();

	UFUNCTION()
	void OnDeployClicked();

	void SelectClass(EKBotSoldierClass InClass);
	UButton* CreateClassButton(const FText& Label, UVerticalBox* Parent);

	EKBotSoldierClass SelectedClass = EKBotSoldierClass::Assault;

	UPROPERTY()
	TArray<TObjectPtr<UButton>> ClassButtons;

	UPROPERTY()
	TObjectPtr<UTextBlock> SelectedClassText;
};
