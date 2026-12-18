// Systeme de dialogue : classe de base C++ pour le widget (UI_Dialogue peut en heriter).

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Dialogue/DialogueDatabaseTypes.h"
#include "DialogueWidgetBase.generated.h"

class UDialogueSubsystem;

/**
 * Se branche tout seul sur UDialogueSubsystem. Le Blueprint enfant n'a qu'a
 * implementer les trois evenements (afficher le texte, creer les boutons de choix)
 * et appeler Advance / SelectChoice.
 * Gere aussi le clavier (voir FDialogueKeyBindings) : tout widget enfant en profite.
 */
UCLASS(Abstract)
class UNITED_HARVEST_API UDialogueWidgetBase : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	/** Ligne suivante (a appeler au clic quand il n'y a pas de choix). */
	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	void Advance();

	/** Valide le choix a cet index (celui du tableau Choices de OnLineChanged). */
	UFUNCTION(BlueprintCallable, Category = "Dialogue")
	void SelectChoice(int32 ChoiceIndex);

	UFUNCTION(BlueprintNativeEvent, Category = "Dialogue")
	void OnDialogueOpened(FName DialogueID);
	virtual void OnDialogueOpened_Implementation(FName DialogueID);

	UFUNCTION(BlueprintNativeEvent, Category = "Dialogue")
	void OnLineChanged(const FDialogueLineView& Line, const TArray<FDialogueChoiceView>& Choices);
	virtual void OnLineChanged_Implementation(const FDialogueLineView& Line, const TArray<FDialogueChoiceView>& Choices);

	UFUNCTION(BlueprintNativeEvent, Category = "Dialogue")
	void OnDialogueClosed(FName DialogueID);
	virtual void OnDialogueClosed_Implementation(FName DialogueID);

	/** Si vrai : E/Espace/Entree = continuer, 1 a 9 = choisir. Decocher pour gerer le clavier soi-meme. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dialogue|Input")
	bool bHandleKeyboard = true;

private:
	UFUNCTION()
	void HandleStarted(FName DialogueID, AActor* NPC);

	UFUNCTION()
	void HandleLineChanged(const FDialogueLineView& Line, const TArray<FDialogueChoiceView>& Choices);

	UFUNCTION()
	void HandleEnded(FName DialogueID);

	UDialogueSubsystem* GetDialogueSubsystem() const;
};
