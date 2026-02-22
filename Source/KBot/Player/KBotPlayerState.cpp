#include "Player/KBotPlayerState.h"
#include "Net/UnrealNetwork.h"

AKBotPlayerState::AKBotPlayerState()
{
	Kills = 0;
	Deaths = 0;
	Assists = 0;
	SquadID = -1;
	TeamID = 0;
}

void AKBotPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AKBotPlayerState, Kills);
	DOREPLIFETIME(AKBotPlayerState, Deaths);
	DOREPLIFETIME(AKBotPlayerState, Assists);
	DOREPLIFETIME(AKBotPlayerState, SquadID);
	DOREPLIFETIME(AKBotPlayerState, TeamID);
}
