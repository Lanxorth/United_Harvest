// Systeme de dialogue : moteur de lecture des dialogues stockes en DataTables.

#include "Dialogue/DialogueSubsystem.h"
#include "Dialogue/DialogueSettings.h"
#include "Engine/DataTable.h"
#include "Engine/GameInstance.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"

DEFINE_LOG_CATEGORY_STATIC(LogDialogue, Log, All);

void UDialogueSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	ReloadDatabase();
}

void UDialogueSubsystem::Deinitialize()
{
	// Fin de partie / fin du PIE en plein dialogue : on rend le controle au joueur.
	InputLock.Unlock();
	Super::Deinitialize();
}

void UDialogueSubsystem::ReloadDatabase()
{
	const UDialogueSettings* Settings = GetDefault<UDialogueSettings>();
	DialoguesTable = Settings->DialoguesTable.LoadSynchronous();
	LinesTable = Settings->LinesTable.LoadSynchronous();
	ChoicesTable = Settings->ChoicesTable.LoadSynchronous();
	SpeakersTable = Settings->SpeakersTable.LoadSynchronous();

	if (!DialoguesTable || !LinesTable)
	{
		UE_LOG(LogDialogue, Warning, TEXT("Tables de dialogue manquantes : verifier Project Settings > Game > Dialogue."));
	}
}

bool UDialogueSubsystem::StartDialogue(FName DialogueID, AActor* NPC)
{
	if (bInDialogue)
	{
		UE_LOG(LogDialogue, Warning, TEXT("StartDialogue(%s) ignore : un dialogue est deja en cours."), *DialogueID.ToString());
		return false;
	}

	if (!DialoguesTable || !LinesTable)
	{
		ReloadDatabase();
	}
	if (!DialoguesTable || !LinesTable)
	{
		return false;
	}

	const FDialogueEntryRow* Entry = DialoguesTable->FindRow<FDialogueEntryRow>(DialogueID, TEXT("UDialogueSubsystem::StartDialogue"));
	if (!Entry || Entry->StartLineID.IsNone())
	{
		UE_LOG(LogDialogue, Warning, TEXT("Dialogue introuvable ou sans StartLineID : %s"), *DialogueID.ToString());
		return false;
	}

	const FName StartLineID = Entry->StartLineID;

	bInDialogue = true;
	CurrentDialogueID = DialogueID;
	CurrentNPC = NPC;
	CurrentLineID = NAME_None;
	CurrentChoiceIDs.Reset();

	ShowWidget();
	if (GetDefault<UDialogueSettings>()->bLockPlayerMovement)
	{
		InputLock.Lock(GetLocalPlayerController());
	}
	OnDialogueStarted.Broadcast(DialogueID, NPC);
	ShowLine(StartLineID);
	return true;
}

void UDialogueSubsystem::ShowLine(FName LineID)
{
	if (!bInDialogue)
	{
		return;
	}

	const FDialogueLineRow* Row = LinesTable ? LinesTable->FindRow<FDialogueLineRow>(LineID, TEXT("UDialogueSubsystem::ShowLine")) : nullptr;
	if (!Row)
	{
		UE_LOG(LogDialogue, Warning, TEXT("Ligne de dialogue introuvable : %s"), *LineID.ToString());
		EndDialogue();
		return;
	}

	CurrentLineID = LineID;

	for (const FName& Flag : Row->SetFlags)
	{
		SetFlag(Flag);
	}

	const FName LineEventID = Row->EventID;
	if (!LineEventID.IsNone())
	{
		OnDialogueEvent.Broadcast(LineEventID, CurrentNPC.Get());
		if (!bInDialogue || CurrentLineID != LineID)
		{
			return; // un listener a termine ou fait avancer le dialogue
		}
	}

	// Choix disponibles (apres l'application des flags de la ligne).
	CurrentChoiceIDs.Reset();
	TArray<FDialogueChoiceView> ChoiceViews;
	if (ChoicesTable)
	{
		for (const FName& ChoiceID : Row->ChoiceIDs)
		{
			const FDialogueChoiceRow* Choice = ChoicesTable->FindRow<FDialogueChoiceRow>(ChoiceID, TEXT("UDialogueSubsystem::ShowLine"));
			if (Choice && IsChoiceAvailable(*Choice))
			{
				CurrentChoiceIDs.Add(ChoiceID);
				FDialogueChoiceView ChoiceView;
				ChoiceView.ChoiceID = ChoiceID;
				ChoiceView.Text = Choice->Text;
				ChoiceViews.Add(ChoiceView);
			}
		}
	}

	FDialogueLineView View;
	View.LineID = LineID;
	View.SpeakerID = Row->SpeakerID;
	View.Text = Row->Text;
	View.bHasChoices = ChoiceViews.Num() > 0;

	if (SpeakersTable && !Row->SpeakerID.IsNone())
	{
		if (const FDialogueSpeakerRow* Speaker = SpeakersTable->FindRow<FDialogueSpeakerRow>(Row->SpeakerID, TEXT("UDialogueSubsystem::ShowLine")))
		{
			View.SpeakerName = Speaker->DisplayName;
			View.Portrait = Speaker->Portrait;
		}
	}

	OnDialogueLineChanged.Broadcast(View, ChoiceViews);
}

