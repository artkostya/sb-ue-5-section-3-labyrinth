// © Skillbox, 2026

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "QuestTypes.h"
#include "LabyrinthQuestDefinition.generated.h"

/** Shared, read-only at runtime. Per-player counters belong to FLabyrinthQuestRun. */
UCLASS(BlueprintType, Blueprintable, EditInlineNew, DefaultToInstanced)
class LABYRINTH_API ULabyrinthQuestObjective : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective", meta = (Categories = "Event"))
	FGameplayTag EventTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective")
	FGameplayTag TargetTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective", meta = (ClampMin = "1"))
	int32 RequiredCount = 1;

	UFUNCTION(BlueprintNativeEvent, Category = "Objective")
	bool MatchesEvent(FGameplayTag InEvent, FGameplayTag InTarget) const;
	virtual bool MatchesEvent_Implementation(FGameplayTag InEvent, FGameplayTag InTarget) const
	{
		return InEvent.MatchesTag(EventTag) && InTarget.MatchesTag(TargetTag);
	}
};

UCLASS(BlueprintType)
class LABYRINTH_API ULabyrinthQuestDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest", meta = (Categories = "Quest"))
	FGameplayTag QuestId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest")
	FText Title;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest")
	int32 DisplayOrder = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest", meta = (Categories = "Quest"))
	TArray<FGameplayTag> RequiredQuests;

	UPROPERTY(EditAnywhere, Instanced, BlueprintReadOnly, Category = "Quest")
	TArray<TObjectPtr<ULabyrinthQuestObjective>> Objectives;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest")
	bool bSequentialObjectives = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest", meta = (Categories = "Quest"))
	FGameplayTag NextQuestId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Failure", meta = (ClampMin = "0"))
	float TimeLimitSeconds = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Failure")
	ELabyrinthQuestFailPolicy FailPolicy = ELabyrinthQuestFailPolicy::FailMission;

	/** Optional. Set both tags to fail this quest on a matching game event. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Failure", meta = (Categories = "Event"))
	FGameplayTag FailEventTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Failure")
	FGameplayTag FailTargetTag;
};
