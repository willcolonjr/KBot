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

	// --- Health Bar (bottom-left, sci-fi cyan theme) ---
	HealthBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("HealthBar"));
	if (HealthBar)
	{
		HealthBar->SetFillColorAndOpacity(FLinearColor(0.2f, 0.8f, 1.0f)); // Cyan health
		HealthBar->SetPercent(1.0f);
		HealthBar->WidgetStyle.BackgroundImage.TintColor = FSlateColor(FLinearColor(0.02f, 0.05f, 0.1f, 0.7f));
		UCanvasPanelSlot* HealthSlot = Root->AddChildToCanvas(HealthBar);
		HealthSlot->SetAnchors(FAnchors(0.f, 1.f, 0.f, 1.f));
		HealthSlot->SetPosition(FVector2D(20.f, -60.f));
		HealthSlot->SetSize(FVector2D(250.f, 16.f));
	}

	// --- Health Text (above health bar, digital cyan) ---
	HealthText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("HealthText"));
	if (HealthText)
	{
		HealthText->SetText(FText::FromString(TEXT("HP 100")));
		HealthText->SetColorAndOpacity(FSlateColor(FLinearColor(0.3f, 0.85f, 1.0f))); // Cyan
		HealthText->SetShadowOffset(FVector2D(1.f, 1.f));
		HealthText->SetShadowColorAndOpacity(FLinearColor(0.f, 0.1f, 0.2f));
		FSlateFontInfo Font = HealthText->GetFont();
		Font.Size = 18;
		HealthText->SetFont(Font);
		UCanvasPanelSlot* HTextSlot = Root->AddChildToCanvas(HealthText);
		HTextSlot->SetAnchors(FAnchors(0.f, 1.f, 0.f, 1.f));
		HTextSlot->SetPosition(FVector2D(25.f, -85.f));
		HTextSlot->SetAutoSize(true);
	}

	// --- Ammo Counter (bottom-right, digital readout) ---
	AmmoText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("AmmoText"));
	if (AmmoText)
	{
		AmmoText->SetText(FText::FromString(TEXT("AMMO 30 | 180")));
		AmmoText->SetColorAndOpacity(FSlateColor(FLinearColor(0.85f, 0.88f, 0.92f))); // Light gray
		AmmoText->SetShadowOffset(FVector2D(1.f, 1.f));
		AmmoText->SetShadowColorAndOpacity(FLinearColor(0.f, 0.05f, 0.1f));
		FSlateFontInfo Font = AmmoText->GetFont();
		Font.Size = 20;
		AmmoText->SetFont(Font);
		UCanvasPanelSlot* AmmoSlot = Root->AddChildToCanvas(AmmoText);
		AmmoSlot->SetAnchors(FAnchors(1.f, 1.f, 1.f, 1.f));
		AmmoSlot->SetPosition(FVector2D(-220.f, -60.f));
		AmmoSlot->SetAutoSize(true);
	}

	// --- Crosshair (center, sci-fi diamond reticle) ---
	CrosshairDot = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("Crosshair"));
	if (CrosshairDot)
	{
		CrosshairDot->SetBrushColor(FLinearColor(0.3f, 0.9f, 1.0f, 0.8f)); // Cyan reticle
		UCanvasPanelSlot* CrossSlot = Root->AddChildToCanvas(CrosshairDot);
		CrossSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
		CrossSlot->SetAlignment(FVector2D(0.5f, 0.5f));
		CrossSlot->SetPosition(FVector2D(0.f, 0.f));
		CrossSlot->SetSize(FVector2D(3.f, 3.f));
	}

	// --- Crosshair arms (top/bottom/left/right lines) ---
	auto MakeCrosshairLine = [&](const FString& Name, FVector2D Pos, FVector2D Size)
	{
		UBorder* Line = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), *Name);
		if (Line)
		{
			Line->SetBrushColor(FLinearColor(0.3f, 0.9f, 1.0f, 0.6f));
			UCanvasPanelSlot* LineSlot = Root->AddChildToCanvas(Line);
			LineSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
			LineSlot->SetAlignment(FVector2D(0.5f, 0.5f));
			LineSlot->SetPosition(Pos);
			LineSlot->SetSize(Size);
		}
	};
	MakeCrosshairLine(TEXT("CrossTop"), FVector2D(0.f, -10.f), FVector2D(1.5f, 8.f));
	MakeCrosshairLine(TEXT("CrossBot"), FVector2D(0.f, 10.f), FVector2D(1.5f, 8.f));
	MakeCrosshairLine(TEXT("CrossLeft"), FVector2D(-10.f, 0.f), FVector2D(8.f, 1.5f));
	MakeCrosshairLine(TEXT("CrossRight"), FVector2D(10.f, 0.f), FVector2D(8.f, 1.5f));

	// --- Team Tickets (top-center, faction colored) ---
	TicketsText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TicketsText"));
	if (TicketsText)
	{
		TicketsText->SetText(FText::FromString(TEXT("UEF 800  \u2022  ARC 800")));
		TicketsText->SetColorAndOpacity(FSlateColor(FLinearColor(0.85f, 0.88f, 0.92f))); // Light gray
		TicketsText->SetShadowOffset(FVector2D(1.f, 1.f));
		TicketsText->SetShadowColorAndOpacity(FLinearColor(0.f, 0.03f, 0.08f));
		FSlateFontInfo Font = TicketsText->GetFont();
		Font.Size = 18;
		TicketsText->SetFont(Font);
		UCanvasPanelSlot* TickSlot = Root->AddChildToCanvas(TicketsText);
		TickSlot->SetAnchors(FAnchors(0.5f, 0.f, 0.5f, 0.f));
		TickSlot->SetAlignment(FVector2D(0.5f, 0.f));
		TickSlot->SetPosition(FVector2D(0.f, 15.f));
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
				// Sci-fi gradient: Cyan > Yellow > Red
				FLinearColor BarColor = Percent > 0.5f
					? FLinearColor::LerpUsingHSV(FLinearColor(0.9f, 0.9f, 0.2f), FLinearColor(0.2f, 0.8f, 1.0f), (Percent - 0.5f) * 2.f)
					: FLinearColor::LerpUsingHSV(FLinearColor(1.0f, 0.15f, 0.1f), FLinearColor(0.9f, 0.9f, 0.2f), Percent * 2.f);
				HealthBar->SetFillColorAndOpacity(BarColor);
			}
			if (HealthText)
			{
				HealthText->SetText(FText::FromString(FString::Printf(TEXT("HP %.0f"), Health->GetHealth())));
			}
		}
	}

	// Update ammo
	if (Character && AmmoText)
	{
		AKBotWeaponBase* Weapon = Character->GetCurrentWeapon();
		if (Weapon)
		{
			AmmoText->SetText(FText::FromString(FString::Printf(TEXT("AMMO %d | %d"),
				Weapon->GetCurrentAmmo(), Weapon->GetReserveAmmo())));
			// Flash cyan when low ammo
			if (Weapon->GetCurrentAmmo() <= 5)
			{
				AmmoText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.3f, 0.2f))); // Red warning
			}
			else
			{
				AmmoText->SetColorAndOpacity(FSlateColor(FLinearColor(0.85f, 0.88f, 0.92f))); // Normal
			}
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
			TicketsText->SetText(FText::FromString(FString::Printf(TEXT("UEF %d  \u2022  ARC %d"),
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
	Entry->SetColorAndOpacity(FSlateColor(FLinearColor(0.75f, 0.8f, 0.88f))); // Light steel
	FSlateFontInfo Font = Entry->GetFont();
	Font.Size = 12;
	Entry->SetFont(Font);
	Entry->SetShadowOffset(FVector2D(1.f, 1.f));
	Entry->SetShadowColorAndOpacity(FLinearColor(0.f, 0.02f, 0.06f));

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
