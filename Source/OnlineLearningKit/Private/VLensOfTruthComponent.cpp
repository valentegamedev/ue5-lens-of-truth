#include "VLensOfTruthComponent.h"
#include "Kismet/KismetMaterialLibrary.h"

UVLensOfTruthComponent::UVLensOfTruthComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UVLensOfTruthComponent::BeginPlay()
{
	Super::BeginPlay();

	if (LensMPC)
	{
		UKismetMaterialLibrary::SetScalarParameterValue(this, LensMPC, FName("EyeOpenAlpha"), Alpha);
	}
}

void UVLensOfTruthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	const float TargetAlpha = bIsLensActive ? 1.0f : 0.0f;
	Alpha = FMath::FInterpTo(Alpha, TargetAlpha, DeltaTime, Speed);

	if (FMath::IsNearlyEqual(Alpha, TargetAlpha, 0.001f))
	{
		Alpha = TargetAlpha;
		SetComponentTickEnabled(false);
	}

	if (LensMPC)
	{
		UKismetMaterialLibrary::SetScalarParameterValue(this, LensMPC, FName("EyeOpenAlpha"), Alpha);
	}
}

void UVLensOfTruthComponent::ToggleLens()
{
	bIsLensActive = !bIsLensActive;
	SetComponentTickEnabled(true);
}
