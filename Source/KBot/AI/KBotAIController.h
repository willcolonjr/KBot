#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "KBotAIController.generated.h"

class AKBotCharacter;

UENUM()
enum class EBotState : uint8
{
	Idle,
	MovingToObjective,
	Combat
};

UCLASS()
class KBOT_API AKBotAIController : public AAIController
{
	GENERATED_BODY()

public:
	AKBotAIController();

	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	float SightRange = 5000.f;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	float FireRange = 4000.f;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	float AccuracyDeviation = 3.f;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	float ObjectiveSearchRadius = 15000.f;

	EBotState CurrentState = EBotState::Idle;

	UPROPERTY()
	TWeakObjectPtr<APawn> CurrentTarget;

	FVector CurrentObjectiveLocation;
	float TimeSinceLastObjective = 0.f;

	APawn* FindNearestEnemy() const;
	FVector FindRandomObjective() const;
	void UpdateCombat(float DeltaTime);
	void UpdateMovement(float DeltaTime);
	int32 GetTeamID() const;
};
