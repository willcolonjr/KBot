#include "UI/KBotMinimapWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Border.h"
#include "Player/KBotPlayerState.h"
#include "GameModes/KBotCapturePoint.h"
#include "EngineUtils.h"

void UKBotMinimapWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (!WidgetTree) return;
	if (WidgetTree->RootWidget) return;

	UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("MinimapRoot"));
	if (!Root) return;
	WidgetTree->RootWidget = Root;

	// Background (dark navy holographic radar)
	MapBackground = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("MapBG"));
	if (MapBackground)
	{
		MapBackground->SetBrushColor(FLinearColor(0.01f, 0.03f, 0.08f, 0.75f));
		UCanvasPanelSlot* BGSlot = Root->AddChildToCanvas(MapBackground);
		BGSlot->SetAnchors(FAnchors(1.f, 0.f, 1.f, 0.f));
		BGSlot->SetPosition(FVector2D(-MinimapSize - 20.f, 60.f));
		BGSlot->SetSize(FVector2D(MinimapSize, MinimapSize));
	}

	// Inner canvas for minimap elements
	MinimapCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("MinimapCanvas"));
	if (MinimapCanvas)
	{
		UCanvasPanelSlot* CanvasSlot = Root->AddChildToCanvas(MinimapCanvas);
		CanvasSlot->SetAnchors(FAnchors(1.f, 0.f, 1.f, 0.f));
		CanvasSlot->SetPosition(FVector2D(-MinimapSize - 20.f, 60.f));
		CanvasSlot->SetSize(FVector2D(MinimapSize, MinimapSize));
	}

	// Player arrow (center dot — bright cyan)
	PlayerArrow = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("PlayerDot"));
	if (PlayerArrow && MinimapCanvas)
	{
		PlayerArrow->SetBrushColor(FLinearColor(0.3f, 0.9f, 1.0f));
		UCanvasPanelSlot* ArrowSlot = MinimapCanvas->AddChildToCanvas(PlayerArrow);
		ArrowSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
		ArrowSlot->SetAlignment(FVector2D(0.5f, 0.5f));
		ArrowSlot->SetPosition(FVector2D(0.f, 0.f));
		ArrowSlot->SetSize(FVector2D(6.f, 6.f));
	}

	// Pre-create teammate dots (max 16)
	for (int32 i = 0; i < 16; i++)
	{
		UBorder* Dot = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), *FString::Printf(TEXT("TeamDot_%d"), i));
		if (Dot && MinimapCanvas)
		{
			Dot->SetBrushColor(FLinearColor(0.2f, 0.7f, 1.0f)); // Friendly cyan
			Dot->SetVisibility(ESlateVisibility::Collapsed);
			UCanvasPanelSlot* DotSlot = MinimapCanvas->AddChildToCanvas(Dot);
			DotSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
			DotSlot->SetAlignment(FVector2D(0.5f, 0.5f));
			DotSlot->SetPosition(FVector2D(0.f, 0.f));
			DotSlot->SetSize(FVector2D(4.f, 4.f));
			TeammateDots.Add(Dot);
		}
	}

	// Pre-create objective dots (max 8)
	for (int32 i = 0; i < 8; i++)
	{
		UBorder* Dot = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), *FString::Printf(TEXT("ObjDot_%d"), i));
		if (Dot && MinimapCanvas)
		{
			Dot->SetBrushColor(FLinearColor(0.9f, 0.75f, 0.2f)); // Gold objectives
			Dot->SetVisibility(ESlateVisibility::Collapsed);
			UCanvasPanelSlot* ObjSlot = MinimapCanvas->AddChildToCanvas(Dot);
			ObjSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
			ObjSlot->SetAlignment(FVector2D(0.5f, 0.5f));
			ObjSlot->SetPosition(FVector2D(0.f, 0.f));
			ObjSlot->SetSize(FVector2D(8.f, 8.f));
			ObjectiveDots.Add(Dot);
		}
	}
}

void UKBotMinimapWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	UpdateMinimap();
}

FVector2D UKBotMinimapWidget::WorldToMinimap(const FVector& WorldPos, const FVector& PlayerPos, float PlayerYaw) const
{
	FVector Offset = WorldPos - PlayerPos;

	// Rotate by negative player yaw so map rotates with player
	float Rad = FMath::DegreesToRadians(-PlayerYaw);
	float RotX = Offset.X * FMath::Cos(Rad) - Offset.Y * FMath::Sin(Rad);
	float RotY = Offset.X * FMath::Sin(Rad) + Offset.Y * FMath::Cos(Rad);

	// Scale to minimap coordinates
	float MapScale = (MinimapSize * 0.5f) / MinimapWorldRange;
	return FVector2D(RotY * MapScale, -RotX * MapScale);
}

