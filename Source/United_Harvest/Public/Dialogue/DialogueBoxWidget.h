// Systeme de dialogue : widget par defaut, construit entierement en C++ (aucun Designer requis).

#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
#include "Dialogue/DialogueWidgetBase.h"
#include "DialogueBoxWidget.generated.h"

class UImage;
class USizeBox;
class UTextBlock;
class UTexture2D;
class UVerticalBox;

DECLARE_DELEGATE_OneParam(FOnDialogueChoiceButtonClicked, int32 /*ChoiceIndex*/);

/** Bouton de choix : transmet son index au clic. */
UCLASS()
class UNITED_HARVEST_API UDialogueChoiceButton : public UButton
{
	GENERATED_BODY()

public:
	void Setup(int32 InChoiceIndex);

	FOnDialogueChoiceButtonClicked OnChoiceClicked;

private:
	UFUNCTION()
	void HandleClicked();

	int32 ChoiceIndex = INDEX_NONE;
};

/**
 * Boite de dialogue en bas de l'ecran : portrait, nom, texte, boutons de choix.
 * Clic gauche sur la boite = ligne suivante (quand il n'y a pas de choix).
 * Le clavier est gere par la classe parente (UDialogueWidgetBase).
 */
UCLASS()
class UNITED_HARVEST_API UDialogueBoxWidget : public UDialogueWidgetBase
{
	GENERATED_BODY()

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

	virtual void OnLineChanged_Implementation(const FDialogueLineView& Line, const TArray<FDialogueChoiceView>& Choices) override;

	/** Taille du portrait en pixels (carre). */
	UPROPERTY(EditDefaultsOnly, Category = "Dialogue|Style")
	float PortraitSize = 128.f;

private:
	UFUNCTION()
	FEventReply HandlePanelMouseDown(FGeometry MyGeometry, const FPointerEvent& MouseEvent);

	void HandleChoiceClicked(int32 ChoiceIndex);

	UTextBlock* MakeTextBlock(FName Typeface, int32 Size, const FLinearColor& Color);

	/** Affiche le portrait s'il existe, sinon masque la zone (le texte prend toute la largeur). */
	void UpdatePortrait(const TSoftObjectPtr<UTexture2D>& Portrait);

	/** Reconstruit la liste des boutons de choix. */
	void RebuildChoices(const TArray<FDialogueChoiceView>& Choices);

	UPROPERTY(Transient)
	TObjectPtr<USizeBox> PortraitBox;

	UPROPERTY(Transient)
	TObjectPtr<UImage> PortraitImage;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> SpeakerText;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> LineText;

	UPROPERTY(Transient)
	TObjectPtr<UVerticalBox> ChoicesBox;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> HintText;

	bool bHasChoices = false;
};
