// Reglages : fichier Settings.sav (independant des sauvegardes de partie).

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Settings/AudioVolumeTypes.h"
#include "UHSettingsSaveGame.generated.h"

/**
 * Reglages du joueur, communs a toutes les parties.
 * Separe des emplacements de partie : charger une partie ne change pas le volume.
 */
UCLASS()
class UNITED_HARVEST_API UUHSettingsSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(SaveGame)
	int32 Version = 1;

	/** Volume de chaque canal, de 0 a 1. */
	UPROPERTY(SaveGame)
	TMap<EUHVolumeChannel, float> Volumes;
};
