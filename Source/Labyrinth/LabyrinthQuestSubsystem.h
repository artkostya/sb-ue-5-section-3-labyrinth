// © Skillbox, 2026

#pragma once

#include "CoreMinimal.h"
#include "QuestTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "LabyrinthQuestSubsystem.generated.h"

class ULabyrinthQuestDefinition;
class ULabyrinthEventSubsystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnQuestUpdated);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLabyrinthQuestFinished, const FLabyrinthQuestRun&, Quest);

UCLASS()
class LABYRINTH_API ULabyrinthQuestSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	void Initialize(FSubsystemCollectionBase& Collection) override;
	void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "Quest")
	bool StartQuest(FGameplayTag QuestId);

	UFUNCTION(BlueprintCallable, Category = "Quest")
	void ResetQuests();

	/** Replay a finished stage without disturbing prerequisites or a live stage during travel. */
	UFUNCTION(BlueprintCallable, Category = "Quest")
	void ReplayCompletedQuest(FGameplayTag QuestId);

	UFUNCTION(BlueprintPure, Category = "Quest")
	FLabyrinthQuestRun GetQuestState(FGameplayTag QuestId) const;

	UFUNCTION(BlueprintPure, Category = "Quest", meta = (WorldContext = "WorldContextObject"))
	static bool HasQuestStatus(const UObject* WorldContextObject, FGameplayTag QuestId, ELabyrinthQuestState Status);

	UFUNCTION(BlueprintCallable, Category = "Quest")
	TArray<FLabyrinthQuestView> GetQuestList() const;

	UPROPERTY(BlueprintAssignable, Category = "Quest")
	FOnQuestUpdated OnQuestUpdated;

	UPROPERTY(BlueprintAssignable, Category = "Quest")
	FOnLabyrinthQuestFinished OnQuestCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Quest")
	FOnLabyrinthQuestFinished OnQuestFailed;

	UPROPERTY(BlueprintAssignable, Category = "Quest")
	FOnQuestUpdated OnMissionTimeout;

private:
	friend class FQuestScenario;

	UPROPERTY(Transient)
	TMap<FGameplayTag, TObjectPtr<ULabyrinthQuestDefinition>> Definitions;

	UPROPERTY(SaveGame)
	TMap<FGameplayTag, FLabyrinthQuestRun> States;

	TArray<FGameplayTag> JournalOrder;
	TWeakObjectPtr<ULabyrinthEventSubsystem> Events;
	FTimerHandle Clock;
	TMap<FGameplayTag, FTimerHandle> Deadlines;

	void LoadDefinitions();
	void ClearTimers();
	void StopTimer(FGameplayTag Id);
	void Expire(FGameplayTag Id);
	void TickTimers();
	void NotifyFinished(const FLabyrinthQuestRun& Snapshot);

	UFUNCTION()
	void ReportEvent(FGameplayTag EventTag, FGameplayTag TargetTag, int32 Count);
};
