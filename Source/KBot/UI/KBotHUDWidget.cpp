#include "UI/KBotHUDWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/Border.h"
#include "Player/KBotCharacter.h"
#include "Systems/KBotHealthComponent.h"
#include "Weapons/KBotWeaponBase.h"
#include "GameModes/KBotGameStateBase.h"

void UKBotHUDWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (!WidgetTree) return;
	if (WidgetTree->RootWidget) return;

	UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	if (!Root) return;
	WidgetTree->RootWidget = Root;

	// --- Health Bar (bottom-left) ---
	HealthBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("HealthBar"));
	if (HealthBar)
	{
		HealthBar->SetFillColorAndOpacity(FLinearColor(0.1f, 0.8f, 0.1f));
		HealthBar->SetPercent(1.0f);
		UCanvasPanelSlot* HealthSlot = Root->AddChildToCanvas(HealthBar);
		HealthSlot->SetAnchors(FAnchors(0.f, 1.f, 0.f, 1.f));
		HealthSlot->SetPosition(FVector2D(20.f, -60.f));
		HealthSlot->SetSize(FVector2D(250.f, 20.f));
	}

	// --- Health Text (above health bar) ---
	HealthText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("HealthText"));
	if (HealthText)
	{
		HealthText->SetText(FText::FromString(TEXT("100")));
		HealthText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
		HealthText->SetShadowOffset(FVector2D(1.f, 1.f));
		HealthText->SetShadowColorAndOpacity(FLinearColor::Black);
		FSlateFontInfo Font = HealthText->GetFont();
		Font.Size = 16;
		HealthText->SetFont(Font);
		UCanvasPanelSlot* HTextSlot = Root->AddChildToCanvas(HealthText);
		HTextSlot->SetAnchors(FAnchors(0.f, 1.f, 0.f, 1.f));
		HTextSlot->SetPosition(FVector2D(25.f, -85.f));
		HTextSlot->SetAutoSize(true);
	}

	// --- Ammo Counter (bottom-right) ---
	AmmoText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("AmmoText"));
	if (AmmoText)
	{
		AmmoText->SetText(FText::FromString(TEXT("30 / 180")));
		AmmoText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
		AmmoText->SetShadowOffset(FVector2D(1.f, 1.f));
		AmmoText->SetShadowColorAndOpacity(FLinearColor::Black);
		FSlateFontInfo Font = AmmoText->GetFont();
		Font.Size = 22;
		AmmoText->SetFont(Font);
		UCanvasPanelSlot* AmmoSlot = Root->AddChildToCanvas(AmmoText);
		AmmoSlot->SetAnchors(FAnchors(1.f, 1.f, 1.f, 1.f));
		AmmoSlot->SetPosition(FVector2D(-180.f, -60.f));
		AmmoSlot->SetAutoSize(true);
	}

	// --- Crosshair (center) ---
	CrosshairDot = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("Crosshair"));
	if (CrosshairDot)
	{
		CrosshairDot->SetBrushColor(FLinearColor::White);
		UCanvasPanelSlot* CrossSlot = Root->AddChildToCanvas(CrosshairDot);
		CrossSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
		CrossSlot->SetAlignment(FVector2D(0.5f, 0.5f));
		CrossSlot->SetPosition(FVector2D(0.f, 0.f));
		CrossSlot->SetSize(FVector2D(4.f, 4.f));
	}

	// --- Team Tickets (top-center) ---
	TicketsText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TicketsText"));
	if (TicketsText)
	{
		TicketsText->SetText(FText::FromString(TEXT("US 800  |  RU 800")));
		TicketsText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
		TicketsText->SetShadowOffset(FVector2D(1.f, 1.f));
		TicketsText->SetShadowColorAndOpacity(FLinearColor::Black);
		FSlateFontInfo Font = TicketsText->GetFont();
		Font.Size = 18;
		TicketsText->SetFont(Font);
		UCanvasPanelSlot* TickSlot = Root->AddChildToCanvas(TicketsText);
		TickSlot->SetAnchors(FAnchors(0.5f, 0.f, 0.5f, 0.f));
		TickSlot->SetAlignment(FVector2D(0.5f, 0.f));
		TickSlot->SetPosition(FVector2D(0.f, 20.f));
		TickSlot->SetAutoSize(true);
	}

	// --- Kill Feed (top-right) ---
	KillFeedBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("KillFeedBox"));
	if (KillFeedBox)
	{
		UCanvasPanelSlot* FeedSlot = Root->AddChildToCanvas(KillFeedBox);
		FeedSlot->SetAnchors(FAnchors(1.f, 0.f, 1.f, 0.f));
		FeedSlot->SetPosition(FVector2D(-350.f, 20.f));
		FeedSlot->SetSize(FVector2D(330.f, 200.f));
	}
}

void UKBotHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	UpdateHUD();
}

void UKBotHUDWidget::UpdateHUD()
{
	APlayerController* PC = GetOwningPlayer();
	if (!PC) return;

	AKBotCharacter* Character = Cast<AKBotCharacter>(PC->GetPawn());

	// Update health
	if (Character)
	{
		UKBotHealthComponent* Health = Character->FindComponentByClass<UKBotHealthComponent>();
		if (Health)
		{
			float Percent = Health->GetHealthPercent();
			if (HealthBar)
			{
				HealthBar->SetPercent(Percent);
				FLinearColor BarColor = Percent > 0.5f
					? FLinearColor::LerpUsingHSV(FLinearColor(1.f, 1.f, 0.f), FLinearColor(0.1f, 0.8f, 0.1f), (Percent - 0.5f) * 2.f)
					: FLinearColor::LerpUsingHSV(FLinearColor(0.8f, 0.1f, 0.1f), FLinearColor(1.f, 1.f, 0.f), Percent * 2.f);
				HealthBar->SetFillColorAndOpacity(BarColor);
			}
			if (HealthText)
			{
				HealthText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), Health->GetHealth())));
			}
		}
	}

	// Update ammo
	if (Character && AmmoText)
	{
		AKBotWeaponBase* Weapon = Character->GetCurrentWeapon();
		if (Weapon)
		{
			AmmoText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"),
				Weapon->GetCurrentAmmo(), Weapon->GetReserveAmmo())));
		}
		else
		{
			AmmoText->SetText(FText::FromString(TEXT("---")));
		}
	}

	// Update tickets
	if (TicketsText)
	{
		AKBotGameStateBase* GS = GetWorld()->GetGameState<AKBotGameStateBase>();
		if (GS)
		{
			TicketsText->SetText(FText::FromString(FString::Printf(TEXT("US %d  |  RU %d"),
				GS->GetTeam0Tickets(), GS->GetTeam1Tickets())));
		}
	}
}

void UKBotHUDWidget::AddKillFeedEntry(const FString& KillerName, const FString& VictimName, const FString& WeaponName)
{
	if (!KillFeedBox || !WidgetTree) return;

	UTextBlock* Entry = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	if (!Entry) return;

	Entry->SetText(FText::FromString(FString::Printf(TEXT("%s [%s] %s"), *KillerName, *WeaponName, *VictimName)));
	Entry->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	FSlateFontInfo Font = Entry->GetFont();
	Font.Size = 12;
	Entry->SetFont(Font);
	Entry->SetShadowOffset(FVector2D(1.f, 1.f));
	Entry->SetShadowColorAndOpacity(FLinearColor::Black);

	KillFeedBox->AddChild(Entry);

	// Remove oldest entries if too many
	while (KillFeedBox->GetChildrenCount() > 5)
	{
		KillFeedBox->RemoveChildAt(0);
	}

	// Auto-remove after 5 seconds
	FTimerHandle TimerHandle;
	TWeakObjectPtr<UVerticalBox> WeakBox = KillFeedBox;
	TWeakObjectPtr<UTextBlock> WeakEntry = Entry;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, [WeakBox, WeakEntry]()
	{
		if (WeakBox.IsValid() && WeakEntry.IsValid())
		{
			WeakBox->RemoveChild(WeakEntry.Get());
		}
	}, 5.f, false);
}
