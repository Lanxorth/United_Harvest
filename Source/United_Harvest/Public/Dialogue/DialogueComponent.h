// Systeme de dialogue : composant a ajouter sur un NPC.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DialogueComponent.generated.h"

/**
 * Ajouter ce composant a un NPC, renseigner DialogueID (Row Name de DT_Dialogues),
 * puis appeler StartDialogue depuis l'interaction (BPI_Interact).
 */
UCLASS(ClassGroup = (Dialogue), meta = (BlueprintSpawnableComponent))
class UNITED_HARVEST_API UDialogueComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDialogueComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName DialogueID = NAME_None;

	/** Lance le dialogue DialogueID avec le proprietaire comme NPC. Retourne faux en cas d'echec. */
	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	bool StartDialogue();

	/**
	 * A brancher sur l'evenement Interact du NPC : demarre le dialogue,
	 * ou passe a la ligne suivante s'il est deja en cours avec ce NPC.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	bool Interact();
};
