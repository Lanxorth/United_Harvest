// Systeme de dialogue : bloque le deplacement et la camera du joueur pendant un dialogue.
// Classe C++ simple (pas un UObject) : le subsystem en possede une instance.

#pragma once

#include "CoreMinimal.h"
#include "UObject/WeakObjectPtr.h"

class APlayerController;

/**
 * Utilise SetIgnoreMoveInput / SetIgnoreLookInput du PlayerController.
 * Ces fonctions fonctionnent par compteur : Unlock() retire exactement ce que Lock() a ajoute,
 * sans casser un autre systeme qui bloquerait aussi le joueur (cinematique, menu...).
 */
class UNITED_HARVEST_API FDialogueInputLock
{
public:
	/** Bloque deplacement + camera. Sans effet si deja bloque. */
	void Lock(APlayerController* PlayerController);

	/** Rend le controle au joueur. Sans effet si rien n'est bloque. */
	void Unlock();

	bool IsLocked() const { return bLocked; }

private:
	TWeakObjectPtr<APlayerController> LockedController;
	bool bLocked = false;
};
