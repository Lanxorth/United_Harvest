// Systeme de dialogue : moteur de lecture des dialogues stockes en DataTables.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Dialogue/DialogueDatabaseTypes.h"
#include "Dialogue/DialogueInputLock.h"
#include "DialogueSubsystem.generated.h"

class UDataTable;
class UUserWidget;
class APlayerController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDialogueStarted, FName, DialogueID, AActor*, NPC);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDialogueLineChanged, const FDialogueLineView&, Line, const TArray<FDialogueChoiceView>&, Choices);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDialogueEnded, FName, DialogueID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDialogueEvent, FName, EventID, AActor*, NPC);

/**
 * Lit les DataTables de dialogue, gere la progression (lignes, choix, flags)
 * et notifie l'UI / le gameplay via des delegates.
 */
UCLASS()
class UNITED_HARVEST_API UDialogueSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Recharge les tables depuis les reglages du projet. */
	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	void ReloadDatabase();

	/** Demarre un dialogue (Row Name de DT_Dialogues). Retourne faux si introuvable ou deja en cours. */
	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	bool StartDialogue(FName DialogueID, AActor* NPC = nullptr);

	/** Passe a la ligne suivante (sans effet tant que des choix sont affiches). */
	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	void Advance();

	/** Valide un choix (index dans le tableau Choices recu par OnDialogueLineChanged). */
	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	void SelectChoice(int32 ChoiceIndex);

	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	void EndDialogue();

	UFUNCTION(BlueprintPure, Category = "Dialogue")
	bool IsInDialogue() const { return bInDialogue; }

	UFUNCTION(BlueprintPure, Category = "Dialogue")
	FName GetCurrentDialogueID() const { return CurrentDialogueID; }

	UFUNCTION(BlueprintPure, Category = "Dialogue")
	AActor* GetCurrentNPC() const { return CurrentNPC.Get(); }

	// ---- Flags d'histoire (conditions des choix, progression de quete) ----

	UFUNCTION(BlueprintCallable, Category = "Dialogue|Flags")
	void SetFlag(FName Flag);

	UFUNCTION(BlueprintCallable, Category = "Dialogue|Flags")
	void ClearFlag(FName Flag);

	UFUNCTION(BlueprintPure, Category = "Dialogue|Flags")
	bool HasFlag(FName Flag) const;

	/** Pour la sauvegarde. */
	UFUNCTION(BlueprintPure, Category = "Dialogue|Flags")
	TArray<FName> GetAllFlags() const;

	/** Pour le chargement d'une sauvegarde. */
	UFUNCTION(BlueprintCallable, Category = "Dialogue|Flags")
	void RestoreFlags(const TArray<FName>& Flags);

	UPROPERTY(BlueprintAssignable, Category = "Dialogue|Events")
	FOnDialogueStarted OnDialogueStarted;

	UPROPERTY(BlueprintAssignable, Category = "Dialogue|Events")
	FOnDialogueLineChanged OnDialogueLineChanged;

	UPROPERTY(BlueprintAssignable, Category = "Dialogue|Events")
	FOnDialogueEnded OnDialogueEnded;

	/** Declenche par les champs EventID des lignes et des choix. */
	UPROPERTY(BlueprintAssignable, Category = "Dialogue|Events")
	FOnDialogueEvent OnDialogueEvent;

private:
	void ShowLine(FName LineID);
	bool IsChoiceAvailable(const FDialogueChoiceRow& Choice) const;
	void ShowWidget();
	void HideWidget();
	APlayerController* GetLocalPlayerController() const;

	UPROPERTY(Transient)
	TObjectPtr<UDataTable> DialoguesTable;

	UPROPERTY(Transient)
	TObjectPtr<UDataTable> LinesTable;

	UPROPERTY(Transient)
	TObjectPtr<UDataTable> ChoicesTable;

	UPROPERTY(Transient)
	TObjectPtr<UDataTable> SpeakersTable;

	UPROPERTY(Transient)
	TObjectPtr<UUserWidget> ActiveWidget;

	UPROPERTY()
	TSet<FName> StoryFlags;

	TWeakObjectPtr<AActor> CurrentNPC;
	FName CurrentDialogueID = NAME_None;
	FName CurrentLineID = NAME_None;
	TArray<FName> CurrentChoiceIDs;
	bool bInDialogue = false;
	bool bPreviousShowCursor = false;

	/** Bloque deplacement + camera pendant le dialogue (si active dans les reglages). */
	FDialogueInputLock InputLock;
};
