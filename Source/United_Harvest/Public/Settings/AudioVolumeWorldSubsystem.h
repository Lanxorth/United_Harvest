// Reglages : applique le volume a chaque debut de niveau.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AudioVolumeWorldSubsystem.generated.h"

/**
 * Un seul role : au BeginPlay de chaque niveau (jeu ou PIE), demander a
 * UAudioVolumeSubsystem d'appliquer les volumes enregistres.
 */
UCLASS()
class UNITED_HARVEST_API UAudioVolumeWorldSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
};
