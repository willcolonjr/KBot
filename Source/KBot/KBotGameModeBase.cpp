#include "KBotGameModeBase.h"
#include "Player/KBotCharacter.h"
#include "Player/KBotPlayerController.h"
#include "GameModes/KBotGameStateBase.h"
#include "Player/KBotPlayerState.h"
#include "Weapons/KBotAssaultRifle.h"
#include "GameModes/KBotConquestGameMode.h"
#include "GameModes/KBotBreakthroughGameMode.h"
#include "AI/KBotAIController.h"

AKBotGameModeBase::AKBotGameModeBase()
{
	DefaultPawnClass = AKBotCharacter::StaticClass();
	PlayerControllerClass = AKBotPlayerController::StaticClass();
	GameStateClass = AKBotGameStateBase::StaticClass();
	PlayerStateClass = AKBotPlayerState::StaticClass();
	DefaultWeaponClass = AKBotAssaultRifle::StaticClass();
}

void AKBotGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	SpawnBots();
}

void AKBotGameModeBase::RestartPlayer(AController* NewPlayer)
{
	Super::RestartPlayer(NewPlayer);

	if (!NewPlayer) return;

	AKBotCharacter* Character = Cast<AKBotCharacter>(NewPlayer->GetPawn());
	if (Character && DefaultWeaponClass)
	{
		Character->EquipWeapon(DefaultWeaponClass);
	}
}

void AKBotGameModeBase::HandlePlayerDeath(AController* VictimController, AController* KillerController)
{
	// Route to subclass OnPlayerKilled if available
	if (AKBotConquestGameMode* Conquest = Cast<AKBotConquestGameMode>(this))
	{
		Conquest->OnPlayerKilled(KillerController, VictimController);
	}
	else if (AKBotBreakthroughGameMode* Breakthrough = Cast<AKBotBreakthroughGameMode>(this))
	{
		Breakthrough->OnPlayerKilled(KillerController, VictimController);
	}

	// Notify the victim's client
	if (AKBotPlayerController* VictimPC = Cast<AKBotPlayerController>(VictimController))
	{
		VictimPC->Client_OnDeath();
	}

	// Destroy the pawn after a short delay
	FTimerHandle DestroyTimer;
	TWeakObjectPtr<AController> WeakVictim = VictimController;
	GetWorldTimerManager().SetTimer(DestroyTimer, [this, WeakVictim]()
	{
		if (WeakVictim.IsValid())
		{
			DestroyPlayerPawn(WeakVictim.Get());
		}
	}, 2.f, false);
}

void AKBotGameModeBase::DestroyPlayerPawn(AController* Controller)
{
	if (!Controller) return;

	APawn* Pawn = Controller->GetPawn();
	if (Pawn)
	{
		Controller->UnPossess();
		Pawn->Destroy();
	}

	// Respawn bots after a delay
	if (Cast<AKBotAIController>(Controller))
	{
		FTimerHandle RespawnTimer;
		TWeakObjectPtr<AController> WeakController = Controller;
		GetWorldTimerManager().SetTimer(RespawnTimer, [this, WeakController]()
		{
			if (WeakController.IsValid())
			{
				RestartPlayer(WeakController.Get());
			}
		}, RespawnDelay, false);
	}
}

void AKBotGameModeBase::SpawnBots()
{
	UWorld* World = GetWorld();
	if (!World) return;

	for (int32 TeamID = 0; TeamID < 2; TeamID++)
	{
		for (int32 i = 0; i < BotsPerTeam; i++)
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

			AKBotAIController* BotController = World->SpawnActor<AKBotAIController>(
				AKBotAIController::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

			if (BotController)
			{
				AKBotPlayerState* PS = BotController->GetPlayerState<AKBotPlayerState>();
				if (PS)
				{
					PS->SetTeamID(TeamID);
					PS->SetPlayerName(FString::Printf(TEXT("Bot_%d_%d"), TeamID, i));
				}

				RestartPlayer(BotController);
			}
		}
	}
}
