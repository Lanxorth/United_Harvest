// Systeme de dialogue : correspondance touche -> action de dialogue.

#include "Dialogue/DialogueKeyBindings.h"

EDialogueKeyAction FDialogueKeyBindings::Resolve(const FKey& Key, int32& OutChoiceIndex)
{
	OutChoiceIndex = INDEX_NONE;

	// Touches pour continuer.
	if (Key == EKeys::E || Key == EKeys::SpaceBar || Key == EKeys::Enter || Key == EKeys::Gamepad_FaceButton_Bottom)
	{
		return EDialogueKeyAction::Advance;
	}

	// Touches pour choisir : rangée du haut puis pave numerique, dans l'ordre 1..9.
	static const FKey ChoiceKeys[] = {
		EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four, EKeys::Five,
		EKeys::Six, EKeys::Seven, EKeys::Eight, EKeys::Nine
	};
	static const FKey NumPadKeys[] = {
		EKeys::NumPadOne, EKeys::NumPadTwo, EKeys::NumPadThree, EKeys::NumPadFour, EKeys::NumPadFive,
		EKeys::NumPadSix, EKeys::NumPadSeven, EKeys::NumPadEight, EKeys::NumPadNine
	};

	for (int32 Index = 0; Index < UE_ARRAY_COUNT(ChoiceKeys); ++Index)
	{
		if (Key == ChoiceKeys[Index] || Key == NumPadKeys[Index])
		{
			OutChoiceIndex = Index;
			return EDialogueKeyAction::SelectChoice;
		}
	}

	return EDialogueKeyAction::None;
}
