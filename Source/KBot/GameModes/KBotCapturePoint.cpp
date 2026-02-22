#include "GameModes/KBotCapturePoint.h"
#include "Components/SphereComponent.h"
#include "Player/KBotPlayerState.h"
#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"

AKBotCapturePoint::AKBotCapturePoint()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	CaptureZone = CreateDefaultSubobject<USphereComponent>(TEXT("CaptureZone"));
	CaptureZone->InitSphereRadius(CaptureRadius);
	CaptureZone->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	CaptureZone->SetGenerateOverlapEvents(true);
	RootComponent = CaptureZone;
}

void AKBotCapturePoint::BeginPlay()
{
	Super::BeginPlay();
	CaptureZone->OnComponentBeginOverlap.AddDynamic(this, &AKBotCapturePoint::OnOverlapBegin);
	CaptureZone->OnComponentEndOverlap.AddDynamic(this, &AKBotCapturePoint::OnOverlapEnd);
}

void AKBotCapturePoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (HasAuthority())
	{
		UpdateCapture(DeltaTime);
	}
}

void AKBotCapturePoint::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AKBotCapturePoint, OwningTeam);
	DOREPLIFETIME(AKBotCapturePoint, CaptureProgress);
	DOREPLIFETIME(AKBotCapturePoint, CapturingTeam);
}

void AKBotCapturePoint::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* Other,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Hit)
{
	if (Cast<ACharacter>(Other))
	{
		OverlappingActors.AddUnique(Other);
	}
}

void AKBotCapturePoint::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* Other,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	OverlappingActors.Remove(Other);
}

void AKBotCapturePoint::UpdateCapture(float DeltaTime)
{
	int32 Team0Count = CountPlayersInZone(0);
	int32 Team1Count = CountPlayersInZone(1);

	if (Team0Count > 0 && Team1Count == 0)
	{
		// Team 0 capturing
		if (OwningTeam == 0) return; // Already owned

		if (CapturingTeam != 0)
		{
			// Neutralize first
			CaptureProgress -= CaptureSpeed * Team0Count * DeltaTime;
			if (CaptureProgress <= 0.f)
			{
				CaptureProgress = 0.f;
				CapturingTeam = 0;
				OwningTeam = -1;
			}
		}
		else
		{
			CaptureProgress += CaptureSpeed * Team0Count * DeltaTime;
			if (CaptureProgress >= 100.f)
			{
				CaptureProgress = 100.f;
				OwningTeam = 0;
				OnCaptureStateChanged.Broadcast(0, CaptureProgress);
			}
		}
	}
	else if (Team1Count > 0 && Team0Count == 0)
	{
		if (OwningTeam == 1) return;

		if (CapturingTeam != 1)
		{
			CaptureProgress -= CaptureSpeed * Team1Count * DeltaTime;
			if (CaptureProgress <= 0.f)
			{
				CaptureProgress = 0.f;
				CapturingTeam = 1;
				OwningTeam = -1;
			}
		}
		else
		{
			CaptureProgress += CaptureSpeed * Team1Count * DeltaTime;
			if (CaptureProgress >= 100.f)
			{
				CaptureProgress = 100.f;
				OwningTeam = 1;
				OnCaptureStateChanged.Broadcast(1, CaptureProgress);
			}
		}
	}
	// Contested: both teams present — no progress
}

int32 AKBotCapturePoint::CountPlayersInZone(int32 TeamID) const
{
	int32 Count = 0;
	for (const auto& Actor : OverlappingActors)
	{
		ACharacter* Char = Cast<ACharacter>(Actor);
		if (!Char || !Char->GetController()) continue;

		AKBotPlayerState* PS = Char->GetController()->GetPlayerState<AKBotPlayerState>();
		if (PS && PS->GetTeamID() == TeamID)
		{
			Count++;
		}
	}
	return Count;
}
