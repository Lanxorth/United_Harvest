// Systeme de dialogue : correspondance touche clavier/manette -> action de dialogue.
// Aucune dependance a l'UI ni au subsystem : facile a modifier ou a remplacer.

#pragma once

#include "CoreMinimal.h"
#include "InputCoreTypes.h"

/** Ce que le joueur demande en appuyant sur une touche pendant un dialogue. */
enum class EDialogueKeyAction : uint8
{
	None,			// touche ignoree par le dialogue
	Advance,		// passer a la ligne suivante
	SelectChoice	// choisir la reponse OutChoiceIndex
};

/**
 * Touches du dialogue :
 *  - E, Espace, Entree, A (manette)  -> ligne suivante
 *  - 1 a 9 (clavier ou pave numerique) -> choix 0 a 8
 */
struct UNITED_HARVEST_API FDialogueKeyBindings
{
	/** Traduit une touche en action. OutChoiceIndex n'est rempli que pour SelectChoice. */
	static EDialogueKeyAction Resolve(const FKey& Key, int32& OutChoiceIndex);
};
