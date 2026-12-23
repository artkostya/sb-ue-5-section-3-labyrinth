# Quests through gameplay events

**English** | [Русский](Quests.ru.md)

Start Play on `L_Labyrinth`. Approach the rifle: **Reach the zone** turns green before you press `E`. After pickup you have 180 game seconds for two blue guards. Pass the gate. On `L_Labyrinth_Exit` defeat six red guards (**Kill the red guards**, no timer). When **Reach the exit** activates, enter `ExitGoal`. If you are already inside, leave and enter again.

## Who is responsible for what

- [ULabyrinthEventSubsystem](Source/Labyrinth/LabyrinthEventSubsystem.h) broadcasts events within one `GameInstance`. A Blueprint calls `Post Event` from `Game Events`; C++ can call `PostEvent` on the subsystem directly. Publishing is synchronous, with no history. If no quests are active, other subscribers still receive the event.
- [ULabyrinthQuestDefinition](Source/Labyrinth/LabyrinthQuestDefinition.h) describes a quest. [Data/Quests](Content/Labyrinth/Data/Quests) holds five `DA_Quest_*`. Each contains `ULabyrinthQuestObjective` objects. Counters are not written into the assets.
- [ULabyrinthQuestSubsystem](Source/Labyrinth/LabyrinthQuestSubsystem.cpp) loads definitions through the Asset Manager, binds `ReportEvent` to `OnEvent` in `Initialize` and unbinds in `Deinitialize`. Both objects survive `Open Level`. They do not need to be placed on the map.
- [FLabyrinthQuestRun](Source/Labyrinth/QuestTypes.h) stores the ID, status, counters, index of the first incomplete objective, remaining time and fail reason. `GetQuestState(QuestId)` returns a snapshot. The fields are marked `SaveGame`, but disk save and restore after quitting the game are not implemented. Data is not replicated.

## What the graphs publish

In each example `Count = 1`. The first tag describes the action, the second the object or place. None of these actors chooses the active quest.

1. `BP_LocationVolume → ActorBeginOverlap`: after casting to `BP_LabyrinthCharacter` it publishes `Event.Location.Reached` and the `LocationTag` value. On the `RifleZone` instance this is `Location.RifleZone`. Center `(930, 240, 80)`, `BoxExtent = (210, 210, 180)` cm. It covers the rifle `InteractVolume` with 80 cm half-extents. If you move the rifle, move the zone too.
2. `BP_WeaponPickup → Interact`: after `GrantWeapon` it checks `bHasWeapon`, publishes `Event.Item.Collected` + `Item.Weapon.Rifle`, then destroys the pickup. Walking up does not grant the weapon.
3. `BP_BotSpawner → HandleBotDied`: only a successful `Remove Item` from `SpawnedBots` publishes `Event.Enemy.Defeated` with the spawner's `BotTag` (`Enemy.Guard.Blue` or `Enemy.Guard.Red`). A second call for the same dead guard does not score. `RequiredCount` on `DA_Quest_KillBotsRed` equals `MaxTotalBots` on `Spawner_GuardRed` (6), not the live limit `MaxBots` (3). If you change the total limit, update the objective and run the test.
4. `BP_Goal` publishes `Event.Location.Reached`. At the gate `Location.ExitGate`, `CanEnterExit` requires a completed `Quest.KillBots`. In the final zone the `Location.ExitRoom` event counts only for an active `Quest.Exit`. Then `CanResolveExit` checks its `Completed` status, `NS_GoalFlash` plays, a delay runs and `ResolveRun` fires.
5. When the player dies, GAS calls `BP_BaseCharacter.HandleHealthDepleted`. In the override `BP_LabyrinthCharacter.HandleDeathPresentation`, `Event.Player.Died` + `Character.Player` is published before `ShowDefeat`. The old graph of the same name as the `OnHealthDepleted` delegate in the child graph is not a GAS subscription point.

## How an event is counted

`PostEvent` drops empty tags and `Count <= 0`. `ReportEvent` checks active quests. First it checks the `FailEventTag` and `FailTargetTag` pair, then objective conditions. The default `MatchesEvent` checks both incoming tags through `MatchesTag`: objective `Item.Weapon` matches `Item.Weapon.Rifle`; the reverse is false. Quest IDs, unlike filters, are compared exactly.

