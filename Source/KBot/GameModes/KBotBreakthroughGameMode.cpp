#include "GameModes/KBotBreakthroughGameMode.h"
#include "GameModes/KBotBreakthroughSector.h"
#include "GameModes/KBotGameStateBase.h"
#include "Player/KBotPlayerState.h"
#include "EngineUtils.h"

AKBotBreakthroughGameMode::AKBotBreakthroughGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AKBotBreakthroughGameMode::BeginPlay()
{
	Super::BeginPlay();

	AttackerTickets = StartingAttackerTickets;

	// Discover all sectors and sort by index
	for (TActorIterator<AKBotBreakthroughSector> It(GetWorld()); It; ++It)
	{
		Sectors.Add(*It);
	}

	Sectors.Sort([](const AKBotBreakthroughSector& A, const AKBotBreakthroughSector& B)
	{
		return A.GetSectorIndex() < B.GetSectorIndex();
	});

	// Bind sector captured events
	for (auto& Sector : Sectors)
	{
		Sector->OnSectorCaptured.AddDynamic(this, &AKBotBreakthroughGameMode::OnSectorCaptured);
	}

	// Activate first sector
	if (Sectors.Num() > 0)
	{
		Sectors[0]->ActivateSector();
		CurrentSectorIndex = 0;
	}
}

void AKBotBreakthroughGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AKBotBreakthroughGameMode::OnPlayerKilled(AController* Killer, AController* Victim)
{
	if (!Victim) return;

	AKBotPlayerState* VictimPS = Victim->GetPlayerState<AKBotPlayerState>();
	if (!VictimPS) return;

	VictimPS->AddDeath();

	// Only attackers (team 0) lose tickets on death
	if (VictimPS->GetTeamID() == 0)
	{
		AttackerTickets -= KillTicketCost;
		if (AttackerTickets <= 0)
		{
			DefendersWin();
			return;
		}
	}

	if (Killer && Killer != Victim)
	{
		AKBotPlayerState* KillerPS = Killer->GetPlayerState<AKBotPlayerState>();
		if (KillerPS)
		{
			KillerPS->AddKill();
		}
	}
}

void AKBotBreakthroughGameMode::OnSectorCaptured(int32 SectorIndex)
{
	// Grant bonus tickets to attackers
	AttackerTickets += TicketBonusPerSector;

	AdvanceToNextSector();
}

void AKBotBreakthroughGameMode::AdvanceToNextSector()
{
	CurrentSectorIndex++;

	if (CurrentSectorIndex >= Sectors.Num())
	{
		// All sectors captured — attackers win
		AttackersWin();
		return;
	}

	// Activate next sector
	Sectors[CurrentSectorIndex]->ActivateSector();
}

void AKBotBreakthroughGameMode::AttackersWin()
{
	AKBotGameStateBase* GS = GetGameState<AKBotGameStateBase>();
	if (GS)
	{
		GS->EndMatch(0); // Team 0 (attackers) win
	}
}

void AKBotBreakthroughGameMode::DefendersWin()
{
	AKBotGameStateBase* GS = GetGameState<AKBotGameStateBase>();
	if (GS)
	{
		GS->EndMatch(1); // Team 1 (defenders) win
	}
}
