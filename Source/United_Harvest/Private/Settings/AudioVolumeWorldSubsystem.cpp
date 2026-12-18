// Reglages : applique le volume a chaque debut de niveau.

#include "Settings/AudioVolumeWorldSubsystem.h"
#include "Settings/AudioVolumeSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

bool UAudioVolumeWorldSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	// Uniquement en jeu (pas dans les mondes de l'editeur ou des apercus).
	const UWorld* World = Cast<UWorld>(Outer);
	return World && World->IsGameWorld() && Super::ShouldCreateSubsystem(Outer);
}

void UAudioVolumeWorldSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	if (UGameInstance* GameInstance = InWorld.GetGameInstance())
	{
		if (UAudioVolumeSubsystem* Volume = GameInstance->GetSubsystem<UAudioVolumeSubsystem>())
		{
			Volume->ApplyAll(&InWorld);
		}
	}
}
