#include "AI/KBotAIController.h"
#include "Player/KBotCharacter.h"
#include "Player/KBotPlayerState.h"
#include "Systems/KBotHealthComponent.h"
#include "GameModes/KBotCapturePoint.h"
#include "NavigationSystem.h"
#include "EngineUtils.h"

AKBotAIController::AKBotAIController()
{
	PrimaryActorTick.bCanEverTick = true;
	bWantsPlayerState = true;
}

void AKBotAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	CurrentObjectiveLocation = InPawn->GetActorLocation();
}

void AKBotAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	APawn* MyPawn = GetPawn();
	if (!MyPawn) return;

	UKBotHealthComponent* Health = MyPawn->FindComponentByClass<UKBotHealthComponent>();
	if (Health && !Health->IsAlive()) return;

	// Look for enemies
	APawn* Enemy = FindNearestEnemy();

	if (Enemy)
	{
		CurrentTarget = Enemy;
		CurrentState = EBotState::Combat;
		UpdateCombat(DeltaTime);
	}
	else
	{
		CurrentTarget = nullptr;
		CurrentState = EBotState::MovingToObjective;
		UpdateMovement(DeltaTime);
	}
}

APawn* AKBotAIController::FindNearestEnemy() const
{
	APawn* MyPawn = GetPawn();
	if (!MyPawn) return nullptr;

	int32 MyTeam = GetTeamID();
	APawn* Nearest = nullptr;
	float NearestDist = SightRange;

	for (TActorIterator<APawn> It(GetWorld()); It; ++It)
	{
		APawn* Other = *It;
		if (Other == MyPawn) continue;
		if (!Other->GetController()) continue;

		// Check team
		AKBotPlayerState* OtherPS = Other->GetController()->GetPlayerState<AKBotPlayerState>();
		if (!OtherPS || OtherPS->GetTeamID() == MyTeam) continue;

		// Check alive
		UKBotHealthComponent* OtherHealth = Other->FindComponentByClass<UKBotHealthComponent>();
		if (OtherHealth && !OtherHealth->IsAlive()) continue;

		float Dist = FVector::Dist(MyPawn->GetActorLocation(), Other->GetActorLocation());
		if (Dist < NearestDist)
		{
			// Line of sight check
			FHitResult Hit;
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(MyPawn);
			FVector EyeLocation = MyPawn->GetActorLocation() + FVector(0, 0, 64.f);
			FVector TargetLocation = Other->GetActorLocation() + FVector(0, 0, 64.f);

			if (!GetWorld()->LineTraceSingleByChannel(Hit, EyeLocation, TargetLocation, ECC_Visibility, Params)
				|| Hit.GetActor() == Other)
			{
				NearestDist = Dist;
				Nearest = Other;
			}
		}
	}

	return Nearest;
}

FVector AKBotAIController::FindRandomObjective() const
{
	// Try to find a capture point to move toward
	TArray<AKBotCapturePoint*> Points;
	for (TActorIterator<AKBotCapturePoint> It(GetWorld()); It; ++It)
	{
		Points.Add(*It);
	}

	if (Points.Num() > 0)
	{
		int32 Index = FMath::RandRange(0, Points.Num() - 1);
		return Points[Index]->GetActorLocation();
	}

	// Fallback: random nearby point
	APawn* MyPawn = GetPawn();
	if (MyPawn)
	{
		FVector RandomDir = FMath::VRand();
		RandomDir.Z = 0;
		return MyPawn->GetActorLocation() + RandomDir * FMath::RandRange(1000.f, 5000.f);
	}

	return FVector::ZeroVector;
}

void AKBotAIController::UpdateCombat(float DeltaTime)
{
	APawn* MyPawn = GetPawn();
	if (!MyPawn || !CurrentTarget.IsValid()) return;

	FVector TargetLocation = CurrentTarget->GetActorLocation() + FVector(0, 0, 64.f);
	FVector MyLocation = MyPawn->GetActorLocation();
	float Distance = FVector::Dist(MyLocation, TargetLocation);

	// Rotate toward target
	FVector Dir = (TargetLocation - MyLocation).GetSafeNormal();
	FRotator DesiredRot = Dir.Rotation();

	// Add some inaccuracy
	DesiredRot.Pitch += FMath::RandRange(-AccuracyDeviation, AccuracyDeviation);
	DesiredRot.Yaw += FMath::RandRange(-AccuracyDeviation, AccuracyDeviation);

	SetControlRotation(FMath::RInterpTo(GetControlRotation(), DesiredRot, DeltaTime, 8.f));

	// Fire if in range and roughly facing target
	if (Distance <= FireRange)
	{
		float AngleDiff = FMath::Abs(FMath::FindDeltaAngleDegrees(GetControlRotation().Yaw, Dir.Rotation().Yaw));
		if (AngleDiff < 15.f)
		{
			AKBotCharacter* BotChar = Cast<AKBotCharacter>(MyPawn);
			if (BotChar && BotChar->GetCurrentWeapon())
			{
				BotChar->FirePressed();
			}
		}
	}

	// Strafe or move toward target if too far
	if (Distance > FireRange * 0.5f)
	{
		AKBotCharacter* BotChar = Cast<AKBotCharacter>(MyPawn);
		if (BotChar)
		{
			MyPawn->AddMovementInput(Dir, 0.5f);
		}
	}
}

void AKBotAIController::UpdateMovement(float DeltaTime)
{
	APawn* MyPawn = GetPawn();
	if (!MyPawn) return;

	// Stop firing
	AKBotCharacter* BotChar = Cast<AKBotCharacter>(MyPawn);
	if (BotChar)
	{
		BotChar->FireReleased();
	}

	TimeSinceLastObjective += DeltaTime;

	// Pick new objective every 10 seconds or if we reached current one
	float DistToObjective = FVector::Dist(MyPawn->GetActorLocation(), CurrentObjectiveLocation);
	if (TimeSinceLastObjective > 10.f || DistToObjective < 500.f)
	{
		CurrentObjectiveLocation = FindRandomObjective();
		TimeSinceLastObjective = 0.f;
	}

	// Move toward objective
	MoveToLocation(CurrentObjectiveLocation, 200.f);
}

int32 AKBotAIController::GetTeamID() const
{
	AKBotPlayerState* PS = GetPlayerState<AKBotPlayerState>();
	return PS ? PS->GetTeamID() : -1;
}
