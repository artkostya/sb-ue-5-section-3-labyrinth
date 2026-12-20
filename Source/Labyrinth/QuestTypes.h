// © Skillbox, 2026

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "QuestTypes.generated.h"

UENUM(BlueprintType)
enum class ELabyrinthQuestState : uint8
{
	Inactive,
	Active,
	Completed,
	Failed
};

UENUM(BlueprintType)
enum class ELabyrinthQuestFailPolicy : uint8
{
	FailMission,
	Continue
};

UENUM(BlueprintType)
enum class ELabyrinthQuestFailure : uint8
{
	None,
	Timeout,
	GameEvent
};

/** Serializable run state. Definitions and timer handles never enter a save. */
USTRUCT(BlueprintType)
struct LABYRINTH_API FLabyrinthQuestRun
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, SaveGame, Category = "Quest")
	FGameplayTag QuestId;

	UPROPERTY(BlueprintReadOnly, SaveGame, Category = "Quest")
	ELabyrinthQuestState Status = ELabyrinthQuestState::Inactive;

	UPROPERTY(BlueprintReadOnly, SaveGame, Category = "Quest")
	TArray<int32> Progress;

	UPROPERTY(BlueprintReadOnly, SaveGame, Category = "Quest")
	int32 CurrentObjective = 0;

	UPROPERTY(BlueprintReadOnly, SaveGame, Category = "Quest")
	float RemainingSeconds = 0.f;

	UPROPERTY(BlueprintReadOnly, SaveGame, Category = "Quest")
	ELabyrinthQuestFailure Failure = ELabyrinthQuestFailure::None;
};

/** One aggregate journal row, in definition display order. */
USTRUCT(BlueprintType)
struct LABYRINTH_API FLabyrinthQuestView
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Quest")
	FName QuestId;

	UPROPERTY(BlueprintReadOnly, Category = "Quest")
	FText Title;

	UPROPERTY(BlueprintReadOnly, Category = "Quest")
	ELabyrinthQuestState State = ELabyrinthQuestState::Inactive;

	UPROPERTY(BlueprintReadOnly, Category = "Quest")
	int32 Progress = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Quest")
	int32 RequiredCount = 0;

	/** Seconds left. Zero when this row has no running timer. */
	UPROPERTY(BlueprintReadOnly, Category = "Quest")
	float RemainingSeconds = 0.f;
};
