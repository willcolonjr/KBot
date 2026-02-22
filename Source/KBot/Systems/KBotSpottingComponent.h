#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "KBotSpottingComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class KBOT_API UKBotSpottingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UKBotSpottingComponent();

	UFUNCTION(BlueprintCallable)
	void SpotTarget();

	UFUNCTION(BlueprintPure)
	bool IsSpotted() const { return bIsSpotted; }

	UFUNCTION(Server, Reliable)
	void Server_SpotTarget(AActor* Target);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_MarkSpotted(AActor* Target);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Spotting")
	float SpotRange = 15000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Spotting")
	float SpotDuration = 8.f;

	UPROPERTY(Replicated)
	bool bIsSpotted = false;

	FTimerHandle SpotTimerHandle;
};
