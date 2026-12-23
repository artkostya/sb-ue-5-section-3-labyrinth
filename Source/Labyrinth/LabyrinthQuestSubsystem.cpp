// © Skillbox, 2026

#include "LabyrinthQuestSubsystem.h"

#include "Engine/AssetManager.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "LabyrinthEventSubsystem.h"
#include "LabyrinthQuestDefinition.h"
#include "TimerManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogLabyrinthQuest, Log, All);

namespace
{
bool IsUsable(const ULabyrinthQuestDefinition& Def)
{
	if (!Def.QuestId.IsValid() || Def.Objectives.IsEmpty() || Def.TimeLimitSeconds < 0.f
		|| Def.FailEventTag.IsValid() != Def.FailTargetTag.IsValid())
	{
		return false;
	}
	int64 Total = 0;
	for (const ULabyrinthQuestObjective* Obj : Def.Objectives)
	{
		if (!Obj || !Obj->EventTag.IsValid() || !Obj->TargetTag.IsValid() || Obj->RequiredCount < 1)
		{
			return false;
		}
		Total += Obj->RequiredCount;
	}
	return Total <= MAX_int32;
}

bool ApplyEvent(const ULabyrinthQuestDefinition& Def, FLabyrinthQuestRun& Run,
	FGameplayTag Event, FGameplayTag Target, int32 Count)
{
	if (Event.MatchesTag(Def.FailEventTag) && Target.MatchesTag(Def.FailTargetTag))
	{
		Run.Status = ELabyrinthQuestState::Failed;
		Run.Failure = ELabyrinthQuestFailure::GameEvent;
		return true;
	}
	bool bChanged = false;
	const int32 First = Def.bSequentialObjectives ? Run.CurrentObjective : 0;
	const int32 End = Def.bSequentialObjectives ? First + 1 : Def.Objectives.Num();
	for (int32 Index = First; Index < End; ++Index)
	{
		const ULabyrinthQuestObjective& Obj = *Def.Objectives[Index];
		int32& Progress = Run.Progress[Index];
		if (Progress < Obj.RequiredCount && Obj.MatchesEvent(Event, Target))
		{
			Progress += FMath::Min(Count, Obj.RequiredCount - Progress);
			bChanged = true;
		}
	}
	while (Run.CurrentObjective < Def.Objectives.Num()
		&& Run.Progress[Run.CurrentObjective] >= Def.Objectives[Run.CurrentObjective]->RequiredCount)
	{
		++Run.CurrentObjective;
	}
	if (Run.CurrentObjective == Def.Objectives.Num())
	{
		Run.Status = ELabyrinthQuestState::Completed;
	}
	return bChanged;
}
}

void ULabyrinthQuestSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Events = Collection.InitializeDependency<ULabyrinthEventSubsystem>();
	Events->OnEvent.AddUniqueDynamic(this, &ThisClass::ReportEvent);
	LoadDefinitions();
}

void ULabyrinthQuestSubsystem::Deinitialize()
{
	if (Events.IsValid())
	{
		Events->OnEvent.RemoveDynamic(this, &ThisClass::ReportEvent);
	}
	ClearTimers();
	Super::Deinitialize();
}

void ULabyrinthQuestSubsystem::LoadDefinitions()
{
	UAssetManager& Manager = UAssetManager::Get();
	TArray<FPrimaryAssetId> Assets;
	Manager.GetPrimaryAssetIdList(ULabyrinthQuestDefinition::StaticClass()->GetFName(), Assets);
	for (const FPrimaryAssetId& Id : Assets)
	{
		auto* Def = Cast<ULabyrinthQuestDefinition>(Manager.GetPrimaryAssetPath(Id).TryLoad());
		if (!Def || !IsUsable(*Def) || Definitions.Contains(Def->QuestId))
		{
			UE_LOG(LogLabyrinthQuest, Error, TEXT("Invalid or duplicate quest: %s"), *Id.ToString());
			continue;
		}
		Definitions.Add(Def->QuestId, Def);
		JournalOrder.Add(Def->QuestId);
	}
	JournalOrder.Sort([this](FGameplayTag A, FGameplayTag B)
	{
		const int32 Left = Definitions[A]->DisplayOrder;
		const int32 Right = Definitions[B]->DisplayOrder;
		return Left != Right ? Left < Right : A.GetTagName().LexicalLess(B.GetTagName());
	});
}

