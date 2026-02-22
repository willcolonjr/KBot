#include "UI/KBotScoreboardWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/VerticalBox.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Player/KBotPlayerState.h"
#include "GameFramework/GameStateBase.h"

static void SetFillSize(UWidget* Widget, float FillValue)
{
	if (UHorizontalBoxSlot* BoxSlot = Cast<UHorizontalBoxSlot>(Widget->Slot))
	{
		FSlateChildSize ChildSize;
		ChildSize.Value = FillValue;
		ChildSize.SizeRule = ESlateSizeRule::Fill;
		BoxSlot->SetSize(ChildSize);
	}
}

void UKBotScoreboardWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (!WidgetTree) return;
	if (WidgetTree->RootWidget) return;

	RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("ScoreRoot"));
	if (!RootCanvas) return;
	WidgetTree->RootWidget = RootCanvas;

	// Semi-transparent dark navy background
	Background = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("ScoreBG"));
	if (Background)
	{
		Background->SetBrushColor(FLinearColor(0.01f, 0.03f, 0.06f, 0.88f));
		UCanvasPanelSlot* BGSlot = RootCanvas->AddChildToCanvas(Background);
		BGSlot->SetAnchors(FAnchors(0.1f, 0.1f, 0.9f, 0.9f));
		BGSlot->SetOffsets(FMargin(0.f));
	}

	// Team 0 header + column (left side)
	Team0Column = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("Team0Col"));
	if (Team0Column)
	{
		UCanvasPanelSlot* T0Slot = RootCanvas->AddChildToCanvas(Team0Column);
		T0Slot->SetAnchors(FAnchors(0.12f, 0.12f, 0.48f, 0.88f));
		T0Slot->SetOffsets(FMargin(0.f));
	}

	// Team 1 header + column (right side)
	Team1Column = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("Team1Col"));
	if (Team1Column)
	{
		UCanvasPanelSlot* T1Slot = RootCanvas->AddChildToCanvas(Team1Column);
		T1Slot->SetAnchors(FAnchors(0.52f, 0.12f, 0.88f, 0.88f));
		T1Slot->SetOffsets(FMargin(0.f));
	}
}

void UKBotScoreboardWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	RefreshTimer += InDeltaTime;
	if (RefreshTimer >= 0.5f)
	{
		RefreshTimer = 0.f;
		RebuildScoreboard();
	}
}

UTextBlock* UKBotScoreboardWidget::CreateTextCell(const FString& Text, int32 FontSize, FLinearColor Color)
{
	UTextBlock* TB = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	if (TB)
	{
		TB->SetText(FText::FromString(Text));
		TB->SetColorAndOpacity(FSlateColor(Color));
		FSlateFontInfo Font = TB->GetFont();
		Font.Size = FontSize;
		TB->SetFont(Font);
	}
	return TB;
}

void UKBotScoreboardWidget::RebuildScoreboard()
{
	if (!WidgetTree || !Team0Column || !Team1Column) return;

	// Clear columns
	Team0Column->ClearChildren();
	Team1Column->ClearChildren();

	// Headers
	auto AddHeader = [this](UVerticalBox* Column, const FString& TeamName)
	{
		UTextBlock* Header = CreateTextCell(TeamName, 18, FLinearColor(0.9f, 0.8f, 0.3f)); // Gold header
		if (Header) Column->AddChild(Header);

		UHorizontalBox* HeaderRow = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		if (HeaderRow)
		{
			UTextBlock* NameH = CreateTextCell(TEXT("OPERATIVE"), 12, FLinearColor(0.4f, 0.5f, 0.6f));
			UTextBlock* KillsH = CreateTextCell(TEXT("K"), 12, FLinearColor(0.4f, 0.5f, 0.6f));
			UTextBlock* DeathsH = CreateTextCell(TEXT("D"), 12, FLinearColor(0.4f, 0.5f, 0.6f));
			UTextBlock* ScoreH = CreateTextCell(TEXT("PTS"), 12, FLinearColor(0.4f, 0.5f, 0.6f));

			if (NameH) { HeaderRow->AddChild(NameH); SetFillSize(NameH, 3.f); }
			if (KillsH) { HeaderRow->AddChild(KillsH); SetFillSize(KillsH, 1.f); }
			if (DeathsH) { HeaderRow->AddChild(DeathsH); SetFillSize(DeathsH, 1.f); }
			if (ScoreH) { HeaderRow->AddChild(ScoreH); SetFillSize(ScoreH, 1.f); }
			Column->AddChild(HeaderRow);
		}
	};

	AddHeader(Team0Column, TEXT("UEF \u2014 UNITED EARTH FEDERATION"));
	AddHeader(Team1Column, TEXT("ARC \u2014 AUTONOMOUS REPUBLIC"));

	// Gather player states
	AGameStateBase* GS = GetWorld()->GetGameState<AGameStateBase>();
	if (!GS) return;

	for (APlayerState* PS : GS->PlayerArray)
	{
		AKBotPlayerState* KPS = Cast<AKBotPlayerState>(PS);
		if (!KPS) continue;

		UVerticalBox* Column = (KPS->GetTeamID() == 0) ? Team0Column : Team1Column;
		if (!Column) continue;

		int32 Score = KPS->GetKills() * 100;
		FLinearColor RowColor = FLinearColor(0.78f, 0.82f, 0.88f); // Light steel text

		UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		if (Row)
		{
			FString DisplayName = KPS->GetPlayerName();
			if (DisplayName.IsEmpty()) DisplayName = TEXT("Player");

			UTextBlock* NameT = CreateTextCell(DisplayName, 13, RowColor);
			UTextBlock* KillsT = CreateTextCell(FString::FromInt(KPS->GetKills()), 13, RowColor);
			UTextBlock* DeathsT = CreateTextCell(FString::FromInt(KPS->GetDeaths()), 13, RowColor);
			UTextBlock* ScoreT = CreateTextCell(FString::FromInt(Score), 13, RowColor);

			if (NameT) { Row->AddChild(NameT); SetFillSize(NameT, 3.f); }
			if (KillsT) { Row->AddChild(KillsT); SetFillSize(KillsT, 1.f); }
			if (DeathsT) { Row->AddChild(DeathsT); SetFillSize(DeathsT, 1.f); }
			if (ScoreT) { Row->AddChild(ScoreT); SetFillSize(ScoreT, 1.f); }
			Column->AddChild(Row);
		}
	}
}