bool UDialogueSubsystem::IsChoiceAvailable(const FDialogueChoiceRow& Choice) const
{
	if (!Choice.RequiredFlag.IsNone() && !HasFlag(Choice.RequiredFlag))
	{
		return false;
	}
	if (!Choice.ForbiddenFlag.IsNone() && HasFlag(Choice.ForbiddenFlag))
	{
		return false;
	}
	return true;
}

void UDialogueSubsystem::Advance()
{
	if (!bInDialogue || CurrentChoiceIDs.Num() > 0)
	{
		return; // le joueur doit d'abord choisir
	}

	const FDialogueLineRow* Row = LinesTable ? LinesTable->FindRow<FDialogueLineRow>(CurrentLineID, TEXT("UDialogueSubsystem::Advance")) : nullptr;
	if (!Row || Row->NextLineID.IsNone())
	{
		EndDialogue();
		return;
	}

	ShowLine(Row->NextLineID);
}

void UDialogueSubsystem::SelectChoice(int32 ChoiceIndex)
{
	if (!bInDialogue || !CurrentChoiceIDs.IsValidIndex(ChoiceIndex) || !ChoicesTable)
	{
		return;
	}

	const FDialogueChoiceRow* Choice = ChoicesTable->FindRow<FDialogueChoiceRow>(CurrentChoiceIDs[ChoiceIndex], TEXT("UDialogueSubsystem::SelectChoice"));
	if (!Choice)
	{
		return;
	}

	const FName NextLineID = Choice->NextLineID;
	const FName ChoiceEventID = Choice->EventID;
	const FName ChoiceFlag = Choice->SetFlag;

	CurrentChoiceIDs.Reset();

	if (!ChoiceFlag.IsNone())
	{
		SetFlag(ChoiceFlag);
	}

	if (!ChoiceEventID.IsNone())
	{
		OnDialogueEvent.Broadcast(ChoiceEventID, CurrentNPC.Get());
		if (!bInDialogue)
		{
			return;
		}
	}

	if (NextLineID.IsNone())
	{
		EndDialogue();
	}
	else
	{
		ShowLine(NextLineID);
	}
}

void UDialogueSubsystem::EndDialogue()
{
	if (!bInDialogue)
	{
		return;
	}

	const FName EndedID = CurrentDialogueID;

	bInDialogue = false;
	CurrentDialogueID = NAME_None;
	CurrentLineID = NAME_None;
	CurrentChoiceIDs.Reset();
	CurrentNPC.Reset();

	OnDialogueEnded.Broadcast(EndedID);
	HideWidget();
	InputLock.Unlock();
}

void UDialogueSubsystem::SetFlag(FName Flag)
{
	if (!Flag.IsNone())
	{
		StoryFlags.Add(Flag);
	}
}

void UDialogueSubsystem::ClearFlag(FName Flag)
{
	StoryFlags.Remove(Flag);
}

bool UDialogueSubsystem::HasFlag(FName Flag) const
{
	return StoryFlags.Contains(Flag);
}

TArray<FName> UDialogueSubsystem::GetAllFlags() const
{
	return StoryFlags.Array();
}

void UDialogueSubsystem::RestoreFlags(const TArray<FName>& Flags)
{
	StoryFlags.Reset();
	StoryFlags.Append(Flags);
}

APlayerController* UDialogueSubsystem::GetLocalPlayerController() const
{
	UGameInstance* GameInstance = GetGameInstance();
	return GameInstance ? GameInstance->GetFirstLocalPlayerController() : nullptr;
}

void UDialogueSubsystem::ShowWidget()
{
	const UDialogueSettings* Settings = GetDefault<UDialogueSettings>();
	UGameInstance* GameInstance = GetGameInstance();
	APlayerController* PC = GameInstance ? GameInstance->GetFirstLocalPlayerController() : nullptr;
	if (!PC)
	{
		return;
	}

	TSubclassOf<UUserWidget> WidgetClass = Settings->DialogueWidgetClass.LoadSynchronous();
	if (!WidgetClass)
	{
		UE_LOG(LogDialogue, Warning, TEXT("DialogueWidgetClass non renseigne ou introuvable (Project Settings > Game > Dialogue)."));
		return;
	}

	ActiveWidget = CreateWidget<UUserWidget>(PC, WidgetClass);
	if (!ActiveWidget)
	{
		return;
	}
	ActiveWidget->AddToViewport(100);

	if (Settings->bManageInputMode)
	{
		bPreviousShowCursor = PC->bShowMouseCursor;
		FInputModeGameAndUI InputMode;
		InputMode.SetWidgetToFocus(ActiveWidget->TakeWidget());
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(InputMode);
		PC->SetShowMouseCursor(true);
	}
}

void UDialogueSubsystem::HideWidget()
{
	if (!ActiveWidget)
	{
		return;
	}

	ActiveWidget->RemoveFromParent();
	ActiveWidget = nullptr;

	UGameInstance* GameInstance = GetGameInstance();
	APlayerController* PC = GameInstance ? GameInstance->GetFirstLocalPlayerController() : nullptr;
	if (PC && GetDefault<UDialogueSettings>()->bManageInputMode)
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->SetShowMouseCursor(bPreviousShowCursor);
	}
}
