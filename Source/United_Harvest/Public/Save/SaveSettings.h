// Systeme de sauvegarde : reglages du projet (Project Settings > Game > Save).

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "SaveSettings.generated.h"

class USaveModule;

UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Save"))
class UNITED_HARVEST_API USaveSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	USaveSettings();

	/** Modules actifs, dans l'ordre ou ils sont appliques au chargement. */
	UPROPERTY(Config, EditAnywhere, Category = "Modules")
	TArray<TSoftClassPtr<USaveModule>> Modules;

	/** Nombre d'emplacements manuels (Slot_0, Slot_1...). */
	UPROPERTY(Config, EditAnywhere, Category = "Slots", meta = (ClampMin = 1))
	int32 NumSlots = 3;

	UPROPERTY(Config, EditAnywhere, Category = "Slots")
	FString SlotPrefix = TEXT("Slot_");

	UPROPERTY(Config, EditAnywhere, Category = "Slots")
	FString AutoSaveSlotName = TEXT("AutoSave");

	/** Au chargement, ouvre le niveau de la sauvegarde s'il est different du niveau actuel. */
	UPROPERTY(Config, EditAnywhere, Category = "Load")
	bool bOpenSavedLevel = true;
};
