// Reglages : configuration du volume (Project Settings > Game > Audio Volume).

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "Settings/AudioVolumeTypes.h"
#include "AudioVolumeSettings.generated.h"

class USoundClass;
class USoundMix;

UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Audio Volume"))
class UNITED_HARVEST_API UAudioVolumeSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UAudioVolumeSettings();

	/** Sound Mix qui porte les volumes du joueur. */
	UPROPERTY(Config, EditAnywhere, Category = "Audio")
	TSoftObjectPtr<USoundMix> VolumeMix;

	/** Sound Class pilotee par chaque slider. */
	UPROPERTY(Config, EditAnywhere, Category = "Audio")
	TMap<EUHVolumeChannel, TSoftObjectPtr<USoundClass>> ChannelClasses;

	/** Volume au premier lancement (0 a 1). */
	UPROPERTY(Config, EditAnywhere, Category = "Audio", meta = (ClampMin = 0, ClampMax = 1))
	float DefaultVolume = 1.f;

	/** Nom du fichier de reglages (Saved/SaveGames/<nom>.sav). */
	UPROPERTY(Config, EditAnywhere, Category = "Save")
	FString SettingsSlotName = TEXT("Settings");
};
