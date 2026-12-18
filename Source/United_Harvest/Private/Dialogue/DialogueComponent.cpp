// Systeme de dialogue : composant a ajouter sur un NPC.

#include "Dialogue/DialogueComponent.h"
#include "Dialogue/DialogueSubsystem.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"

UDialogueComponent::UDialogueComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UDialogueComponent::StartDialogue()
{
	if (DialogueID.IsNone())
	{
		return false;
	}

	UWorld* World = GetWorld();
	UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	UDialogueSubsystem* Subsystem = GameInstance ? GameInstance->GetSubsystem<UDialogueSubsystem>() : nullptr;
	return Subsystem && Subsystem->StartDialogue(DialogueID, GetOwner());
}

bool UDialogueComponent::Interact()
{
	UWorld* World = GetWorld();
	UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	UDialogueSubsystem* Subsystem = GameInstance ? GameInstance->GetSubsystem<UDialogueSubsystem>() : nullptr;
	if (!Subsystem)
	{
		return false;
	}

	if (Subsystem->IsInDialogue())
	{
		if (Subsystem->GetCurrentNPC() != GetOwner())
		{
			return false;
		}
		Subsystem->Advance();
		return true;
	}

	return !DialogueID.IsNone() && Subsystem->StartDialogue(DialogueID, GetOwner());
}
