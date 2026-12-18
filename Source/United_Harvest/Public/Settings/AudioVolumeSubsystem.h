// Reglages : volume sonore du joueur (lecture, application, sauvegarde).

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Settings/AudioVolumeTypes.h"
#include "AudioVolumeSubsystem.generated.h"

class UUHSettingsSaveGame;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVolumeChanged, EUHVolumeChannel, Channel, float, Volume);

/**
 * Garde le volume de chaque canal, l'applique au son du jeu (Sound Mix + Sound Classes)
 * et l'enregistre dans Settings.sav. Remplace l'ancien SettingsSave de BP_GameInstance_Steam.
 *
 * Utilisation dans le menu : Get Game Instance > Get Subsystem (AudioVolumeSubsystem)
 *   - a la construction : GetVolume -> Slider.SetValue
 *   - sur On Value Changed : SetVolume
 */
UCLASS()
class UNITED_HARVEST_API UAudioVolumeSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Change le volume (0 a 1), l'applique tout de suite et l'enregistre un instant plus tard. */
	UFUNCTION(BlueprintCallable, Category = "Settings|Audio")
	void SetVolume(EUHVolumeChannel Channel, float Volume);

	UFUNCTION(BlueprintPure, Category = "Settings|Audio")
	float GetVolume(EUHVolumeChannel Channel) const;

	/** Remet tous les canaux au volume par defaut des reglages du projet. */
	UFUNCTION(BlueprintCallable, Category = "Settings|Audio")
	void ResetToDefaults();

	/** Ecrit Settings.sav maintenant (sinon c'est fait automatiquement apres un changement). */
	UFUNCTION(BlueprintCallable, Category = "Settings|Audio")
	bool SaveNow();

	/** Applique tous les volumes au monde donne. Appele a chaque debut de niveau par UAudioVolumeWorldSubsystem. */
	void ApplyAll(UWorld* World);

	UPROPERTY(BlueprintAssignable, Category = "Settings|Audio")
	FOnVolumeChanged OnVolumeChanged;

private:
	void ApplyChannel(UWorld* World, EUHVolumeChannel Channel) const;
	void LoadFromDisk();

	/** Copie en memoire de Settings.sav. */
	UPROPERTY(Transient)
	TObjectPtr<UUHSettingsSaveGame> SettingsSave;

	/** Evite d'ecrire le fichier a chaque pixel de slider : on attend que le joueur s'arrete. */
	FTimerHandle DeferredSaveTimer;
};
