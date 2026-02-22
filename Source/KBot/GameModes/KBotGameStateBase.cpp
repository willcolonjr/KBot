#include "GameModes/KBotGameStateBase.h"
#include "GameModes/KBotCapturePoint.h"
#include "Net/UnrealNetwork.h"

AKBotGameStateBase::AKBotGameStateBase()
{
	Team0Tickets = 0;
	Team1Tickets = 0;
	MatchTimeRemaining = 1800.f; // 30 minutes
	bMatchOver = false;
	WinningTeamID = -1;
}

void AKBotGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AKBotGameStateBase, Team0Tickets);
	DOREPLIFETIME(AKBotGameStateBase, Team1Tickets);
	DOREPLIFETIME(AKBotGameStateBase, MatchTimeRemaining);
	DOREPLIFETIME(AKBotGameStateBase, bMatchOver);
	DOREPLIFETIME(AKBotGameStateBase, WinningTeamID);
	DOREPLIFETIME(AKBotGameStateBase, CapturePointInfos);
}

void AKBotGameStateBase::SetTeamTickets(int32 TeamID, int32 Tickets)
{
	if (TeamID == 0) Team0Tickets = Tickets;
	else if (TeamID == 1) Team1Tickets = Tickets;
}

void AKBotGameStateBase::OnCapturePointUpdated(AKBotCapturePoint* Point)
{
	if (!Point) return;

	// Update or add capture point info
	bool bFound = false;
	for (auto& Info : CapturePointInfos)
	{
		if (Info.PointName == Point->GetPointName())
		{
			Info.OwningTeam = Point->GetOwningTeam();
			Info.CaptureProgress = Point->GetCaptureProgress();
			bFound = true;
			break;
		}
	}

	if (!bFound)
	{
		FCapturePointInfo NewInfo;
		NewInfo.PointName = Point->GetPointName();
		NewInfo.OwningTeam = Point->GetOwningTeam();
		NewInfo.CaptureProgress = Point->GetCaptureProgress();
		CapturePointInfos.Add(NewInfo);
	}
}

void AKBotGameStateBase::EndMatch(int32 WinningTeam)
{
	bMatchOver = true;
	WinningTeamID = WinningTeam;
}