With `Sequential Objectives` an event is counted only by the current objective. In parallel mode it is counted by every matching incomplete objective. For example, if two items remain on the first objective, an event with `Count = 5` gives it two. The remainder does not carry over to the next sequential objective. The next quest starts after the event is processed, not inside the objective walk.

`StartQuest` checks `RequiredQuests`. Starting an already started or completed quest again does not reset counters. `NextQuestId` starts the follow-up. With `Continue` a failed predecessor still allows continuation; with `FailMission` the chain stops. Each quest with a limit has its own timer. While timers exist, a shared one-second timer updates the journal. `Tick` is not needed for this.

`WBP_QuestPanel` is bound to `OnQuestUpdated` and calls `GetQuestList` in `DisplayOrder`. The row count is the sum across objectives. Green means completed, red means failed. For a targeted reaction, `OnQuestCompleted` and `OnQuestFailed` are available with a state snapshot.

On `DA_Quest_KillBotsBlue` and `DA_Quest_KillBotsRed`, death gives reason `GameEvent` and the `Defeat` screen. Only the blue quest has a timer. `OnMissionTimeout` arrives only with `FailMission` and a timeout. `BP_LabyrinthHUD` checks that the player is alive, asks GameMode for `ClaimMissionTimeout` and shows `MISSION IS FAILED` for five seconds. The `bRunFinished` flag prevents a second outcome.

On `L_Labyrinth` the GameMode resets the run and starts `Quest.ReachZone`. `Quest.KillBots` has an empty `NextQuestId`: only after travel to `L_Labyrinth_Exit` does the GameMode start `Quest.KillBotsRed` and give the new character a rifle. A completed `Quest.KillBots` is required, so start on the first map to check the whole chain. `Quest.KillBotsRed` starts `Quest.Exit` through `NextQuestId`. After victory, `Restart` reloads the second map: `ReplayCompletedQuest` resets the completed chain from the red quest and keeps first-map results. After defeat the corridor loads.

## How to add a quest without changing pickups

Example: an extra "Find the weapon" quest should count any weapon type in parallel with the main chain.

1. In Project Settings → Gameplay Tags add `Quest.FindWeapon`. Project tags live in [DefaultGameplayTags.ini](Config/DefaultGameplayTags.ini).
2. In `/Game/Labyrinth/Data/Quests` create a Data Asset of class `LabyrinthQuestDefinition`, name it `DA_Quest_FindWeapon`. Set `QuestId = Quest.FindWeapon`, `Title`, `DisplayOrder = 10`. Leave `RequiredQuests` and `NextQuestId` empty.
3. In `Objectives` add `LabyrinthQuestObjective`. Set `Description`, `EventTag = Event.Item.Collected`, `TargetTag = Item.Weapon`, `RequiredCount = 1`. Save the asset and start a new PIE. The type and scan folder are set in [DefaultGame.ini](Config/DefaultGame.ini). For a custom condition you can create a child Blueprint of the objective and override `MatchesEvent` without changing state.
4. On the corridor start branch, after the main `StartQuest`, call `StartQuest(Quest.FindWeapon)` on the same subsystem. One successful `E` now completes both `PickupWeapon` and `FindWeapon`. A pickup before the quest starts is not counted retroactively.

If you need a new event source, place `Post Event` **after the confirmed action**. For example, when three items are successfully granted, choose `Event.Item.Collected`, the specific item tag and `Count = 3`. Do not call `ReportEvent` by hand and do not publish again from the UI.

## Second subscriber: logging example

In a separate actor Blueprint, on `BeginPlay` get the `Labyrinth Event Subsystem` of the current Game Instance. Use `Bind Event to On Event` and create a handler with pins `EventTag`, `TargetTag`, `Count`. Convert the tags to strings, join them through `Format Text` with the template `{Event} / {Target} × {Count}` and output `Print Text` with `Print to Log`. On `EndPlay` call `Unbind Event from On Event` with the same handler. Do not use `Unbind All`: that would also disconnect the quests.

Check on an early entry into `Location.ExitGate`: the message will be in the log, but the exit stays closed. This example does not add a permanent logger to the project.
