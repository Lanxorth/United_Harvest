// Systeme de sauvegarde : module "Dialogue".

#include "Save/Modules/DialogueSaveModule.h"
#include "Dialogue/DialogueSubsystem.h"
#include "Engine/GameInstance.h"

UDialogueSaveModule::UDialogueSaveModule()
{
	ModuleID = TEXT("Dialogue");
}

void UDialogueSaveModule::Gather_Implementation()
{
	const UGameInstance* GameInstance = GetOwningGameInstance();
	if (const UDialogueSubsystem* Dialogue = GameInstance ? GameInstance->GetSubsystem<UDialogueSubsystem>() : nullptr)
	{
		StoryFlags = Dialogue->GetAllFlags();
	}
}

void UDialogueSaveModule::Apply_Implementation()
{
	const UGameInstance* GameInstance = GetOwningGameInstance();
	if (UDialogueSubsystem* Dialogue = GameInstance ? GameInstance->GetSubsystem<UDialogueSubsystem>() : nullptr)
	{
		Dialogue->RestoreFlags(StoryFlags);
	}
}
