#include "Player/KBotPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/GameModeBase.h"
#include "UI/KBotHUDWidget.h"
#include "UI/KBotDeployWidget.h"
#include "UI/KBotMinimapWidget.h"
#include "UI/KBotScoreboardWidget.h"

AKBotPlayerController::AKBotPlayerController()
{
	HUDWidgetClass = UKBotHUDWidget::StaticClass();
	DeployScreenClass = UKBotDeployWidget::StaticClass();
}

void AKBotPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		if (HUDWidgetClass)
		{
			HUDWidget = CreateWidget<UUserWidget>(this, HUDWidgetClass);
			if (HUDWidget)
			{
				HUDWidget->AddToViewport();
			}
		}

		MinimapWidget = CreateWidget<UUserWidget>(this, UKBotMinimapWidget::StaticClass());
		if (MinimapWidget)
		{
			MinimapWidget->AddToViewport(5);
		}

		OpenDeployScreen();
	}
}

void AKBotPlayerController::RequestRespawn()
{
	if (HasAuthority())
	{
		if (AGameModeBase* GM = GetWorld()->GetAuthGameMode())
		{
			GM->RestartPlayer(this);
		}
	}
}

void AKBotPlayerController::OpenDeployScreen()
{
	if (!IsLocalController()) return;

	if (DeployScreenWidget)
	{
		DeployScreenWidget->SetVisibility(ESlateVisibility::Visible);
	}
	else if (DeployScreenClass)
	{
		DeployScreenWidget = CreateWidget<UUserWidget>(this, DeployScreenClass);
		if (DeployScreenWidget)
		{
			DeployScreenWidget->AddToViewport(10);
		}
	}

	if (!DeployScreenWidget) return;

	SetShowMouseCursor(true);
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(DeployScreenWidget->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);
}

void AKBotPlayerController::CloseDeployScreen()
{
	if (DeployScreenWidget)
	{
		DeployScreenWidget->RemoveFromParent();
		DeployScreenWidget = nullptr;
	}

	SetShowMouseCursor(false);
	SetInputMode(FInputModeGameOnly());
}

void AKBotPlayerController::Server_RequestSquadSpawn_Implementation(int32 SquadMateIndex)
{
	// Find squad mate and spawn near them
}

void AKBotPlayerController::Client_ShowKillFeed_Implementation(const FString& KillerName, const FString& VictimName, const FString& WeaponName)
{
	UKBotHUDWidget* KBotHUD = Cast<UKBotHUDWidget>(HUDWidget);
	if (KBotHUD)
	{
		KBotHUD->AddKillFeedEntry(KillerName, VictimName, WeaponName);
	}
}

void AKBotPlayerController::Client_OnDeath_Implementation()
{
	FTimerHandle RespawnTimer;
	GetWorldTimerManager().SetTimer(RespawnTimer, [this]()
	{
		OpenDeployScreen();
	}, 3.f, false);
}

void AKBotPlayerController::ShowScoreboard()
{
	if (!IsLocalController()) return;

	if (!ScoreboardWidget)
	{
		ScoreboardWidget = CreateWidget<UUserWidget>(this, UKBotScoreboardWidget::StaticClass());
	}

	if (ScoreboardWidget && !bScoreboardVisible)
	{
		ScoreboardWidget->AddToViewport(20);
		bScoreboardVisible = true;
	}
}

void AKBotPlayerController::HideScoreboard()
{
	if (ScoreboardWidget && bScoreboardVisible)
	{
		ScoreboardWidget->RemoveFromParent();
		bScoreboardVisible = false;
	}
}
