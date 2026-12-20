// © Skillbox, 2026

#include "../LabyrinthQuestSubsystem.h"

#if WITH_EDITOR && WITH_DEV_AUTOMATION_TESTS
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Editor.h"
#include "Engine/GameInstance.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "GameplayEffect.h"
#include "Kismet/GameplayStatics.h"
#include "../LabyrinthEventSubsystem.h"
#include "../LabyrinthQuestDefinition.h"
#include "Misc/AutomationTest.h"
#include "../PlayerAttributeSet.h"
#include "Tests/AutomationEditorCommon.h"
#include "TimerManager.h"

namespace
{
FGameplayTag Tag(const TCHAR* Name)
{
	return FGameplayTag::RequestGameplayTag(FName(Name));
}

AActor* ActorOf(UWorld* World, FName ClassName)
{
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		if (It->GetClass()->GetFName() == ClassName)
		{
			return *It;
		}
	}
	return nullptr;
}

UUserWidget* VisibleWidget(UWorld* World, FName ClassName)
{
	for (TObjectIterator<UUserWidget> It; It; ++It)
	{
		if (It->GetClass()->GetFName() == ClassName && It->GetWorld() == World && It->IsInViewport())
		{
			return *It;
		}
	}
	return nullptr;
}

bool LethalDamage(AActor* Actor)
{
	auto* Component = Actor->FindComponentByClass<UAbilitySystemComponent>();
	if (!Component)
	{
		return false;
	}
	auto* Effect = NewObject<UGameplayEffect>();
	auto& Modifier = Effect->Modifiers.AddDefaulted_GetRef();
	Modifier.Attribute = UPlayerAttributeSet::GetHealthAttribute();
	Modifier.ModifierOp = EGameplayModOp::Override;
	Modifier.ModifierMagnitude = FScalableFloat(0.f);
	Component->ApplyGameplayEffectToSelf(Effect, 1.f, Component->MakeEffectContext());
	return Component->GetNumericAttribute(Modifier.Attribute) == 0.f;
}
}

/** One PIE session: defeat, timeout, travel, victory and replay. Never saves packages. */
class FQuestScenario : public IAutomationLatentCommand
{
public:
	explicit FQuestScenario(FAutomationTestBase* InTest) : Test(InTest) {}

