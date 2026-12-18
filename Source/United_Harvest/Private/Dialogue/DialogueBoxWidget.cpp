// Systeme de dialogue : widget par defaut, construit entierement en C++.

#include "Dialogue/DialogueBoxWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Engine/Texture2D.h"
#include "InputCoreTypes.h"
#include "Styling/CoreStyle.h"

// ------------------------------------------------------------------ Bouton de choix

void UDialogueChoiceButton::Setup(int32 InChoiceIndex)
{
	ChoiceIndex = InChoiceIndex;
	OnClicked.AddUniqueDynamic(this, &UDialogueChoiceButton::HandleClicked);
}

void UDialogueChoiceButton::HandleClicked()
{
	OnChoiceClicked.ExecuteIfBound(ChoiceIndex);
}

// ------------------------------------------------------------------ Boite de dialogue

UTextBlock* UDialogueBoxWidget::MakeTextBlock(FName Typeface, int32 Size, const FLinearColor& Color)
{
	UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	Text->SetFont(FCoreStyle::GetDefaultFontStyle(Typeface, Size));
	Text->SetColorAndOpacity(FSlateColor(Color));
	Text->SetAutoWrapText(true);
	return Text;
}

TSharedRef<SWidget> UDialogueBoxWidget::RebuildWidget()
{
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		// Canvas plein ecran -> Border (fond sombre) en bas de l'ecran.
		UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass());
		WidgetTree->RootWidget = Canvas;

		UBorder* Panel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
		Panel->SetBrushColor(FLinearColor(0.02f, 0.02f, 0.02f, 0.85f));
		Panel->SetPadding(FMargin(28.f, 18.f));
		Panel->OnMouseButtonDownEvent.BindDynamic(this, &UDialogueBoxWidget::HandlePanelMouseDown);

		UCanvasPanelSlot* PanelSlot = Canvas->AddChildToCanvas(Panel);
		PanelSlot->SetAnchors(FAnchors(0.1f, 0.68f, 0.9f, 0.96f));
		PanelSlot->SetOffsets(FMargin(0.f));

		// Border -> HorizontalBox [ Portrait | Contenu ].
		UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		Panel->SetContent(Row);

		PortraitBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
		PortraitBox->SetWidthOverride(PortraitSize);
		PortraitBox->SetHeightOverride(PortraitSize);
		PortraitBox->SetVisibility(ESlateVisibility::Collapsed);
		PortraitImage = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass());
		PortraitBox->SetContent(PortraitImage);
		if (UHorizontalBoxSlot* S = Row->AddChildToHorizontalBox(PortraitBox))
		{
			S->SetPadding(FMargin(0.f, 0.f, 20.f, 0.f));
			S->SetVerticalAlignment(VAlign_Top);
		}

		UVerticalBox* Content = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
		if (UHorizontalBoxSlot* S = Row->AddChildToHorizontalBox(Content))
		{
			S->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		}

		SpeakerText = MakeTextBlock(TEXT("Bold"), 22, FLinearColor(1.f, 0.85f, 0.4f, 1.f));
		if (UVerticalBoxSlot* S = Content->AddChildToVerticalBox(SpeakerText))
		{
			S->SetPadding(FMargin(0.f, 0.f, 0.f, 6.f));
		}

		LineText = MakeTextBlock(TEXT("Regular"), 20, FLinearColor::White);
		if (UVerticalBoxSlot* S = Content->AddChildToVerticalBox(LineText))
		{
			S->SetPadding(FMargin(0.f, 0.f, 0.f, 10.f));
		}

		ChoicesBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
		ChoicesBox->SetVisibility(ESlateVisibility::Collapsed);
		Content->AddChildToVerticalBox(ChoicesBox);

		HintText = MakeTextBlock(TEXT("Regular"), 14, FLinearColor(0.7f, 0.7f, 0.7f, 1.f));
		if (UVerticalBoxSlot* S = Content->AddChildToVerticalBox(HintText))
		{
			S->SetHorizontalAlignment(HAlign_Right);
		}
	}

	return Super::RebuildWidget();
}

void UDialogueBoxWidget::OnLineChanged_Implementation(const FDialogueLineView& Line, const TArray<FDialogueChoiceView>& Choices)
{
	if (SpeakerText)
	{
		SpeakerText->SetText(Line.SpeakerName);
		SpeakerText->SetVisibility(Line.SpeakerName.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	}

	if (LineText)
	{
		LineText->SetText(Line.Text);
	}

	UpdatePortrait(Line.Portrait);

	bHasChoices = Choices.Num() > 0;
	RebuildChoices(Choices);

	if (HintText)
	{
		HintText->SetText(bHasChoices
			? NSLOCTEXT("Dialogue", "HintChoices", "Touches 1 a 9 ou clic pour choisir")
			: NSLOCTEXT("Dialogue", "Hint", "E, Espace ou clic pour continuer"));
		HintText->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
}

void UDialogueBoxWidget::UpdatePortrait(const TSoftObjectPtr<UTexture2D>& Portrait)
{
	if (!PortraitBox || !PortraitImage)
	{
		return;
	}

	// Les portraits sont petits : un chargement synchrone a l'affichage de la ligne suffit.
	UTexture2D* Texture = Portrait.IsNull() ? nullptr : Portrait.LoadSynchronous();
	if (Texture)
	{
		PortraitImage->SetBrushFromTexture(Texture);
		PortraitBox->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
	else
	{
		PortraitBox->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UDialogueBoxWidget::RebuildChoices(const TArray<FDialogueChoiceView>& Choices)
{
	if (!ChoicesBox)
	{
		return;
	}

	ChoicesBox->ClearChildren();

	for (int32 Index = 0; Index < Choices.Num(); ++Index)
	{
		UDialogueChoiceButton* Button = WidgetTree->ConstructWidget<UDialogueChoiceButton>(UDialogueChoiceButton::StaticClass());
		Button->Setup(Index);
		Button->OnChoiceClicked.BindUObject(this, &UDialogueBoxWidget::HandleChoiceClicked);

		// Le numero affiche correspond a la touche clavier (1 = premier choix).
		UTextBlock* Label = MakeTextBlock(TEXT("Regular"), 18, FLinearColor::White);
		Label->SetText(FText::Format(NSLOCTEXT("Dialogue", "ChoiceFmt", "{0}. {1}"), FText::AsNumber(Index + 1), Choices[Index].Text));
		Button->AddChild(Label);

		if (UVerticalBoxSlot* S = ChoicesBox->AddChildToVerticalBox(Button))
		{
			S->SetPadding(FMargin(0.f, 3.f));
			S->SetHorizontalAlignment(HAlign_Fill);
		}
	}

	ChoicesBox->SetVisibility(Choices.Num() > 0 ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

FEventReply UDialogueBoxWidget::HandlePanelMouseDown(FGeometry MyGeometry, const FPointerEvent& MouseEvent)
{
	if (MouseEvent.GetEffectingButton() == EKeys::LeftMouseButton && !bHasChoices)
	{
		Advance();
	}
	return FEventReply(true);
}

void UDialogueBoxWidget::HandleChoiceClicked(int32 ChoiceIndex)
{
	SelectChoice(ChoiceIndex);
}