void UKBotMinimapWidget::UpdateMinimap()
{
	APlayerController* PC = GetOwningPlayer();
	if (!PC || !PC->GetPawn()) return;

	FVector PlayerPos = PC->GetPawn()->GetActorLocation();
	float PlayerYaw = PC->GetControlRotation().Yaw;

	int32 MyTeam = -1;
	if (AKBotPlayerState* PS = PC->GetPlayerState<AKBotPlayerState>())
	{
		MyTeam = PS->GetTeamID();
	}

	// Update teammate dots
	int32 DotIndex = 0;
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* OtherPC = It->Get();
		if (!OtherPC || OtherPC == PC || !OtherPC->GetPawn()) continue;

		AKBotPlayerState* OtherPS = OtherPC->GetPlayerState<AKBotPlayerState>();
		if (!OtherPS || OtherPS->GetTeamID() != MyTeam) continue;

		if (DotIndex < TeammateDots.Num())
		{
			FVector2D MapPos = WorldToMinimap(OtherPC->GetPawn()->GetActorLocation(), PlayerPos, PlayerYaw);
			float HalfSize = MinimapSize * 0.5f;

			if (FMath::Abs(MapPos.X) < HalfSize && FMath::Abs(MapPos.Y) < HalfSize)
			{
				TeammateDots[DotIndex]->SetVisibility(ESlateVisibility::HitTestInvisible);
				if (UCanvasPanelSlot* DotSlot = Cast<UCanvasPanelSlot>(TeammateDots[DotIndex]->Slot))
				{
					DotSlot->SetPosition(MapPos);
				}
			}
			else
			{
				TeammateDots[DotIndex]->SetVisibility(ESlateVisibility::Collapsed);
			}
			DotIndex++;
		}
	}

	// Also show AI teammates
	for (TActorIterator<APawn> It(GetWorld()); It; ++It)
	{
		APawn* Other = *It;
		if (!Other || Other == PC->GetPawn() || !Other->GetController()) continue;
		if (Cast<APlayerController>(Other->GetController())) continue; // Already handled above

		AKBotPlayerState* OtherPS = Other->GetController()->GetPlayerState<AKBotPlayerState>();
		if (!OtherPS || OtherPS->GetTeamID() != MyTeam) continue;

		if (DotIndex < TeammateDots.Num())
		{
			FVector2D MapPos = WorldToMinimap(Other->GetActorLocation(), PlayerPos, PlayerYaw);
			float HalfSize = MinimapSize * 0.5f;

			if (FMath::Abs(MapPos.X) < HalfSize && FMath::Abs(MapPos.Y) < HalfSize)
			{
				TeammateDots[DotIndex]->SetVisibility(ESlateVisibility::HitTestInvisible);
				if (UCanvasPanelSlot* DotSlot = Cast<UCanvasPanelSlot>(TeammateDots[DotIndex]->Slot))
				{
					DotSlot->SetPosition(MapPos);
				}
			}
			else
			{
				TeammateDots[DotIndex]->SetVisibility(ESlateVisibility::Collapsed);
			}
			DotIndex++;
		}
	}

	// Hide unused dots
	for (int32 i = DotIndex; i < TeammateDots.Num(); i++)
	{
		TeammateDots[i]->SetVisibility(ESlateVisibility::Collapsed);
	}

	// Update objective dots (capture points)
	int32 ObjIndex = 0;
	for (TActorIterator<AKBotCapturePoint> It(GetWorld()); It; ++It)
	{
		if (ObjIndex < ObjectiveDots.Num())
		{
			FVector2D MapPos = WorldToMinimap(It->GetActorLocation(), PlayerPos, PlayerYaw);
			float HalfSize = MinimapSize * 0.5f;

			if (FMath::Abs(MapPos.X) < HalfSize && FMath::Abs(MapPos.Y) < HalfSize)
			{
				ObjectiveDots[ObjIndex]->SetVisibility(ESlateVisibility::HitTestInvisible);
				if (UCanvasPanelSlot* ObjSlot = Cast<UCanvasPanelSlot>(ObjectiveDots[ObjIndex]->Slot))
				{
					ObjSlot->SetPosition(MapPos);
				}
			}
			else
			{
				ObjectiveDots[ObjIndex]->SetVisibility(ESlateVisibility::Collapsed);
			}
			ObjIndex++;
		}
	}

	// Hide unused objective dots
	for (int32 i = ObjIndex; i < ObjectiveDots.Num(); i++)
	{
		ObjectiveDots[i]->SetVisibility(ESlateVisibility::Collapsed);
	}
}