	bool Update() override
	{
		if (FPlatformTime::Seconds() - Started > 90.)
		{
			Test->AddError(FString::Printf(TEXT("Timed out at quest stage %d"), Stage));
			return true;
		}
		UWorld* World = GEditor->PlayWorld;
		if (!World || !World->HasBegunPlay() || World == Leaving.Get())
		{
			return false;
		}
		auto* Player = UGameplayStatics::GetPlayerCharacter(World, 0);
		if (!Player)
		{
			return false;
		}
		auto* Game = World->GetGameInstance();
		auto* Quests = Game->GetSubsystem<ULabyrinthQuestSubsystem>();
		auto* Bus = Game->GetSubsystem<ULabyrinthEventSubsystem>();
		const auto Reach = Tag(TEXT("Quest.ReachZone"));
		const auto Pickup = Tag(TEXT("Quest.PickupWeapon"));
		const auto Kill = Tag(TEXT("Quest.KillBots"));
		const auto Exit = Tag(TEXT("Quest.Exit"));
		const auto Active = ELabyrinthQuestState::Active;
		const auto Completed = ELabyrinthQuestState::Completed;
		const auto At = [Quests](FGameplayTag Id) { return Quests->GetQuestState(Id); };
		auto* Result = VisibleWidget(World, TEXT("WBP_GameResult_C"));
		auto* Banner = VisibleWidget(World, TEXT("WBP_QuestFailed_C"));
		auto* Goal = ActorOf(World, TEXT("BP_Goal_C"));
		if (!Test->TestNotNull(TEXT("Goal"), Goal))
		{
			return true;
		}
		FVector Center, Size;
		Goal->GetActorBounds(true, Center, Size);
		switch (Stage)
		{
		case 0:
			Test->TestEqual(TEXT("Four definitions"), Quests->GetQuestList().Num(), 4);
			Test->TestTrue(TEXT("First quest"), At(Reach).Status == Active);
			Test->TestFalse(TEXT("Prerequisite"), Quests->StartQuest(Kill));
			ExerciseBus(Game, Quests, Bus);
			Player->SetActorLocation(Center, false, nullptr, ETeleportType::TeleportPhysics);
			Test->TestTrue(TEXT("Early gate refused"), World->NextURL.IsEmpty() && At(Reach).Status == Active);
			break;
		case 1:
		case 3:
		case 6:
		{
			auto* Rifle = ActorOf(World, TEXT("BP_WeaponPickup_C"));
			if (!Test->TestNotNull(TEXT("Rifle"), Rifle)) return true;
			Test->TestTrue(TEXT("Fresh run"), At(Reach).Status == Active);
			Player->SetActorLocation(Rifle->GetActorLocation() - FVector(190, 0, 0), false, nullptr, ETeleportType::TeleportPhysics);
			Test->TestTrue(TEXT("Zone before interact"), At(Reach).Status == Completed && At(Pickup).Status == Active);
			Player->SetActorLocation(Rifle->GetActorLocation(), false, nullptr, ETeleportType::TeleportPhysics);
			if (Stage == 3)
			{
				// Shorten the limit on a transient duplicate, never the content asset.
				auto* Copy = DuplicateObject<ULabyrinthQuestDefinition>(Quests->Definitions[Kill], GetTransientPackage());
				Copy->TimeLimitSeconds = 1.25f;
				Quests->Definitions[Kill] = Copy;
			}
			Rifle->ProcessEvent(Rifle->FindFunctionChecked(TEXT("Interact")), nullptr);
			if (!Test->TestTrue(TEXT("Rifle starts timed quest"), At(Kill).Status == Active)) return true;
			if (Stage == 1)
			{
				Test->TestEqual(TEXT("Guard limit"), At(Kill).RemainingSeconds, 180.f);
				Test->TestTrue(TEXT("Death by effect"), LethalDamage(Player));
				Test->TestTrue(TEXT("Death fails quest"), At(Kill).Failure == ELabyrinthQuestFailure::GameEvent);
			}
			else if (Stage == 6)
			{
				Test->TestTrue(TEXT("Restart after timeout"), !Banner && !Result);
			}
			break;
		}
		case 2:
		case 10:
		{
			if (!Result) return false;
			auto* Victory = FindFProperty<FBoolProperty>(Result->GetClass(), TEXT("bVictory"));
			Test->TestTrue(TEXT("Exclusive result"), !Banner && Victory &&
				Victory->GetPropertyValue_InContainer(Result) == (Stage == 10));
			auto* Button = Cast<UButton>(Result->GetWidgetFromName(TEXT("RestartButton")));
			if (!Test->TestNotNull(TEXT("Restart button"), Button)) return true;
			Leaving = World;
			Button->OnClicked.Broadcast();
			break;
		}
		case 4:
			if (!Banner) return false;
			Test->TestTrue(TEXT("Timeout only"), !Result && At(Kill).Failure == ELabyrinthQuestFailure::Timeout);
			Quests->Definitions[Kill] = Original.Get();
			Leaving = World;
			break;
		case 5:
			Test->TestTrue(TEXT("Timer reloads corridor"), At(Reach).Status == Active);
			break;
		case 7:
		{
			auto* Spawner = ActorOf(World, TEXT("BP_BotSpawner_C"));
			if (!Test->TestNotNull(TEXT("Spawner"), Spawner)) return true;
			Spawner->ProcessEvent(Spawner->FindFunctionChecked(TEXT("TrySpawnBot")), nullptr);
			auto* Bots = FindFProperty<FArrayProperty>(Spawner->GetClass(), TEXT("SpawnedBots"));
			if (!Test->TestNotNull(TEXT("Bot list"), Bots)) return true;
			FScriptArrayHelper List(Bots, Bots->ContainerPtrToValuePtr<void>(Spawner));
			if (!List.Num()) return false;
			auto* Bot = Cast<AActor>(CastFieldChecked<FObjectPropertyBase>(Bots->Inner)->GetObjectPropertyValue(List.GetRawPtr(0)));
			if (!Bot || !Test->TestTrue(TEXT("Guard killed by effect"), LethalDamage(Bot))) return true;
			++Kills;
			if (!Test->TestTrue(TEXT("One increment per guard"), At(Kill).Progress[0] == Kills)) return true;
			if (Kills < 3) return false;
			Test->TestTrue(TEXT("Exit enabled"), At(Exit).Status == Active);
			break;
		}
		case 8:
			Leaving = World;
			Player->SetActorLocation(Center, false, nullptr, ETeleportType::TeleportPhysics);
			Test->TestTrue(TEXT("Gate isn't final room"), At(Exit).Status == Active);
			break;
		case 9:
			Test->TestTrue(TEXT("Travel preserves quest"), World->GetMapName().EndsWith(TEXT("L_Labyrinth_Exit"))
				&& At(Exit).Status == Active && At(Kill).Status == Completed);
			Test->TestEqual(TEXT("One subscriber after travel"), Bus->OnEvent.GetAllObjects().Num(), 1);
			Player->SetActorLocation(Center, false, nullptr, ETeleportType::TeleportPhysics);
			Test->TestTrue(TEXT("Final overlap completes exit"), At(Exit).Status == Completed);
			break;
		case 11:
			Test->TestTrue(TEXT("Replay final room"), At(Exit).Status == Active && At(Kill).Status == Completed);
			return true;
		}
		Test->AddInfo(FString::Printf(TEXT("Quest stage %d: %s"), Stage, *World->GetMapName()));
		++Stage;
		return Test->HasAnyErrors();
	}

private:
	void ExerciseBus(UGameInstance* Game, ULabyrinthQuestSubsystem* Main, ULabyrinthEventSubsystem* Bus)
	{
		Original.Reset(Main->Definitions.FindRef(Tag(TEXT("Quest.KillBots"))));
		Main->ResetQuests();
		auto* Other = NewObject<ULabyrinthQuestSubsystem>(Game);
		Bus->OnEvent.AddDynamic(Other, &ULabyrinthQuestSubsystem::ReportEvent);
		const auto Event = Tag(TEXT("Event.Item.Collected"));
		const auto Target = Tag(TEXT("Item.Weapon.Rifle"));
		const auto A = Tag(TEXT("Quest.ReachZone"));
		const auto B = Tag(TEXT("Quest.PickupWeapon"));
		const auto C = Tag(TEXT("Quest.Exit"));
		for (auto Id : {A, B, C})
		{
			auto* Def = NewObject<ULabyrinthQuestDefinition>();
			Def->QuestId = Id;
			Def->bSequentialObjectives = Id != B;
			if (Id == A) Def->NextQuestId = C;
			for (int32 i = 0; i < 2; ++i)
			{
				auto* Obj = NewObject<ULabyrinthQuestObjective>(Def);
				Obj->EventTag = Event;
				Obj->TargetTag = Tag(TEXT("Item.Weapon"));
				Def->Objectives.Add(Obj);
			}
			Other->Definitions.Add(Id, Def);
			Other->JournalOrder.Add(Id);
		}
		Other->StartQuest(A);
		Other->StartQuest(B);
		Bus->PostEvent(Event, Target, 0);
		Bus->PostEvent(Event, Target, -1);
		Bus->PostEvent({}, Target);
		Bus->PostEvent(Event, Tag(TEXT("Enemy.Guard")));
		Bus->PostEvent(Tag(TEXT("Event.Weapon.Hit")), Target);
		Test->TestEqual(TEXT("Invalid events ignored"), Other->States[A].Progress[0], 0);
		Bus->PostEvent(Event, Target, MAX_int32);
		Test->TestTrue(TEXT("Second listener, sequential"), Main->States.IsEmpty() &&
			Other->States[A].Progress == TArray<int32>({1, 0}));
		Test->TestTrue(TEXT("Parallel"), Other->States[B].Status == ELabyrinthQuestState::Completed);
		Bus->PostEvent(Event, Target);
		Test->TestTrue(TEXT("No spill into successor"), Other->States.Contains(C) && Other->States[C].Progress[0] == 0);
		Bus->OnEvent.RemoveDynamic(Other, &ULabyrinthQuestSubsystem::ReportEvent);
		Main->StartQuest(A);
	}

	FAutomationTestBase* Test;
	TWeakObjectPtr<UWorld> Leaving;
	TStrongObjectPtr<ULabyrinthQuestDefinition> Original;
	double Started = FPlatformTime::Seconds();
	int32 Stage = 0;
	int32 Kills = 0;
};

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLabyrinthQuestPIE, "Labyrinth.Quests.PIE",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FLabyrinthQuestPIE::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FEditorLoadMap(TEXT("/Game/Labyrinth/Maps/L_Labyrinth")));
	ADD_LATENT_AUTOMATION_COMMAND(FStartPIECommand(false));
	ADD_LATENT_AUTOMATION_COMMAND(FQuestScenario(this));
	ADD_LATENT_AUTOMATION_COMMAND(FEndPlayMapCommand());
	return true;
}
#endif
