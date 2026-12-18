// Reglages : configuration du volume.

#include "Settings/AudioVolumeSettings.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"

UAudioVolumeSettings::UAudioVolumeSettings()
{
	CategoryName = TEXT("Game");
	SectionName = TEXT("Audio Volume");

	// Valeurs par defaut = assets crees dans /Game/UnitedHarvest/Audio.
	VolumeMix = TSoftObjectPtr<USoundMix>(FSoftObjectPath(TEXT("/Game/UnitedHarvest/Audio/SCM_PlayerVolume.SCM_PlayerVolume")));
	ChannelClasses.Add(EUHVolumeChannel::Master, TSoftObjectPtr<USoundClass>(FSoftObjectPath(TEXT("/Game/UnitedHarvest/Audio/SC_Master.SC_Master"))));
	ChannelClasses.Add(EUHVolumeChannel::Music, TSoftObjectPtr<USoundClass>(FSoftObjectPath(TEXT("/Game/UnitedHarvest/Audio/SC_Music.SC_Music"))));
	ChannelClasses.Add(EUHVolumeChannel::SFX, TSoftObjectPtr<USoundClass>(FSoftObjectPath(TEXT("/Game/UnitedHarvest/Audio/SC_SFX.SC_SFX"))));
}
