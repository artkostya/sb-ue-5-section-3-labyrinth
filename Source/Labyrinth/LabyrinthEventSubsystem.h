// © Skillbox, 2026

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "LabyrinthEventSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FLabyrinthEvent, FGameplayTag, EventTag,
	FGameplayTag, TargetTag, int32, Count);

/** Synchronous, local to one game instance. No retained messages or replay. */
UCLASS()
class LABYRINTH_API ULabyrinthEventSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Game Events")
	FLabyrinthEvent OnEvent;

	void PostEvent(FGameplayTag EventTag, FGameplayTag TargetTag, int32 Count = 1);
};

UCLASS()
class LABYRINTH_API ULabyrinthEventLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Publish to the game instance of the calling Blueprint, including in multi-PIE. */
	UFUNCTION(BlueprintCallable, Category = "Game Events", meta = (WorldContext = "WorldContextObject"))
	static void PostEvent(const UObject* WorldContextObject, FGameplayTag EventTag,
		FGameplayTag TargetTag, int32 Count = 1);
};
