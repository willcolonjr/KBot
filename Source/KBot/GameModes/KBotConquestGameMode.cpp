#include "GameModes/KBotConquestGameMode.h"
#include "GameModes/KBotCapturePoint.h"
#include "GameModes/KBotGameStateBase.h"
#include "Player/KBotPlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"

AKBotConquestGameMode::AKBotConquestGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AKBotConquestGameMode::BeginPlay()
{
	Super::BeginPlay();

	// Initialize team tickets
	TeamTickets.Add(0, StartingTickets);
	TeamTickets.Add(1, StartingTickets);
	SyncTicketsToGameState();

	// Find all capture points in level
	for (TActorIterator<AKBotCapturePoint> It(GetWorld()); It; ++It)
	{
		CapturePoints.Add(*It);
	}

	// Start ticket bleed timer
	GetWorldTimerManager().SetTimer(TicketBleedTimer, this,
		&AKBotConquestGameMode::TicketBleed, TicketBleedInterval, true);
}

void AKBotConquestGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

int32 AKBotConquestGameMode::GetTeamTickets(int32 TeamID) const
{
	const int32* Tickets = TeamTickets.Find(TeamID);
	return Tickets ? *Tickets : 0;
}

void AKBotConquestGameMode::OnPlayerKilled(AController* Killer, AController* Victim)
{
	if (!Victim) return;

	AKBotPlayerState* VictimPS = Victim->GetPlayerState<AKBotPlayerState>();
	if (!VictimPS) return;

	int32 VictimTeam = VictimPS->GetTeamID();
	if (TeamTickets.Contains(VictimTeam))
	{
		TeamTickets[VictimTeam] -= KillTicketCost;
		SyncTicketsToGameState();
	}

	VictimPS->AddDeath();

	if (Killer && Killer != Victim)
	{
		AKBotPlayerState* KillerPS = Killer->GetPlayerState<AKBotPlayerState>();
		if (KillerPS)
		{
			KillerPS->AddKill();
		}
	}

	CheckWinCondition();
}

void AKBotConquestGameMode::OnCapturePointTaken(AKBotCapturePoint* Point, int32 NewTeamID)
{
	// Update game state for UI
	AKBotGameStateBase* GS = GetGameState<AKBotGameStateBase>();
	if (GS)
	{
		GS->OnCapturePointUpdated(Point);
	}
}

void AKBotConquestGameMode::TicketBleed()
{
	int32 Team0Points = CountCapturedPoints(0);
	int32 Team1Points = CountCapturedPoints(1);
	int32 TotalPoints = CapturePoints.Num();

	if (TotalPoints == 0) return;

	// Team with fewer points bleeds tickets
	bool bChanged = false;
	if (Team0Points < Team1Points && TeamTickets.Contains(0))
	{
		int32 Diff = Team1Points - Team0Points;
		TeamTickets[0] -= TicketBleedAmount * Diff;
		bChanged = true;
	}
	else if (Team1Points < Team0Points && TeamTickets.Contains(1))
	{
		int32 Diff = Team0Points - Team1Points;
		TeamTickets[1] -= TicketBleedAmount * Diff;
		bChanged = true;
	}

	if (bChanged) SyncTicketsToGameState();
	CheckWinCondition();
}

void AKBotConquestGameMode::CheckWinCondition()
{
	for (auto& Pair : TeamTickets)
	{
		if (Pair.Value <= 0)
		{
			int32 LosingTeam = Pair.Key;
			int32 WinningTeam = (LosingTeam == 0) ? 1 : 0;

			AKBotGameStateBase* GS = GetGameState<AKBotGameStateBase>();
			if (GS)
			{
				GS->EndMatch(WinningTeam);
			}
			break;
		}
	}
}

void AKBotConquestGameMode::SyncTicketsToGameState()
{
	AKBotGameStateBase* GS = GetGameState<AKBotGameStateBase>();
	if (GS)
	{
		GS->SetTeamTickets(0, GetTeamTickets(0));
		GS->SetTeamTickets(1, GetTeamTickets(1));
	}
}

int32 AKBotConquestGameMode::CountCapturedPoints(int32 TeamID) const
{
	int32 Count = 0;
	for (const auto& Point : CapturePoints)
	{
		if (Point && Point->GetOwningTeam() == TeamID)
		{
			Count++;
		}
	}
	return Count;
}
