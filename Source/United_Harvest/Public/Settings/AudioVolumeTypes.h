// Reglages : types du volume sonore.

#pragma once

#include "CoreMinimal.h"
#include "AudioVolumeTypes.generated.h"

/** Canaux de volume reglables par le joueur. Ajouter une entree ici pour un nouveau slider (ex : Ambiance). */
UENUM(BlueprintType)
enum class EUHVolumeChannel : uint8
{
	Master,
	Music,
	SFX
};
