// © Skillbox, 2026

#include "LabyrinthEventSubsystem.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"

void ULabyrinthEventSubsystem::PostEvent(FGameplayTag EventTag, FGameplayTag TargetTag, int32 Count)
{
	if (EventTag.IsValid() && TargetTag.IsValid() && Count > 0)
	{
		OnEvent.Broadcast(EventTag, TargetTag, Count);
	}
}

void ULabyrinthEventLibrary::PostEvent(const UObject* WorldContextObject, FGameplayTag EventTag,
	FGameplayTag TargetTag, int32 Count)
{
	if (UGameInstance* Game = UGameplayStatics::GetGameInstance(WorldContextObject))
	{
		if (auto* Events = Game->GetSubsystem<ULabyrinthEventSubsystem>())
		{
			Events->PostEvent(EventTag, TargetTag, Count);
		}
	}
}
