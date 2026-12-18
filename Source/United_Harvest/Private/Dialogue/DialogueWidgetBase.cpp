// Systeme de dialogue : classe de base C++ pour le widget.

#include "Dialogue/DialogueWidgetBase.h"
#include "Dialogue/DialogueKeyBindings.h"
#include "Dialogue/DialogueSubsystem.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"

UDialogueSubsystem* UDialogueWidgetBase::GetDialogueSubsystem() const
{
	UWorld* World = GetWorld();
	UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<UDialogueSubsystem>() : nullptr;
}

void UDialogueWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	// Indispensable pour recevoir les touches du clavier (NativeOnKeyDown).
	SetIsFocusable(true);
}

void UDialogueWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();

	if (UDialogueSubsystem* Subsystem = GetDialogueSubsystem())
	{
		Subsystem->OnDialogueStarted.AddUniqueDynamic(this, &UDialogueWidgetBase::HandleStarted);
		Subsystem->OnDialogueLineChanged.AddUniqueDynamic(this, &UDialogueWidgetBase::HandleLineChanged);
		Subsystem->OnDialogueEnded.AddUniqueDynamic(this, &UDialogueWidgetBase::HandleEnded);
	}
}

void UDialogueWidgetBase::NativeDestruct()
{
	if (UDialogueSubsystem* Subsystem = GetDialogueSubsystem())
	{
		Subsystem->OnDialogueStarted.RemoveDynamic(this, &UDialogueWidgetBase::HandleStarted);
		Subsystem->OnDialogueLineChanged.RemoveDynamic(this, &UDialogueWidgetBase::HandleLineChanged);
		Subsystem->OnDialogueEnded.RemoveDynamic(this, &UDialogueWidgetBase::HandleEnded);
	}

	Super::NativeDestruct();
}

FReply UDialogueWidgetBase::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	// Touche maintenue : on ignore les repetitions pour ne pas sauter plusieurs lignes.
	if (!bHandleKeyboard || InKeyEvent.IsRepeat())
	{
		return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
	}

	int32 ChoiceIndex = INDEX_NONE;
	switch (FDialogueKeyBindings::Resolve(InKeyEvent.GetKey(), ChoiceIndex))
	{
	case EDialogueKeyAction::Advance:
		Advance(); // sans effet tant que des choix sont affiches
		return FReply::Handled(); // "Handled" = la touche ne part pas au jeu (pas de saut avec Espace)

	case EDialogueKeyAction::SelectChoice:
		SelectChoice(ChoiceIndex); // index invalide = ignore par le subsystem
		return FReply::Handled();

	default:
		return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
	}
}

void UDialogueWidgetBase::Advance()
{
	if (UDialogueSubsystem* Subsystem = GetDialogueSubsystem())
	{
		Subsystem->Advance();
	}
}

void UDialogueWidgetBase::SelectChoice(int32 ChoiceIndex)
{
	if (UDialogueSubsystem* Subsystem = GetDialogueSubsystem())
	{
		Subsystem->SelectChoice(ChoiceIndex);
	}
}

void UDialogueWidgetBase::OnDialogueOpened_Implementation(FName DialogueID)
{
}

void UDialogueWidgetBase::OnLineChanged_Implementation(const FDialogueLineView& Line, const TArray<FDialogueChoiceView>& Choices)
{
}

void UDialogueWidgetBase::OnDialogueClosed_Implementation(FName DialogueID)
{
}

void UDialogueWidgetBase::HandleStarted(FName DialogueID, AActor* NPC)
{
	OnDialogueOpened(DialogueID);
}

void UDialogueWidgetBase::HandleLineChanged(const FDialogueLineView& Line, const TArray<FDialogueChoiceView>& Choices)
{
	OnLineChanged(Line, Choices);

	// Apres un clic sur un bouton de choix, le focus reste sur un bouton detruit :
	// on le reprend pour que le clavier continue de marcher.
	if (bHandleKeyboard)
	{
		SetKeyboardFocus();
	}
}

void UDialogueWidgetBase::HandleEnded(FName DialogueID)
{
	OnDialogueClosed(DialogueID);
}
