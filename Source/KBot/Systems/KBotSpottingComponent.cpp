#include "Systems/KBotSpottingComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Camera/CameraComponent.h"

UKBotSpottingComponent::UKBotSpottingComponent()
{
	SetIsReplicatedByDefault(true);
}

void UKBotSpottingComponent::SpotTarget()
{
	APawn* Owner = Cast<APawn>(GetOwner());
	if (!Owner || !Owner->GetController()) return;

	FVector EyeLocation;
	FRotator EyeRotation;
	Owner->GetController()->GetActorEyesViewPoint(EyeLocation, EyeRotation);

	FHitResult Hit;
	FVector TraceEnd = EyeLocation + EyeRotation.Vector() * SpotRange;

	if (GetWorld()->LineTraceSingleByChannel(Hit, EyeLocation, TraceEnd, ECC_Visibility))
	{
		APawn* HitPawn = Cast<APawn>(Hit.GetActor());
		if (HitPawn && HitPawn != Owner)
		{
			Server_SpotTarget(HitPawn);
		}
	}
}

void UKBotSpottingComponent::Server_SpotTarget_Implementation(AActor* Target)
{
	if (!Target) return;
	Multicast_MarkSpotted(Target);
}

void UKBotSpottingComponent::Multicast_MarkSpotted_Implementation(AActor* Target)
{
	if (!Target) return;

	UKBotSpottingComponent* TargetSpotComp = Target->FindComponentByClass<UKBotSpottingComponent>();
	if (TargetSpotComp)
	{
		TargetSpotComp->bIsSpotted = true;
		GetWorld()->GetTimerManager().SetTimer(TargetSpotComp->SpotTimerHandle, [TargetSpotComp]()
		{
			TargetSpotComp->bIsSpotted = false;
		}, SpotDuration, false);
	}
}

void UKBotSpottingComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UKBotSpottingComponent, bIsSpotted);
}
