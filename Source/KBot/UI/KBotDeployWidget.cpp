#include "UI/KBotDeployWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/Border.h"
#include "Components/SizeBox.h"
#include "Player/KBotPlayerController.h"

void UKBotDeployWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	SetIsFocusable(true);

	if (!WidgetTree) return;
	if (WidgetTree->RootWidget) return;

	UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	if (!Root) return;
	WidgetTree->RootWidget = Root;

	// --- Dark overlay background (space station interior) ---
	UBorder* Background = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("Background"));
	if (Background)
	{
		Background->SetBrushColor(FLinearColor(0.01f, 0.02f, 0.05f, 0.92f));
		UCanvasPanelSlot* BgSlot = Root->AddChildToCanvas(Background);
		BgSlot->SetAnchors(FAnchors(0.f, 0.f, 1.f, 1.f));
		BgSlot->SetOffsets(FMargin(0.f));
	}

	// --- Center panel with buttons ---
	UVerticalBox* VBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("CenterPanel"));
	if (!VBox) return;

	UCanvasPanelSlot* VBoxSlot = Root->AddChildToCanvas(VBox);
	VBoxSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
	VBoxSlot->SetAlignment(FVector2D(0.5f, 0.5f));
	VBoxSlot->SetPosition(FVector2D(0.f, 0.f));
	VBoxSlot->SetSize(FVector2D(300.f, 450.f));

	// --- Title ---
	UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Title"));
	if (Title)
	{
		Title->SetText(FText::FromString(TEXT("OPERATIVE SELECTION")));
		Title->SetColorAndOpacity(FSlateColor(FLinearColor(0.9f, 0.8f, 0.3f))); // Gold header
		FSlateFontInfo Font = Title->GetFont();
		Font.Size = 26;
		Title->SetFont(Font);
		Title->SetJustification(ETextJustify::Center);
		UVerticalBoxSlot* TitleSlot = Cast<UVerticalBoxSlot>(VBox->AddChild(Title));
		if (TitleSlot) TitleSlot->SetPadding(FMargin(0.f, 0.f, 0.f, 20.f));
	}

	// --- Class buttons ---
	ClassButtons.Empty();

	UButton* AssaultBtn = CreateClassButton(FText::FromString(TEXT("ASSAULT")), VBox);
	if (AssaultBtn) AssaultBtn->OnClicked.AddDynamic(this, &UKBotDeployWidget::OnAssaultClicked);

	UButton* MedicBtn = CreateClassButton(FText::FromString(TEXT("MEDIC")), VBox);
	if (MedicBtn) MedicBtn->OnClicked.AddDynamic(this, &UKBotDeployWidget::OnMedicClicked);

	UButton* SupportBtn = CreateClassButton(FText::FromString(TEXT("SUPPORT")), VBox);
	if (SupportBtn) SupportBtn->OnClicked.AddDynamic(this, &UKBotDeployWidget::OnSupportClicked);

	UButton* ReconBtn = CreateClassButton(FText::FromString(TEXT("RECON")), VBox);
	if (ReconBtn) ReconBtn->OnClicked.AddDynamic(this, &UKBotDeployWidget::OnReconClicked);

	UButton* EngineerBtn = CreateClassButton(FText::FromString(TEXT("ENGINEER")), VBox);
	if (EngineerBtn) EngineerBtn->OnClicked.AddDynamic(this, &UKBotDeployWidget::OnEngineerClicked);

	// --- Selected class display ---
	SelectedClassText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SelectedText"));
	if (SelectedClassText)
	{
		SelectedClassText->SetText(FText::FromString(TEXT("Active: ASSAULT")));
		SelectedClassText->SetColorAndOpacity(FSlateColor(FLinearColor(0.3f, 0.85f, 1.0f))); // Cyan
		FSlateFontInfo Font = SelectedClassText->GetFont();
		Font.Size = 14;
		SelectedClassText->SetFont(Font);
		SelectedClassText->SetJustification(ETextJustify::Center);
		UVerticalBoxSlot* SelSlot = Cast<UVerticalBoxSlot>(VBox->AddChild(SelectedClassText));
		if (SelSlot) SelSlot->SetPadding(FMargin(0.f, 10.f, 0.f, 10.f));
	}

	// --- Deploy button ---
	UButton* DeployButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("DeployButton"));
	if (DeployButton)
	{
		DeployButton->SetBackgroundColor(FLinearColor(0.1f, 0.5f, 0.9f)); // Sci-fi blue deploy
		DeployButton->OnClicked.AddDynamic(this, &UKBotDeployWidget::OnDeployClicked);

		UTextBlock* DeployText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("DeployText"));
		if (DeployText)
		{
			DeployText->SetText(FText::FromString(TEXT("DEPLOY")));
			DeployText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
			FSlateFontInfo Font = DeployText->GetFont();
			Font.Size = 24;
			DeployText->SetFont(Font);
			DeployText->SetJustification(ETextJustify::Center);
			DeployButton->AddChild(DeployText);
		}

		UVerticalBoxSlot* DeploySlot = Cast<UVerticalBoxSlot>(VBox->AddChild(DeployButton));
		if (DeploySlot) DeploySlot->SetPadding(FMargin(20.f, 10.f, 20.f, 0.f));
	}

	// Highlight default selection
	SelectClass(EKBotSoldierClass::Assault);
}

