// Systeme de dialogue : blocage du deplacement et de la camera.

#include "Dialogue/DialogueInputLock.h"
#include "GameFramework/PlayerController.h"

void FDialogueInputLock::Lock(APlayerController* PlayerController)
{
	if (bLocked || !PlayerController)
	{
		return;
	}

	PlayerController->SetIgnoreMoveInput(true);
	PlayerController->SetIgnoreLookInput(true);

	LockedController = PlayerController;
	bLocked = true;
}

void FDialogueInputLock::Unlock()
{
	if (!bLocked)
	{
		return;
	}

	// Le controller peut avoir disparu (changement de map) : dans ce cas il n'y a rien a rendre.
	if (APlayerController* PlayerController = LockedController.Get())
	{
		PlayerController->SetIgnoreMoveInput(false);
		PlayerController->SetIgnoreLookInput(false);
	}

	LockedController.Reset();
	bLocked = false;
}
