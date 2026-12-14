#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VLensOfTruthComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ONLINELEARNINGKIT_API UVLensOfTruthComponent : public UActorComponent
{
	GENERATED_BODY()

	bool bIsLensActive = false;
	
	float Alpha = 0.0f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lens of Truth", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UMaterialParameterCollection> LensMPC;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lens of Truth", meta = (AllowPrivateAccess = "true"))
	float Speed = 4.5f;
	
public:
	UVLensOfTruthComponent();
	
	virtual void BeginPlay() override;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Lens of Truth")
	void ToggleLens();

};
