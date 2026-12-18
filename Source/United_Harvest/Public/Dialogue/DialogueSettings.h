// Systeme de dialogue : reglages du projet (Project Settings > Game > Dialogue).

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "Engine/DataTable.h"
#include "DialogueSettings.generated.h"

class UUserWidget;

UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Dialogue (database)"))
class UNITED_HARVEST_API UDialogueSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UDialogueSettings();

	UPROPERTY(Config, EditAnywhere, Category = "Database", meta = (RequiredAssetDataTags = "RowStructure=/Script/United_Harvest.DialogueEntryRow"))
	TSoftObjectPtr<UDataTable> DialoguesTable;

	UPROPERTY(Config, EditAnywhere, Category = "Database", meta = (RequiredAssetDataTags = "RowStructure=/Script/United_Harvest.DialogueLineRow"))
	TSoftObjectPtr<UDataTable> LinesTable;

	UPROPERTY(Config, EditAnywhere, Category = "Database", meta = (RequiredAssetDataTags = "RowStructure=/Script/United_Harvest.DialogueChoiceRow"))
	TSoftObjectPtr<UDataTable> ChoicesTable;

	UPROPERTY(Config, EditAnywhere, Category = "Database", meta = (RequiredAssetDataTags = "RowStructure=/Script/United_Harvest.DialogueSpeakerRow"))
	TSoftObjectPtr<UDataTable> SpeakersTable;

	/** Widget affiche automatiquement pendant un dialogue (idealement enfant de DialogueWidgetBase). */
	UPROPERTY(Config, EditAnywhere, Category = "UI")
	TSoftClassPtr<UUserWidget> DialogueWidgetClass;

	/** Passe en mode GameAndUI avec curseur visible pendant le dialogue, puis restaure. */
	UPROPERTY(Config, EditAnywhere, Category = "UI")
	bool bManageInputMode = true;

	/** Bloque le deplacement et la camera du joueur pendant un dialogue (voir FDialogueInputLock). */
	UPROPERTY(Config, EditAnywhere, Category = "Gameplay")
	bool bLockPlayerMovement = true;
};
