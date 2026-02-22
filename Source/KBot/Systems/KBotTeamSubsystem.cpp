#include "Systems/KBotTeamSubsystem.h"
#include "Player/KBotPlayerState.h"

int32 UKBotTeamSubsystem::AssignTeam(AKBotPlayerState* Player)
{
	if (!Player) return -1;

	// Auto-balance: assign to team with fewer players
	int32 Team0Count = GetTeamPlayerCount(0);
	int32 Team1Count = GetTeamPlayerCount(1);
	int32 AssignedTeam = (Team0Count <= Team1Count) ? 0 : 1;

	if (!Teams.Contains(AssignedTeam))
	{
		Teams.Add(AssignedTeam, TArray<TObjectPtr<AKBotPlayerState>>());
	}
	Teams[AssignedTeam].Add(Player);
	Player->SetTeamID(AssignedTeam);

	return AssignedTeam;
}

int32 UKBotTeamSubsystem::GetTeamPlayerCount(int32 TeamID) const
{
	const auto* TeamPlayers = Teams.Find(TeamID);
	return TeamPlayers ? TeamPlayers->Num() : 0;
}

bool UKBotTeamSubsystem::AreAllies(const AKBotPlayerState* A, const AKBotPlayerState* B) const
{
	if (!A || !B) return false;
	return A->GetTeamID() == B->GetTeamID();
}

bool UKBotTeamSubsystem::AreEnemies(const AKBotPlayerState* A, const AKBotPlayerState* B) const
{
	if (!A || !B) return false;
	return A->GetTeamID() != B->GetTeamID();
}
