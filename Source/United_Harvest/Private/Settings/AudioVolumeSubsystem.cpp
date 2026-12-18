// Reglages : volume sonore du joueur.

#include "Settings/AudioVolumeSubsystem.h"
#include "Settings/AudioVolumeSettings.h"
#include "Settings/UHSettingsSaveGame.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"
#include "TimerManager.h"

namespace
{
	/** Delai avant d'ecrire le fichier apres le dernier changement (secondes). */
	constexpr float SaveDelay = 0.5f;
}

void UAudioVolumeSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadFromDisk();
}

void UAudioVolumeSubsystem::Deinitialize()
{
	// Un changement encore en attente d'ecriture ne doit pas etre perdu en quittant le jeu.
	if (DeferredSaveTimer.IsValid())
	{
		SaveNow();
	}
	Super::Deinitialize();
}

void UAudioVolumeSubsystem::LoadFromDisk()
{
	const UAudioVolumeSettings* Settings = GetDefault<UAudioVolumeSettings>();

	SettingsSave = Cast<UUHSettingsSaveGame>(UGameplayStatics::LoadGameFromSlot(Settings->SettingsSlotName, 0));
	if (!SettingsSave)
	{
		SettingsSave = Cast<UUHSettingsSaveGame>(UGameplayStatics::CreateSaveGameObject(UUHSettingsSaveGame::StaticClass()));
	}

	// Canal absent du fichier (premier lancement, ou canal ajoute depuis) : volume par defaut.
	for (const TPair<EUHVolumeChannel, TSoftObjectPtr<USoundClass>>& Pair : Settings->ChannelClasses)
	{
		if (!SettingsSave->Volumes.Contains(Pair.Key))
		{
			SettingsSave->Volumes.Add(Pair.Key, Settings->DefaultVolume);
		}
	}
}

void UAudioVolumeSubsystem::SetVolume(EUHVolumeChannel Channel, float Volume)
{
	Volume = FMath::Clamp(Volume, 0.f, 1.f);
	SettingsSave->Volumes.Add(Channel, Volume);

	if (UWorld* World = GetGameInstance()->GetWorld())
	{
		ApplyChannel(World, Channel);
	}
	OnVolumeChanged.Broadcast(Channel, Volume);

	// Relance le compte a rebours a chaque mouvement du slider.
	GetGameInstance()->GetTimerManager().SetTimer(DeferredSaveTimer, FTimerDelegate::CreateWeakLambda(this, [this]()
	{
		SaveNow();
	}), SaveDelay, false);
}

float UAudioVolumeSubsystem::GetVolume(EUHVolumeChannel Channel) const
{
	const float* Volume = SettingsSave ? SettingsSave->Volumes.Find(Channel) : nullptr;
	return Volume ? *Volume : GetDefault<UAudioVolumeSettings>()->DefaultVolume;
}

void UAudioVolumeSubsystem::ResetToDefaults()
{
	const float DefaultVolume = GetDefault<UAudioVolumeSettings>()->DefaultVolume;
	TArray<EUHVolumeChannel> Channels;
	SettingsSave->Volumes.GetKeys(Channels);
	for (const EUHVolumeChannel Channel : Channels)
	{
		SetVolume(Channel, DefaultVolume);
	}
}

bool UAudioVolumeSubsystem::SaveNow()
{
	GetGameInstance()->GetTimerManager().ClearTimer(DeferredSaveTimer);
	return SettingsSave && UGameplayStatics::SaveGameToSlot(SettingsSave, GetDefault<UAudioVolumeSettings>()->SettingsSlotName, 0);
}

void UAudioVolumeSubsystem::ApplyAll(UWorld* World)
{
	const UAudioVolumeSettings* Settings = GetDefault<UAudioVolumeSettings>();
	USoundMix* Mix = Settings->VolumeMix.LoadSynchronous();
	if (!World || !Mix)
	{
		return;
	}

	for (const TPair<EUHVolumeChannel, float>& Pair : SettingsSave->Volumes)
	{
		ApplyChannel(World, Pair.Key);
	}
	// Active le mix sur l'appareil audio de ce monde.
	UGameplayStatics::PushSoundMixModifier(World, Mix);
}

void UAudioVolumeSubsystem::ApplyChannel(UWorld* World, EUHVolumeChannel Channel) const
{
	const UAudioVolumeSettings* Settings = GetDefault<UAudioVolumeSettings>();
	const TSoftObjectPtr<USoundClass>* ClassPtr = Settings->ChannelClasses.Find(Channel);
	USoundClass* SoundClass = ClassPtr ? ClassPtr->LoadSynchronous() : nullptr;
	USoundMix* Mix = Settings->VolumeMix.LoadSynchronous();
	if (!SoundClass || !Mix)
	{
		return;
	}

	// FadeInTime 0 : le joueur entend le changement pendant qu'il bouge le slider.
	// bApplyToChildren true : baisser Master baisse aussi Music et SFX (enfants de SC_Master).
	UGameplayStatics::SetSoundMixClassOverride(World, Mix, SoundClass, GetVolume(Channel), 1.f, 0.f, true);
}
