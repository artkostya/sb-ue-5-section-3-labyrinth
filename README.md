# Labyrinth

**English** | [Русский](README.ru.md)

**Labyrinth** is a third-person stealth shooter developed with Unreal Engine 5.4.4. The player moves through a sci-fi corridor: a lever opens a door for a few seconds, a crate on a pressure plate holds a lifting gate, and a laser wakes a turret. Crouch narrows a guard's sight. Sprint widens it and spends stamina. A rifle pickup grants a shot that damages guards, pushes the player on a hit, and stuns the turret. The quest journal starts on `Reach the zone`. The corridor goal opens `L_Labyrinth_Exit` while the active quest is `Exit`. The goal in that room shows `Victory`. Zero health ragdolls the character and shows `Defeat`. The `Kill the guards` timer shows `MISSION IS FAILED`.

Corridor actors are Blueprint. Health, stamina, and quests live in the `Labyrinth` module: `UPlayerAttributeSet` and `ULabyrinthQuestSubsystem`. Level art is Modular Sci-Fi MegaKit (CC0). Door, laser, turret, and ambience sounds are Kenney Sci-Fi Sounds (CC0).

## Table of Contents

- [Demo](#demo)
- [Requirements and Setup](#requirements-and-setup)
- [Map and Gameplay Loop](#map-and-gameplay-loop)
- [Controls](#controls)
- [Gameplay Mechanics](#gameplay-mechanics)
  - [Health and Defeat](#health-and-defeat)
  - [Stealth, Sprint, and Stamina](#stealth-sprint-and-stamina)
  - [Rifle](#rifle)
  - [Quests](#quests)
  - [Lever and Timed Door](#lever-and-timed-door)
  - [Crate, Plate, and Gate](#crate-plate-and-gate)
  - [Laser and Turret](#laser-and-turret)
  - [Health Pickup](#health-pickup)
  - [Note and PIN](#note-and-pin)
  - [Goal and the Exit Room](#goal-and-the-exit-room)
  - [Environment](#environment)
- [Data](#data)
- [PIE Checklist](#pie-checklist)
- [User Interface](#user-interface)
  - [HUD](#hud)
  - [PIN Keypad](#pin-keypad)
  - [Result Screen](#result-screen)
- [Project Architecture](#project-architecture)
- [Directory Structure](#directory-structure)

## Demo

### Screenshots

Save new frames into `Docs/Media/Screenshots`. The door frame is already in the folder. The other six lines are placeholders.

#### Timed Door

The character walks through the open door.

![Timed door](Docs/Media/Screenshots/timed_door.png)

#### Guard on Patrol

A `BP_Guard` walking its patrol in the corridor.

![Guard on patrol](Docs/Media/Screenshots/guard_patrol.png)

*Placeholder. Save the PIE frame as `Docs/Media/Screenshots/guard_patrol.png`.*

#### Crouch

The character crouched with Left Ctrl, near the patrolling guard.

![Crouch](Docs/Media/Screenshots/crouch.png)

*Placeholder. Save the PIE frame as `Docs/Media/Screenshots/crouch.png`.*

#### Muzzle Flash and Decal

A rifle shot: `NS_MuzzleFlash` at the weapon and the impact decal on the wall.

![Muzzle flash and decal](Docs/Media/Screenshots/muzzle_decal.png)

*Placeholder. Save the PIE frame as `Docs/Media/Screenshots/muzzle_decal.png`.*

#### Quest Journal

The journal while `Kill the guards` is active: `0 / 3` and the timer.

![Quest journal](Docs/Media/Screenshots/quest_journal.png)

*Placeholder. Save the PIE frame as `Docs/Media/Screenshots/quest_journal.png`.*

#### Mission Failed

The `MISSION IS FAILED` banner after the `Kill the guards` timer expires.

![Mission failed](Docs/Media/Screenshots/mission_failed.png)

*Placeholder. Save the PIE frame as `Docs/Media/Screenshots/mission_failed.png`.*

#### Victory on the Exit Map

The `Victory` screen and the `Restart` button on `L_Labyrinth_Exit`.

![Exit victory](Docs/Media/Screenshots/exit_victory.png)

*Placeholder. Save the PIE frame as `Docs/Media/Screenshots/exit_victory.png`.*

### Video

Record one walkthrough and save it as `Docs/Media/Videos/gameplay_demo.mp4`. The file in that path today is the older corridor demo. Replace it with this take.

The run starts on `Reach the zone`. Shots 8–11 are recorded while `Kill the guards` or `Reach the exit` is the active row.

1. Play on `L_Labyrinth`. Hold on the journal: `Reach the zone`, `0 / 1`, and three dim rows under it.
2. Press `E` at the lever and walk through the door before the three seconds end.
3. Hold Left Ctrl and pass the patrolling guard in crouch.
4. Release Ctrl, hold Left Shift, and sprint. The stamina bar falls. The footsteps switch to the run sound.
5. Press `E` next to `BP_WeaponPickup`. The rifle appears on the player's back, and the ammo widget shows `10` in the magazine and `30` spare.
6. Press `1` to draw the rifle and fire at a wall. Keep the muzzle flash and the decal in frame.
7. Fire at the turret. It goes quiet, and `NS_TurretStun` plays.
8. While `Kill the guards` is active, hold on the journal at `0 / 3` with the seconds counting down.
9. Let that timer expire. Hold on `MISSION IS FAILED` until the map loads `L_Labyrinth` again. For a short take, set `TimeLimitSeconds` in `DA_Quest_KillBots` to `15`, then put `180` back.
10. With `Exit` active, walk into the corridor `BP_Goal`. `L_Labyrinth_Exit` opens without pressing Stop. The journal still shows `Reach the exit`.
11. Walk into the goal in the exit room. Hold on `Victory` and `Restart`.

*Placeholder. Save the recording as `Docs/Media/Videos/gameplay_demo.mp4`.*

## Requirements and Setup

### Requirements

- Unreal Engine **5.4.4**.
- The `Labyrinth.uproject` project file.

### Launching the Project

1. Open `Labyrinth.uproject` in Unreal Engine 5.4.4.
2. Wait for the project and its shaders to finish loading.
3. Press **Play**.

The editor and game startup map is `Content/Labyrinth/Maps/L_Labyrinth`. Its game mode is `BP_LabyrinthGameMode`, and its pawn is `BP_LabyrinthCharacter`.

`L_PinTest` and `L_WireTest` in the same folder were built to check individual actors. The run uses `L_Labyrinth` and `L_Labyrinth_Exit`.

## Map and Gameplay Loop

| Map | GameMode | Purpose |
| --- | --- | --- |
| `L_Labyrinth` | `BP_LabyrinthGameMode` | Corridor, `Spawner_Guard`, and the goal that opens the exit room |
| `L_Labyrinth_Exit` | `BP_LabyrinthGameMode` | Exit corridors, `Spawner_GuardRed`, and the goal that ends the run |

Level links on the corridor are instance properties: the lever and the plate point at `ControlActor`, the laser points at `TargetTurret`, and the keypad points at the exit door.

1. On `L_Labyrinth`, the GameMode resets the run and starts `Quest.ReachZone`. Progress survives travel to the exit room.
2. `E` at the lever opens the first door. That door's `OpenSeconds` is `3`, then it closes.
3. The crate is picked up with `E` and placed on the plate. While the plate holds something, the gate stays up.
4. Left Ctrl crouches. Left Shift sprints when the character is not crouched. Both spend stamina.
5. The laser wakes `BP_Turret`. Without a rifle, the left mouse button stuns it for `StunSeconds` = `3`. With a rifle, the same button fires `GA_Shoot`.
6. Pressing `E` in range of `BP_WeaponPickup` grants `GA_Shoot` once and fills the magazine from `DA_Weapon`. The rifle stays on the player's back until they press `1`.
7. `BP_BotSpawner` reports each guard death. The quest subsystem credits matching active objectives.
8. At the corridor gate `BP_Goal` reports `Location.ExitGate`. The GameMode allows travel to `L_Labyrinth_Exit` while `Quest.Exit` is active.
9. In the second room `Location.ExitRoom` completes `Quest.Exit`, followed by `NS_GoalFlash`, a delay and `ResolveRun` with victory.
10. Zero health triggers ragdoll, `Event.Player.Died` and `Defeat`. Restart returns to the corridor after defeat and replays the exit room after victory.

## Controls

Input uses Enhanced Input and the `IMC_Labyrinth` mapping context in `Content/Labyrinth/Core/EnhacedInput`.

| Action | Input Action | Controls |
| --- | --- | --- |
| Movement | `IA_Move` | WASD |
| Look | `IA_Look` | Mouse |
| Jump | `IA_Jump` | Space |
| Interact | `IA_Interact` | E |
| Crouch | `IA_Stealth` | Left Ctrl |
| Sprint | `IA_Sprint` | Left Shift |
| Equip | `IA_Equip` | 1 |
| Fire | `IA_Fire` | Left mouse button |
| Reload | `IA_Reload` | R |

`BP_LabyrinthCharacter` is a third-person character. The camera follows the mannequin, and the body turns to match the movement direction.

`E` calls `Interact` on the actor in `CurrentInteract` when that actor implements `BPI_Ineractable`. While a crate is carried (`CarriedCrate`), the same `E` only drops it.

Before the rifle pickup, the left mouse button calls `TryStunTurret`: a line trace on the `Laser` channel. A hit on `BP_Turret` calls `Stun`. That trace deals no damage. After the pickup, the left mouse button fires `GA_Shoot`.

Crouch and sprint start only while `Stamina` is above zero.

## Gameplay Mechanics

### Health and Defeat

Character health is the `Health` and `MaxHealth` attributes on `PlayerAttributeSet`. Starting values are 100 in `DT_PlayerAttributes`. `BPC_HealthComponent` reads them with `GetHealth` and `GetMaxHealth`.

- A hit applies `GE_Damage`. `Data.Damage` is the negative of `DA_Combat.Damage` (25).
- The same hit calls `ReceiveImpulse`. Horizontal push is `ImpulseStrength` 900. Upward push is `ImpulseUp` 280.
- A medkit applies `GE_Heal`. `Data.Heal` is `HealAmount` (50).
- At zero, `PlayerAttributeSet` broadcasts `OnHealthDepleted`. `BP_BaseCharacter.HandleHealthDepleted` calls the player's `HandleDeathPresentation`, which publishes `Event.Player.Died` + `Character.Player` before `ShowDefeat`. `DA_Quest_KillBots` defines the failure condition.

The `bRunFinished` flag on the game mode is set on the first outcome. A victory after that does not become a defeat, and a defeat does not become a victory.

### Stealth, Sprint, and Stamina

`DA_Movement` on `BP_BasePlayerCharacter` sets `WalkSpeed` 400, `CrouchSpeed` 200, and `SprintSpeed` 650.

`IA_Stealth.Started` requests `Crouch` and sets `MaxWalkSpeedCrouched` from `CrouchSpeed`. `OnStartCrouch` adds `State.Stealth` only when the character actually crouches. `Completed` and `Canceled` call `StopStealth` to cancel the request and clear the tag. `IA_Sprint` Started, when `State.Stealth` is absent, sets `MaxWalkSpeed` from `SprintSpeed` and adds `State.Sprinting`. Completed restores `WalkSpeed` and removes the tag.

`ABP_Manny` selects `BS_Crouch` from `bIsCrouched` before the rifle slot. `GE_StealthVisual` activates `GCN_Stealth` for partial camouflage, a blue rim, scan band, sound and a local vignette. It has no period, changes no attributes and does not make the player invisible to AI. [Setup and PIE checks (Russian)](Stealth.md).

`AIC_Guard` calls `UpdateSightRadius`. The radius is `StealthSightRadius` 500 while `State.Stealth` is set, `SprintSightRadius` 2200 while `State.Sprinting` is set, and `SightRadius` 1200 otherwise.

`BS_MM_WalkRun` takes notifies from the highest-weighted animation only. At the regular speed of 400 cm/s that is already `MM_Run_Fwd`. Its six `AN_Footstep` events were restored at the `L` and `R` markers, matching the setup in `MM_Walk_Fwd`. Each event calls `Footstep` on the player. The downward trace now extends 120 cm from the capsule center; the old 80 cm trace fell short of the standing half-height of 90 cm.

`Footstep` selects the `Metal` or `Concrete` row of `DT_Footsteps` from the floor's physical material, falling back to `Metal` on a miss. `State.Sprinting` selects `SprintSound`; otherwise the step uses `WalkSound`. `EmitFootstep` plays the sound and reports noise to guards.

Stamina starts at 100. Three infinite effects tick once per second:

| Effect | Change | While |
| --- | --- | --- |
| `GE_StaminaRegen` | +10 | `State.Sprinting` is absent |
| `GE_StealthStamina` | −15 | `State.Stealth` is set |
| `GE_SprintStamina` | −20 | `State.Sprinting` is set |

`OnStaminaDepleted` calls `HandleStaminaDepleted`. Sprint drops back to `WalkSpeed` and loses `State.Sprinting`. Crouch calls `UnCrouch` and loses `State.Stealth`.

### Rifle

`BP_WeaponPickup` calls `GrantWeapon` to grant `GA_Shoot` once, fill the magazine and reserve (10/30), attach the rifle to the player's back and set `bHasWeapon`. Press `1` to draw or holster it. Press `R` to reload a partially empty magazine when spare rounds remain.

`Hidden in Game` is off on the player's `WeaponMesh`. It previously kept the rifle hidden even after `Set Visibility(true)`. `BeginPlay` hides the mesh until `GrantWeapon` shows it. All three `AttachWeapon` calls targeting `clavicle_r` use the location and rotation from `BP_BaseCharacter → WeaponMesh` so the rifle returns to the same position.

**Check in `L_Labyrinth`:** walk, hold Shift, then stop. The footstep sound should change during the sprint and stop when stationary. Pick up the rifle with `E`, then press `1` twice, letting each montage finish. Check that the rifle is visible on the back, in the hands, then on the back again.

Outside PIE, run `Scripts/run_python.sh Scripts/fix_rifle_footsteps.py` for a read-only asset check. Expect `RIFLE_FOOTSTEPS_OK`. Prefix the command with `BP_REPAIR=1` to reapply the fixes to the original assets.

`GA_Shoot` traces `TraceDistance` 5000. The cooldown is `GE_ShootCooldown`, duration `Cooldown` 0.75. A hit on a character applies `GE_Damage` and `ReceiveImpulse`. A shot plays `MS_Shoot` and `NS_MuzzleFlash`. A wall hit plays `MS_Impact`, `NS_Impact`, and the decal.

A hit also sends `Event.Weapon.Hit` to the hit actor. `BP_Turret` grants `GA_TurretStun` on `BeginPlay`. That ability triggers on the event and calls the turret's `Stun`. `GA_Shoot` does not cast to `BP_Turret` and does not call `Stun`.

`WBP_AmmoBar` shows the rounds in the magazine and the spare rounds.

### Quests

Actors call `Post Event(EventTag, TargetTag, Count)` on the independent `ULabyrinthEventSubsystem` bus. `ULabyrinthQuestSubsystem::ReportEvent` listens and matches both tags against active objectives. `Data/Quests/DA_Quest_*` stores definitions. The game instance owns progress for the current run.

1. `Quest.ReachZone`: enter `RifleZone` on the approach to the rifle.
2. `Quest.PickupWeapon`: collect the rifle with `E`.
3. `Quest.KillBots`: defeat three guards within 180 seconds. On timeout, the HUD shows `MISSION IS FAILED`, blocks input and reloads `L_Labyrinth` after five seconds. Player death shows only `Defeat`.
4. `Quest.Exit`: pass the gate and reach the goal in the second room.

`WBP_QuestPanel` refreshes on `OnQuestUpdated`. `GetQuestList` uses `DisplayOrder`. Active rows are bright, completed rows green, inactive rows dim and failed rows red. A timer refreshes the countdown once per second.

[Quest setup, listener example, build and test commands (Russian)](Quests.md). `Labyrinth.Quests.PIE` covers both maps. `check_quest_journal.py` checks the row titles and colors in UMG.

### Lever and Timed Door

`BP_Lever`, `BP_Door`, and `BP_LiftingGate` are linked through `BP_ControlActor`. The lever, the plate, and the keypad each have a `ControlActor` field that points at a door or a gate. `OnControl` with `bActive` = true opens them.

`BP_Door`:

- `bStartClosed` sets whether the door begins closed.
- `OpenForDuration` rotates the door to `OpenRotation` and sets `bIsOpen`.
- When `OpenSeconds` is greater than zero, the `CloseTimer` calls `CloseDoor` after that many seconds.
- When `OpenSeconds` is zero, the door stays open.

On `L_Labyrinth`, the lever door has `OpenSeconds` = `3`. The PIN door has `OpenSeconds` = `0`.

Opening and closing the door play `SA_Door` (`S_DoorOpen_001`, `S_DoorClose_001`). The door mesh is `Door_Simple`.

### Crate, Plate, and Gate

`BP_Crate` implements `BPI_Ineractable`.

1. `Interact` picks up the crate when the character is carrying nothing.
2. The crate attaches to the camera and shifts forward so it stays visible.
3. While it is carried, collision on the mesh and the interaction volume is disabled.
4. A second `E` calls `Drop`: the crate detaches and lands in front of the character, and collision is restored.

`BP_Plate` counts entries and exits of its volume in `OverlapCount`. While the counter is above zero, the plate sends `OnControl(true)` to its `ControlActor`. When the counter falls to zero, it sends `OnControl(false)`.

`BP_LiftingGate` rises and lowers on `OnControl`. Gate sounds are `S_DoorOpen_000` and `S_DoorClose_000`. The gate mesh is `Door_DarkMetal`.

### Laser and Turret

Every frame, `BP_Laser` fires a line trace from `BeamStart` to `BeamEnd` on the `Laser` channel. If `BP_LabyrinthCharacter` is hit, the laser calls `Alert` on `TargetTurret`. The beam itself does not remove health. A laser hit on a wall or the player spawns `NS_LaserHit`.

`BP_Turret` switches between `Patrol` and `Shoot` from `E_TurretState`.

- In `Patrol`, the turret sweeps its sector on a timeline.
- In `Shoot`, it aims a line trace and, on a hit, applies `GE_Damage`. The shot plays `SA_TurretShoot`.
- `Alert` switches the turret to `Shoot` and sets `bLaserAlert`.
- `Stun` sets `bStunned`, returns the state to `Patrol`, and calls `EndStun` after `StunSeconds`. On the level, `StunSeconds` = `3`. `NS_TurretStun` plays for the stun. Another hit refreshes the timer.

Without a rifle, `TryStunTurret` calls that `Stun` directly. With a rifle, `GA_TurretStun` calls it after `Event.Weapon.Hit`.

### Health Pickup

`BP_HealthPickup` heals on entry into `PickupVolume`, without `E`.

1. The volume overlaps `BP_LabyrinthCharacter`.
2. `GE_Heal` adds `HealAmount`. On the level this is `50`.
3. The actor is destroyed.

The glow is `NS_HealthGlow` and `M_HealthGlow`. The heal burst is `NS_HealthHeal`.

### Note and PIN

`BP_Note` shows `PinCode` on a `Text Render`. On the level, `PinCode` = `1234`.

`BP_Keypad` opens through `Interact` when the player stands in `InteractVolume` and is not carrying a crate.

1. `WBP_Keypad` is added to the screen, the cursor is shown, and the input mode is UI Only.
2. `SubmitPin` compares the string with `CorrectPin`. On the level, `CorrectPin` = `1234`.
3. A correct code restores Game Only and calls `OnControl(true)` on `ControlActor`. That actor is the exit door, and its `OpenSeconds` is `0`.
4. `CloseKeypad` removes the widget and leaves the door closed.

A wrong code leaves the door closed. There is no lockout.

### Goal and the Exit Room

`BP_Goal` uses one graph for both maps. After checking the player, it publishes `Event.Location.Reached` with the gate or room tag. In the corridor `CanEnterExit` allows travel only for an active `Quest.Exit`. In the second room `CanResolveExit` allows the effect and victory only after quest completion.

`ResolveRun` on `BP_LabyrinthGameMode`:

1. If `bRunFinished` is already set, the call ends.
2. The flag is set before the widget is created.
3. Input on the pawn is disabled. The controller is set to UI Only, and the cursor is shown.
4. `WBP_GameResult` is created with the victory value.

`L_Labyrinth_Exit` is three corridors built from the same kit. `PlayerStart` is in the first corridor. `Spawner_GuardRed` spawns `BP_GuardRed`. The goal actor on that map is labeled `ExitGoal`.

### Environment

Corridor geometry, doors, the gate, the crate, laser posts, and small props are built from Modular Sci-Fi MegaKit and live in `Content/Labyrinth/Art/SciFi`.

Corridor ambience is the loops in `Content/Labyrinth/Audio/Ambient`. One-shot door, metal, laser, and turret-shot sounds live in `Content/Labyrinth/Audio/SFX`.

## Data

Settings assets are in `Content/Labyrinth/Data`. The classes are `BP_CombatSettings`, `BP_MovementSettings`, `BP_GuardSettings`, and `BP_WeaponSettings`.

| Asset | Fields |
| --- | --- |
| `DA_Combat` | `Damage` 25, `HealAmount` 50, `ImpulseStrength` 900, `ImpulseUp` 280 |
| `DA_Movement` | `WalkSpeed` 400, `SprintSpeed` 650, `CrouchSpeed` 200 |
| `DA_Guard` | `PatrolSpeed` 150, `SightRadius` 1200, `StealthSightRadius` 500, `SprintSightRadius` 2200 |
| `DA_Weapon` | `TraceDistance` 5000, `Cooldown` 0.75, `MagazineSize` 10, `SpareAmmo` 30 |

`DT_PlayerAttributes` sets `Health`, `MaxHealth`, `Stamina`, and `MaxStamina` to 100.

`DT_Footsteps` uses `F_FootstepRow` (`WalkSound`, `SprintSound`). The rows are `Metal` and `Concrete`. `DefaultEngine.ini` maps `SurfaceType1` to Metal and `SurfaceType2` to Concrete.

Asset Manager loads `LabyrinthQuestDefinition` assets from `Data/Quests`. Edit objectives and conditions directly in `DA_Quest_*`.

## PIE Checklist

- `E` at the lever opens the first door for 3 seconds.
- The crate on the plate holds the gate up. Picking it up lowers the gate.
- The laser wakes the turret. Without a rifle, the left mouse button stuns it for 3 seconds.
- WASD plays walk, run, and jump.
- On Left Ctrl the player crouches at speed 200, footsteps play and camouflage appears. Release Ctrl or exhaust stamina: normal materials and camera return. Repeat with the rifle drawn. Guard sight radius is 500 in stealth. Left Shift sprints at 650 and sets the radius to 2200.
- Stamina starts at 100. It rises by 10 each second while the character is not sprinting. Crouch spends 15 each second. Sprint spends 20 each second and pauses the rise. At zero, crouch and sprint drop.
- The medkit restores 50 and disappears.
- The rifle pickup shows ammo `10` and spare `30`. A shot at a wall leaves a decal and plays the muzzle flash. A shot at the turret stuns it for 3 seconds and plays `NS_TurretStun`. A shot at a guard removes 25 health and pushes the body.
- The journal opens on `Reach the zone`, `0 / 1`, with three dim rows.
- Entering `RifleZone` starts `Pick up the weapon` before pressing `E`. Receiving the rifle starts the guard timer.
- While `Kill the guards` is active, the line reads `0 / 3` and the seconds fall. Three guard deaths turn that row green and start `Reach the exit`.
- With `TimeLimitSeconds` on `DA_Quest_KillBots` set to 15, waiting out the timer shows `MISSION IS FAILED`, blocks input, and loads `L_Labyrinth` after 5 seconds. Put the limit back to 180 after that check.
- The corridor goal does nothing until the active id is `Exit`. Then it opens `L_Labyrinth_Exit` without Stop.
- The goal on `L_Labyrinth_Exit` shows `Victory`. `Restart` there reloads that map. `Restart` on `Defeat` opens `L_Labyrinth`.
- Zero health ragdolls the character and shows `Defeat`.

## User Interface

The interface is UMG. `BP_LabyrinthHUD` creates the gameplay HUD and the quest-failed banner.

### HUD

`WBP_PlayerInterface` shows:

- **Health** — `WBP_HealthBar`. `UpdateHealth` reads `GetHealth` and `GetMaxHealth` on `BPC_HealthComponent`.
- **Stamina** — `WBP_StaminaBar`, from `PlayerAttributeSet.Stamina` and `MaxStamina`.
- **Ammo** — `WBP_AmmoBar`, magazine and spare, after the rifle pickup.
- **Time** — `TimeText` as `{M}:{S}`, from `GetRunTime` on `BP_LabyrinthGameState`.
- **Quests** — `WBP_QuestPanel`, top left, one `WBP_QuestEntry` per quest.

### PIN Keypad

`WBP_Keypad` is a panel in the center of the screen.

- `EnteredText` shows the entered string.
- Buttons `Button0` through `Button9` append a digit.
- `ButtonOk`, labeled `OK`, sends the code to `SubmitPin`.
- `ButtonClear` clears the string.
- `ButtonClose`, labeled `Close`, calls `CloseKeypad`.

While the panel is open, the cursor is visible and the mouse does not turn the camera.

### Result Screen

`WBP_GameResult` receives `bVictory` when it is created.

- `ResultText` is `Victory` or `Defeat`.
- `RestartButton`, labeled `Restart`, is visible in both cases.
- `Victory` calls `RestartLevel` on the current map.
- `Defeat` calls `Open Level` for `L_Labyrinth`.

`WBP_QuestFailed` is a separate banner. Its label is `MISSION IS FAILED`. It is not the defeat screen.

## Project Architecture

| System | Main classes | Responsibility |
| --- | --- | --- |
| Character | `BP_BaseCharacter`, `BP_BasePlayerCharacter`, `BP_LabyrinthCharacter` | Movement, interact, crouch, sprint, rifle, stun trace |
| Attributes | `UPlayerAttributeSet` | `Health`, `MaxHealth`, `Stamina`, `MaxStamina` |
| Guards | `BP_BaseNpcCharacter`, `BP_Guard`, `BP_GuardRed`, `AIC_Guard`, `BT_Guard`, `BP_BotSpawner` | Patrol, sight, and the kill count |
| Quests | `ULabyrinthEventSubsystem`, `ULabyrinthQuestSubsystem`, `DA_Quest_*` | Events, objectives, progress, timers and transitions |
| Game mode | `BP_LabyrinthGameMode` | Starts `ReachZone`, `ResolveRun`, one outcome per run |
| Game state | `BP_LabyrinthGameState` | Run time and `OnGameTicked` |
| HUD | `BP_LabyrinthHUD` | Gameplay interface and the failed-quest banner |
| Input | `IMC_Labyrinth` | Move, look, jump, interact, crouch, sprint, equip, fire, reload |
| Obstacles | `BP_Lever`, `BP_Door`, `BP_Crate`, `BP_Plate`, `BP_LiftingGate`, `BP_Laser`, `BP_Turret` | Timed door, crate, gate, laser, and turret |
| Combat | `GA_Shoot`, `GA_TurretStun`, `DA_Combat`, `DA_Weapon` | Shot, impulse, decal, and turret stun on `Event.Weapon.Hit` |
| Finish | `BP_Note`, `BP_Keypad`, `BP_HealthPickup`, `BP_Goal`, `BP_WeaponPickup` | PIN, medkit, rifle, and the two goals |
| Interface | `WBP_PlayerInterface`, `WBP_QuestPanel`, `WBP_QuestFailed`, `WBP_Keypad`, `WBP_GameResult` | HUD, journal, fail banner, PIN, and the run result |

## Directory Structure

```text
Content/Labyrinth/
├── Characters/
│   ├── BP_BaseCharacter
│   ├── BP_BasePlayerCharacter
│   ├── BP_BaseNpcCharacter
│   ├── BP_LabyrinthCharacter
│   └── Components/
│       └── BPC_HealthComponent
├── Core/
│   ├── GameModes/
│   │   └── BP_LabyrinthGameMode
│   ├── GameStates/
│   │   └── BP_LabyrinthGameState
│   ├── HUD/
│   │   └── BP_LabyrinthHUD
│   ├── Interfaces/
│   │   └── BPI_Ineractable
│   └── EnhacedInput/
│       ├── IMC_Labyrinth
│       └── Actions/
├── Data/
│   ├── DA_Combat
│   ├── DA_Movement
│   ├── DA_Guard
│   ├── DA_Weapon
│   ├── DT_PlayerAttributes
│   ├── DT_Footsteps
│   └── Quests/DA_Quest_*
├── GAS/
│   ├── Abilities/
│   │   ├── GA_Shoot
│   │   └── GA_TurretStun
│   └── Effects/
├── Gameplay/
│   ├── BP_Lever
│   ├── BP_Door
│   ├── BP_Crate
│   ├── BP_Plate
│   ├── BP_LiftingGate
│   ├── BP_Laser
│   ├── BP_Keypad
│   ├── BP_Note
│   ├── BP_HealthPickup
│   ├── BP_WeaponPickup
│   ├── BP_LocationVolume
│   └── BP_Goal
├── AI/
│   ├── BP_Turret
│   ├── BP_BotSpawner
│   └── Guard/
│       ├── BP_Guard
│       ├── BP_GuardRed
│       ├── AIC_Guard
│       └── BT_Guard
├── UI/
│   ├── WBP_PlayerInterface
│   ├── WBP_HealthBar
│   ├── WBP_StaminaBar
│   ├── WBP_AmmoBar
│   ├── WBP_QuestPanel
│   ├── WBP_QuestEntry
│   ├── WBP_QuestFailed
│   ├── WBP_Keypad
│   └── WBP_GameResult
├── Maps/
│   ├── L_Labyrinth
│   ├── L_Labyrinth_Exit
│   ├── L_PinTest
│   └── L_WireTest
├── Weapons/
│   └── Rifle/
├── Art/
│   └── SciFi/
├── Audio/
└── FX/

Source/Labyrinth/
├── PlayerAttributeSet
├── LabyrinthEventSubsystem
├── LabyrinthQuestDefinition
├── LabyrinthQuestSubsystem
└── QuestTypes
```

The input folder on disk is named `EnhacedInput`: that is the name it has in the project.
