// Systeme de sauvegarde : reglages du projet.

#include "Save/SaveSettings.h"
#include "Save/SaveModule.h"

USaveSettings::USaveSettings()
{
	CategoryName = TEXT("Game");
	SectionName = TEXT("Save");

	// Modules par defaut, par chemin : les reglages n'ont pas besoin d'inclure les modules.
	Modules.Add(TSoftClassPtr<USaveModule>(FSoftObjectPath(TEXT("/Script/United_Harvest.FarmingSaveModule"))));
	Modules.Add(TSoftClassPtr<USaveModule>(FSoftObjectPath(TEXT("/Script/United_Harvest.DialogueSaveModule"))));
	Modules.Add(TSoftClassPtr<USaveModule>(FSoftObjectPath(TEXT("/Script/United_Harvest.InventorySaveModule"))));
	Modules.Add(TSoftClassPtr<USaveModule>(FSoftObjectPath(TEXT("/Script/United_Harvest.PlayerSaveModule"))));
}
