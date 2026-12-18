// Systeme de sauvegarde : point d'entree (sauvegarder, charger, lister les emplacements).

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Save/SaveTypes.h"
#include "SaveSubsystem.generated.h"

class USaveModule;
class UUHSaveGame;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSaveFinished, const FString&, SlotName, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnLoadFinished, const FString&, SlotName, bool, bSuccess);

/**
 * Chef d'orchestre de la sauvegarde. Ne connait aucun systeme de jeu :
 * il cree les modules listes dans les reglages, leur demande Gather / Apply,
 * et ecrit / lit le fichier.
 *
 * Utilisation en Blueprint : Get Game Instance > Get Subsystem (SaveSubsystem) > SaveToSlot / LoadFromSlot.
 */
UCLASS()
class UNITED_HARVEST_API USaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// ---- Sauvegarder / charger ----

	/** Sauvegarde toute la partie dans cet emplacement (ecrase l'ancienne). */
	UFUNCTION(BlueprintCallable, Category = "Save")
	bool SaveToSlot(const FString& SlotName);

	/**
	 * Charge cet emplacement. Si la sauvegarde est dans un autre niveau, ouvre ce niveau
	 * d'abord : OnLoadFinished arrive alors une fois le niveau charge.
	 */
	UFUNCTION(BlueprintCallable, Category = "Save")
	bool LoadFromSlot(const FString& SlotName);

	/** Sauvegarde dans l'emplacement d'auto-sauvegarde (a appeler au coucher, en changeant de zone...). */
	UFUNCTION(BlueprintCallable, Category = "Save")
	bool AutoSave();

	// ---- Emplacements ----

	UFUNCTION(BlueprintPure, Category = "Save|Slots")
	bool DoesSaveExist(const FString& SlotName) const;

	UFUNCTION(BlueprintCallable, Category = "Save|Slots")
	bool DeleteSave(const FString& SlotName);

	/** Nom de l'emplacement manuel numero SlotIndex (0 = Slot_0). */
	UFUNCTION(BlueprintPure, Category = "Save|Slots")
	FString GetSlotName(int32 SlotIndex) const;

	UFUNCTION(BlueprintPure, Category = "Save|Slots")
	int32 GetNumSlots() const;

	UFUNCTION(BlueprintPure, Category = "Save|Slots")
	FString GetAutoSaveSlotName() const;

	/** Lit l'en-tete d'une sauvegarde (date, temps de jeu, niveau) sans rien appliquer. Pour un menu Charger. */
	UFUNCTION(BlueprintCallable, Category = "Save|Slots")
	bool GetSlotInfo(const FString& SlotName, FSaveSlotInfo& OutInfo) const;

	// ---- Temps de jeu ----

	UFUNCTION(BlueprintPure, Category = "Save")
	float GetPlayTimeSeconds() const;

	/** A appeler en lancant une nouvelle partie. */
	UFUNCTION(BlueprintCallable, Category = "Save")
	void ResetPlayTime();

	/** Vrai entre LoadFromSlot et OnLoadFinished quand un niveau doit etre ouvert. */
	UFUNCTION(BlueprintPure, Category = "Save")
	bool IsLoadPending() const { return PendingLoad != nullptr; }

	// ---- Evenements ----

	UPROPERTY(BlueprintAssignable, Category = "Save|Events")
	FOnSaveFinished OnSaveFinished;

	/** Ecouter cet event pour rafraichir l'UI (inventaire, HUD...) apres un chargement. */
	UPROPERTY(BlueprintAssignable, Category = "Save|Events")
	FOnLoadFinished OnLoadFinished;

private:
	/** Cree une instance neuve de chaque module des reglages. */
	TArray<USaveModule*> CreateModules();

	/** Donne a chaque module ses donnees, puis appelle Apply. */
	void ApplySave(UUHSaveGame* Save, const FString& SlotName);

	void HandlePostLoadMap(UWorld* LoadedWorld);
	void ApplyPendingLoad();

	UWorld* GetGameWorld() const;

	/** Sauvegarde en attente pendant l'ouverture d'un niveau. */
	UPROPERTY(Transient)
	TObjectPtr<UUHSaveGame> PendingLoad;

	FString PendingSlotName;

	/** Temps de jeu deja cumule au debut de la session (secondes). */
	double PlayTimeBase = 0.0;

	/** FPlatformTime::Seconds() au debut de la session. */
	double SessionStartTime = 0.0;

	FDelegateHandle PostLoadMapHandle;
};