UButton* UKBotDeployWidget::CreateClassButton(const FText& Label, UVerticalBox* Parent)
{
	if (!WidgetTree || !Parent) return nullptr;

	UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
	if (!Button) return nullptr;

	UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	if (Text)
	{
		Text->SetText(Label);
		Text->SetColorAndOpacity(FSlateColor(FLinearColor::White));
		FSlateFontInfo Font = Text->GetFont();
		Font.Size = 18;
		Text->SetFont(Font);
		Text->SetJustification(ETextJustify::Center);
		Button->AddChild(Text);
	}

	Button->SetBackgroundColor(FLinearColor(0.06f, 0.08f, 0.14f)); // Dark navy button
	ClassButtons.Add(Button);

	UVerticalBoxSlot* BtnSlot = Cast<UVerticalBoxSlot>(Parent->AddChild(Button));
	if (BtnSlot) BtnSlot->SetPadding(FMargin(20.f, 4.f, 20.f, 4.f));

	return Button;
}

void UKBotDeployWidget::SelectClass(EKBotSoldierClass InClass)
{
	SelectedClass = InClass;

	static const FString ClassNames[] = {
		TEXT("ASSAULT"), TEXT("MEDIC"), TEXT("SUPPORT"), TEXT("RECON"), TEXT("ENGINEER")
	};

	if (SelectedClassText)
	{
		int32 Idx = FMath::Clamp((int32)SelectedClass, 0, 4);
		SelectedClassText->SetText(FText::FromString(FString::Printf(TEXT("Active: %s"), *ClassNames[Idx])));
	}

	// Highlight selected button
	for (int32 i = 0; i < ClassButtons.Num(); i++)
	{
		if (!ClassButtons[i]) continue;
		FLinearColor Color = (i == (int32)SelectedClass)
			? FLinearColor(0.15f, 0.4f, 0.85f) // Selected: bright blue
			: FLinearColor(0.06f, 0.08f, 0.14f); // Unselected: dark navy
		ClassButtons[i]->SetBackgroundColor(Color);
	}
}

void UKBotDeployWidget::OnAssaultClicked() { SelectClass(EKBotSoldierClass::Assault); }
void UKBotDeployWidget::OnMedicClicked() { SelectClass(EKBotSoldierClass::Medic); }
void UKBotDeployWidget::OnSupportClicked() { SelectClass(EKBotSoldierClass::Support); }
void UKBotDeployWidget::OnReconClicked() { SelectClass(EKBotSoldierClass::Recon); }
void UKBotDeployWidget::OnEngineerClicked() { SelectClass(EKBotSoldierClass::Engineer); }

void UKBotDeployWidget::OnDeployClicked()
{
	AKBotPlayerController* PC = Cast<AKBotPlayerController>(GetOwningPlayer());
	if (PC)
	{
		PC->CloseDeployScreen();
		PC->RequestRespawn();
	}
}
