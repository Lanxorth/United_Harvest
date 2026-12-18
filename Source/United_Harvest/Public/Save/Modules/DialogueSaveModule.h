// Systeme de sauvegarde : module "Dialogue" (flags d'histoire).

#pragma once

#include "CoreMinimal.h"
#include "Save/SaveModule.h"
#include "DialogueSaveModule.generated.h"

/** Passe par UDialogueSubsystem::GetAllFlags / RestoreFlags. Le dialogue ne connait pas ce module. */
UCLASS(meta = (DisplayName = "Dialogue Save Module"))
class UNITED_HARVEST_API UDialogueSaveModule : public USaveModule
{
	GENERATED_BODY()

public:
	UDialogueSaveModule();

protected:
	virtual void Gather_Implementation() override;
	virtual void Apply_Implementation() override;

	UPROPERTY(SaveGame)
	TArray<FName> StoryFlags;
};
