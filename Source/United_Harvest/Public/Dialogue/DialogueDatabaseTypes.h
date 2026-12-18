// Systeme de dialogue : structures de la base de donnees (DataTables) et vues envoyees a l'UI.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "DialogueDatabaseTypes.generated.h"

class UTexture2D;

/**
 * DT_Dialogues : point d'entree de chaque dialogue.
 * Row Name = DialogueID (ex : NPC_Test_Intro).
 */
USTRUCT(BlueprintType)
struct UNITED_HARVEST_API FDialogueEntryRow : public FTableRowBase
{
	GENERATED_BODY()

	/** Premiere ligne a afficher (Row Name dans DT_DialogueLines). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName StartLineID = NAME_None;

	/** Note libre pour les designers, non utilisee en jeu. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FString Description;
};

/**
 * DT_DialogueSpeakers : les interlocuteurs.
 * Row Name = SpeakerID (ex : Fermier).
 */
USTRUCT(BlueprintType)
struct UNITED_HARVEST_API FDialogueSpeakerRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	TSoftObjectPtr<UTexture2D> Portrait;
};

/**
 * DT_DialogueLines : les repliques.
 * Row Name = LineID (ex : Test_Intro_01).
 */
USTRUCT(BlueprintType)
struct UNITED_HARVEST_API FDialogueLineRow : public FTableRowBase
{
	GENERATED_BODY()

	/** Qui parle (Row Name dans DT_DialogueSpeakers). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName SpeakerID = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue", meta = (MultiLine = "true"))
	FText Text;

	/** Ligne suivante. None = fin du dialogue. Ignore tant que des choix sont disponibles. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName NextLineID = NAME_None;

	/** Choix proposes au joueur (Row Names dans DT_DialogueChoices). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	TArray<FName> ChoiceIDs;

	/** Flags actives des que la ligne est affichee. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	TArray<FName> SetFlags;

	/** Evenement declenche a l'affichage (quete, son, camera...). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName EventID = NAME_None;
};

/**
 * DT_DialogueChoices : les choix du joueur.
 * Row Name = ChoiceID (ex : Test_Intro_Yes).
 */
USTRUCT(BlueprintType)
struct UNITED_HARVEST_API FDialogueChoiceRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue", meta = (MultiLine = "true"))
	FText Text;

	/** Ligne affichee apres ce choix. None = fin du dialogue. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName NextLineID = NAME_None;

	/** Le choix n'apparait que si ce flag est actif (None = toujours). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName RequiredFlag = NAME_None;

	/** Le choix est cache si ce flag est actif (None = jamais cache). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName ForbiddenFlag = NAME_None;

	/** Flag active quand le joueur choisit cette option. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName SetFlag = NAME_None;

	/** Evenement declenche quand le joueur choisit cette option. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName EventID = NAME_None;
};

/** Ligne prete a afficher, envoyee a l'UI. */
USTRUCT(BlueprintType)
struct UNITED_HARVEST_API FDialogueLineView
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Dialogue")
	FName LineID = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category = "Dialogue")
	FName SpeakerID = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category = "Dialogue")
	FText SpeakerName;

	UPROPERTY(BlueprintReadOnly, Category = "Dialogue")
	TSoftObjectPtr<UTexture2D> Portrait;

	UPROPERTY(BlueprintReadOnly, Category = "Dialogue")
	FText Text;

	/** Vrai si des choix sont proposes (sinon : appeler Advance). */
	UPROPERTY(BlueprintReadOnly, Category = "Dialogue")
	bool bHasChoices = false;
};

/** Choix disponible, envoye a l'UI. L'index dans le tableau sert a appeler SelectChoice. */
USTRUCT(BlueprintType)
struct UNITED_HARVEST_API FDialogueChoiceView
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Dialogue")
	FName ChoiceID = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category = "Dialogue")
	FText Text;
};
