#include "GameModes/KBotBreakthroughSector.h"
#include "GameModes/KBotCapturePoint.h"
#include "Net/UnrealNetwork.h"

AKBotBreakthroughSector::AKBotBreakthroughSector()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
}

void AKBotBreakthroughSector::BeginPlay()
{
	Super::BeginPlay();
}

void AKBotBreakthroughSector::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (HasAuthority() && bIsActive && !bIsCaptured)
	{
		CheckSectorCaptured();
	}
}

void AKBotBreakthroughSector::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AKBotBreakthroughSector, bIsActive);
	DOREPLIFETIME(AKBotBreakthroughSector, bIsCaptured);
}

int32 AKBotBreakthroughSector::GetObjectivesCaptured() const
{
	int32 Count = 0;
	for (const auto& Obj : Objectives)
	{
		if (Obj && Obj->GetOwningTeam() == 0) // Attackers are team 0
		{
			Count++;
		}
	}
	return Count;
}

void AKBotBreakthroughSector::ActivateSector()
{
	bIsActive = true;
}

void AKBotBreakthroughSector::DeactivateSector()
{
	bIsActive = false;
}

void AKBotBreakthroughSector::CheckSectorCaptured()
{
	if (GetObjectivesCaptured() >= Objectives.Num() && Objectives.Num() > 0)
	{
		bIsCaptured = true;
		bIsActive = false;
		OnSectorCaptured.Broadcast(SectorIndex);
	}
}
