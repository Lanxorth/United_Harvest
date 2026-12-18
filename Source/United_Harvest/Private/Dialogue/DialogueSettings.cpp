// Systeme de dialogue : reglages du projet.

#include "Dialogue/DialogueSettings.h"
#include "Blueprint/UserWidget.h"

UDialogueSettings::UDialogueSettings()
{
	CategoryName = TEXT("Game");
	SectionName = TEXT("Dialogue");

	// Valeurs par defaut = convention de dossiers du projet.
	DialoguesTable = TSoftObjectPtr<UDataTable>(FSoftObjectPath(TEXT("/Game/UnitedHarvest/Dialogue/Data/DT_Dialogues.DT_Dialogues")));
	LinesTable = TSoftObjectPtr<UDataTable>(FSoftObjectPath(TEXT("/Game/UnitedHarvest/Dialogue/Data/DT_DialogueLines.DT_DialogueLines")));
	ChoicesTable = TSoftObjectPtr<UDataTable>(FSoftObjectPath(TEXT("/Game/UnitedHarvest/Dialogue/Data/DT_DialogueChoices.DT_DialogueChoices")));
	SpeakersTable = TSoftObjectPtr<UDataTable>(FSoftObjectPath(TEXT("/Game/UnitedHarvest/Dialogue/Data/DT_DialogueSpeakers.DT_DialogueSpeakers")));
	DialogueWidgetClass = TSoftClassPtr<UUserWidget>(FSoftObjectPath(TEXT("/Script/United_Harvest.DialogueBoxWidget")));
}