void ULabyrinthQuestSubsystem::ResetQuests()
{
	ClearTimers();
	States.Reset();
	OnQuestUpdated.Broadcast();
}

void ULabyrinthQuestSubsystem::ReplayCompletedQuest(FGameplayTag QuestId)
{
	// Only replay a finished chain. A live successor still owns its progress and timer.
	TArray<FGameplayTag> Finished;
	for (FGameplayTag Id = QuestId; States.Contains(Id); Id = Definitions[Id]->NextQuestId)
	{
		if (States[Id].Status != ELabyrinthQuestState::Completed || Finished.Contains(Id))
		{
			return;
		}
		Finished.Add(Id);
	}
	for (const FGameplayTag Id : Finished)
	{
		States.Remove(Id);
	}
	if (!Finished.IsEmpty())
	{
		StartQuest(QuestId);
	}
}

FLabyrinthQuestRun ULabyrinthQuestSubsystem::GetQuestState(FGameplayTag QuestId) const
{
	if (const FLabyrinthQuestRun* State = States.Find(QuestId))
	{
		return *State;
	}
	FLabyrinthQuestRun Result;
	Result.QuestId = QuestId;
	return Result;
}

bool ULabyrinthQuestSubsystem::HasQuestStatus(const UObject* WorldContextObject, FGameplayTag QuestId,
	ELabyrinthQuestState Status)
{
	const auto* Quests = UGameInstance::GetSubsystem<ULabyrinthQuestSubsystem>(
		UGameplayStatics::GetGameInstance(WorldContextObject));
	return Quests && Quests->Definitions.Contains(QuestId) && Quests->GetQuestState(QuestId).Status == Status;
}

bool ULabyrinthQuestSubsystem::StartQuest(FGameplayTag QuestId)
{
	const ULabyrinthQuestDefinition* Def = Definitions.FindRef(QuestId);
	if (!Def || States.Contains(QuestId))
	{
		return false;
	}
	for (const FGameplayTag Required : Def->RequiredQuests)
	{
		const auto* Prior = States.Find(Required);
		if (!Prior || (Prior->Status != ELabyrinthQuestState::Completed
			&& !(Prior->Status == ELabyrinthQuestState::Failed
				&& Definitions[Required]->FailPolicy == ELabyrinthQuestFailPolicy::Continue)))
		{
			return false;
		}
	}
	FLabyrinthQuestRun& Run = States.Add(QuestId);
	Run.QuestId = QuestId;
	Run.Status = ELabyrinthQuestState::Active;
	Run.Progress.Init(0, Def->Objectives.Num());
	Run.RemainingSeconds = Def->TimeLimitSeconds;
	UE_LOG(LogLabyrinthQuest, Log, TEXT("Started %s"), *QuestId.ToString());
	if (Run.RemainingSeconds > 0.f)
	{
		auto& Timers = GetGameInstance()->GetTimerManager();
		auto Expiry = FTimerDelegate::CreateUObject(this, &ThisClass::Expire, QuestId);
		Timers.SetTimer(Deadlines.Add(QuestId), Expiry, Run.RemainingSeconds, false);
		if (!Timers.IsTimerActive(Clock))
		{
			Timers.SetTimer(Clock, this, &ThisClass::TickTimers, 1.f, true);
		}
	}
	OnQuestUpdated.Broadcast();
	return true;
}

