#include "Systems/KBotSquadSubsystem.h"
#include "Player/KBotPlayerState.h"

const TArray<FString> UKBotSquadSubsystem::SquadNames = {
	TEXT("Alpha"), TEXT("Bravo"), TEXT("Charlie"), TEXT("Delta"),
	TEXT("Echo"), TEXT("Foxtrot"), TEXT("Golf"), TEXT("Hotel"),
	TEXT("India"), TEXT("Juliet"), TEXT("Kilo"), TEXT("Lima")
};

void UKBotSquadSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	NextSquadID = 0;
}

int32 UKBotSquadSubsystem::CreateSquad(int32 TeamID, AKBotPlayerState* Leader)
{
	if (!Leader) return -1;

	FSquadInfo NewSquad;
	NewSquad.SquadID = NextSquadID++;
	NewSquad.TeamID = TeamID;
	NewSquad.SquadName = SquadNames[NewSquad.SquadID % SquadNames.Num()];
	NewSquad.Leader = Leader;
	NewSquad.Members.Add(Leader);
	Leader->SetSquadID(NewSquad.SquadID);

	AllSquads.Add(NewSquad);
	return NewSquad.SquadID;
}

bool UKBotSquadSubsystem::JoinSquad(int32 SquadID, AKBotPlayerState* Player)
{
	if (!Player) return false;

	for (auto& Squad : AllSquads)
	{
		if (Squad.SquadID == SquadID)
		{
			if (Squad.bIsLocked || Squad.Members.Num() >= FSquadInfo::MaxMembers)
				return false;
			if (Squad.TeamID != Player->GetTeamID())
				return false;

			Squad.Members.Add(Player);
			Player->SetSquadID(SquadID);
			return true;
		}
	}
	return false;
}

void UKBotSquadSubsystem::LeaveSquad(AKBotPlayerState* Player)
{
	if (!Player) return;

	int32 SquadID = Player->GetSquadID();
	for (int32 i = AllSquads.Num() - 1; i >= 0; i--)
	{
		if (AllSquads[i].SquadID == SquadID)
		{
			AllSquads[i].Members.Remove(Player);
			Player->SetSquadID(-1);

			if (AllSquads[i].Members.Num() == 0)
			{
				AllSquads.RemoveAt(i);
			}
			else if (AllSquads[i].Leader == Player)
			{
				AllSquads[i].Leader = AllSquads[i].Members[0];
			}
			break;
		}
	}
}

void UKBotSquadSubsystem::SetSquadLocked(int32 SquadID, bool bLocked)
{
	for (auto& Squad : AllSquads)
	{
		if (Squad.SquadID == SquadID)
		{
			Squad.bIsLocked = bLocked;
			break;
		}
	}
}

TArray<FSquadInfo> UKBotSquadSubsystem::GetSquadsForTeam(int32 TeamID) const
{
	TArray<FSquadInfo> Result;
	for (const auto& Squad : AllSquads)
	{
		if (Squad.TeamID == TeamID)
		{
			Result.Add(Squad);
		}
	}
	return Result;
}

FSquadInfo UKBotSquadSubsystem::GetSquadInfo(int32 SquadID) const
{
	for (const auto& Squad : AllSquads)
	{
		if (Squad.SquadID == SquadID)
		{
			return Squad;
		}
	}
	return FSquadInfo();
}

void UKBotSquadSubsystem::SendSquadOrder(int32 SquadID, FVector Location, FString OrderType)
{
	// Notify all squad members of the order via their controllers
}

AKBotPlayerState* UKBotSquadSubsystem::GetBestSpawnTarget(int32 SquadID) const
{
	for (const auto& Squad : AllSquads)
	{
		if (Squad.SquadID != SquadID) continue;

		for (const auto& Member : Squad.Members)
		{
			if (Member && Member->GetPawn() && !Member->GetPawn()->IsActorBeingDestroyed())
			{
				return Member;
			}
		}
	}
	return nullptr;
}