void ULabyrinthQuestSubsystem::ReportEvent(FGameplayTag EventTag, FGameplayTag TargetTag, int32 Count)
{
	// Finish the whole pass before starting successors or calling user code.
	TArray<FLabyrinthQuestRun> Finished;
	bool bChanged = false;
	for (const FGameplayTag Id : JournalOrder)
	{
		FLabyrinthQuestRun* Run = States.Find(Id);
		if (!Run || Run->Status != ELabyrinthQuestState::Active
			|| !ApplyEvent(*Definitions[Id], *Run, EventTag, TargetTag, Count))
		{
			continue;
		}
		bChanged = true;
		if (Run->Status != ELabyrinthQuestState::Active)
		{
			StopTimer(Id);
			Run->RemainingSeconds = 0.f;
			Finished.Add(*Run);
		}
	}
	if (bChanged)
	{
		OnQuestUpdated.Broadcast();
		for (const auto& Snapshot : Finished)
		{
			NotifyFinished(Snapshot);
		}
	}
}

void ULabyrinthQuestSubsystem::NotifyFinished(const FLabyrinthQuestRun& Snapshot)
{
	const auto& Def = *Definitions[Snapshot.QuestId];
	if (Snapshot.Status == ELabyrinthQuestState::Completed)
	{
		OnQuestCompleted.Broadcast(Snapshot);
	}
	else
	{
		OnQuestFailed.Broadcast(Snapshot);
		if (Def.FailPolicy == ELabyrinthQuestFailPolicy::FailMission)
		{
			if (Snapshot.Failure == ELabyrinthQuestFailure::Timeout)
			{
				OnMissionTimeout.Broadcast();
			}
			return;
		}
	}
	if (Def.NextQuestId.IsValid() && States.Contains(Snapshot.QuestId))
	{
		StartQuest(Def.NextQuestId);
	}
}

void ULabyrinthQuestSubsystem::ClearTimers()
{
	FTimerManager& Timers = GetGameInstance()->GetTimerManager();
	for (auto& Pair : Deadlines)
	{
		Timers.ClearTimer(Pair.Value);
	}
	Deadlines.Reset();
	Timers.ClearTimer(Clock);
}

void ULabyrinthQuestSubsystem::StopTimer(FGameplayTag Id)
{
	FTimerHandle Handle;
	if (Deadlines.RemoveAndCopyValue(Id, Handle))
	{
		auto& Timers = GetGameInstance()->GetTimerManager();
		Timers.ClearTimer(Handle);
		if (Deadlines.IsEmpty())
		{
			Timers.ClearTimer(Clock);
		}
	}
}

void ULabyrinthQuestSubsystem::Expire(FGameplayTag Id)
{
	StopTimer(Id);
	auto& Run = States[Id];
	Run.RemainingSeconds = 0.f;
	Run.Status = ELabyrinthQuestState::Failed;
	Run.Failure = ELabyrinthQuestFailure::Timeout;
	const auto Snapshot = Run;
	OnQuestUpdated.Broadcast();
	NotifyFinished(Snapshot);
}

void ULabyrinthQuestSubsystem::TickTimers()
{
	for (const auto& Pair : Deadlines)
	{
		States[Pair.Key].RemainingSeconds = FMath::Max(0.f,
			GetGameInstance()->GetTimerManager().GetTimerRemaining(Pair.Value));
	}
	OnQuestUpdated.Broadcast();
}

TArray<FLabyrinthQuestView> ULabyrinthQuestSubsystem::GetQuestList() const
{
	TArray<FLabyrinthQuestView> Result;
	for (const FGameplayTag Id : JournalOrder)
	{
		const auto& Def = *Definitions[Id];
		auto& View = Result.AddDefaulted_GetRef();
		View.QuestId = Id.GetTagName();
		View.Title = Def.Title;
		for (const auto& Obj : Def.Objectives)
		{
			View.RequiredCount += Obj->RequiredCount;
		}
		if (const auto* Run = States.Find(Id))
		{
			View.State = Run->Status;
			View.RemainingSeconds = Run->RemainingSeconds;
			for (const int32 Value : Run->Progress)
			{
				View.Progress += Value;
			}
		}
	}
	return Result;
}

