# Labyrinth

**English** | [Русский](README.ru.md)

**Labyrinth** is a third-person stealth shooter for Unreal Engine 5.4. Five quests lead through two sci-fi maps. Sneak past a laser turret, solve the corridor puzzles and pick up a rifle. Defeat two blue guards within `180` seconds to unlock the passage to `L_Labyrinth_Exit`. There, defeat all six red guards without a time limit and enter the final zone for `Victory`.

Blueprints handle the obstacles, weapons and HUD. The `Labyrinth` C++ module provides attributes, guard perception helpers, the stealth effect and the quest system. Combat and stamina use the `GameplayAbilities` plugin. Level art comes from Modular Sci-Fi MegaKit (CC0). Door, laser, turret and ambient sounds come from Kenney Sci-Fi Sounds (CC0).

## Table of Contents

- [Demo](#demo)
- [Requirements and Setup](#requirements-and-setup)
- [Map and Gameplay Loop](#map-and-gameplay-loop)
- [Controls](#controls)
- [Gameplay Mechanics](#gameplay-mechanics)
  - [Health and Defeat](#health-and-defeat)
  - [Stealth, Sprint, and Stamina](#stealth-sprint-and-stamina)
  - [Rifle](#rifle)
  - [Guards and Spawners](#guards-and-spawners)
  - [Quests](#quests)
  - [Lever and Timed Door](#lever-and-timed-door)
  - [Crate, Plate, and Gate](#crate-plate-and-gate)
  - [Laser and Turret](#laser-and-turret)
  - [Health and Ammo Pickups](#health-and-ammo-pickups)
  - [Note and PIN](#note-and-pin)
  - [Goal and the Exit Room](#goal-and-the-exit-room)
  - [Environment](#environment)
- [User Interface](#user-interface)
  - [HUD](#hud)
  - [PIN Keypad](#pin-keypad)
  - [Result Screen](#result-screen)
- [Project Architecture](#project-architecture)
  - [Data](#data)
- [Directory Structure](#directory-structure)

## Demo

### Screenshots

Captured in Play In Editor (UE 5.4). Some shots use a separate camera and additional lighting.

#### Start of the Run

The starting corridor. `Reach the zone` is active, with four more quests dimmed. The run timer counts down from `05:00`.

![The starting corridor](Docs/Media/Screenshots/quest_journal.png)

#### Timed Door

The lever and the open door as the character crosses the threshold within three seconds.

![The lever and the open door as the character crosses the threshold within three seconds](Docs/Media/Screenshots/timed_door.png)

#### Crate, Plate and Gate

The player carries the crate toward the empty pressure plate.

![The player carries the crate toward the empty pressure plate](Docs/Media/Screenshots/crate_carry.png)

The crate rests on the plate and the gate stays raised as the player walks away.

![The crate rests on the plate and the gate stays raised as the player walks away](Docs/Media/Screenshots/crate_plate.png)

#### Rifle Zone and Pickup

Entering the rifle zone completes `Reach the zone` and activates `Pick up the weapon`. The rifle is still available.

![Entering the rifle zone completes Reach the zone and activates Pick up the weapon](Docs/Media/Screenshots/rifle_zone.png)

After pressing `E`, the rifle is on the player's back. The HUD shows `10` rounds loaded and `30` spare. `Kill the guards` shows `0 / 2` and a countdown.

![After pressing E, the rifle is on the player's back](Docs/Media/Screenshots/rifle_pickup.png)

#### Patrol, Camouflage and Sprint

A blue guard patrols the corridor while the player keeps their distance.

![A blue guard patrols the corridor while the player keeps their distance](Docs/Media/Screenshots/guard_patrol.png)

The crouched character has a translucent silhouette, a blue rim and a scan band. A vignette darkens the edges of the screen.

![The crouched character has a translucent silhouette, a blue rim and a scan band](Docs/Media/Screenshots/crouch.png)

The player sprints without camouflage, with a partially depleted stamina bar.

![The player sprints without camouflage, with a partially depleted stamina bar](Docs/Media/Screenshots/sprint.png)

#### Aim, Fire and Reload

The player has drawn the rifle. The crosshair above the character's right shoulder lines up with the target.

![The player has drawn the rifle](Docs/Media/Screenshots/rifle_aim.png)

The muzzle flash at the instant of firing, with the magazine counter visible.

![The muzzle flash at the instant of firing, with the magazine counter visible](Docs/Media/Screenshots/muzzle_flash.png)

A close view of sparks on the wall beside a bullet hole from an earlier shot.

![A close view of sparks on the wall beside a bullet hole from an earlier shot](Docs/Media/Screenshots/rifle_impact.png)

The character changes magazines after a few shots. Both hands and the reserve counter are visible.

![The character changes magazines after a few shots](Docs/Media/Screenshots/rifle_reload.png)

#### Laser and Turret

A laser beam crosses the corridor in front of the turret.

![A laser beam crosses the corridor in front of the turret](Docs/Media/Screenshots/laser_turret.png)

A turret hit leaves the player with `75` health.

![A turret hit leaves the player with 75 health](Docs/Media/Screenshots/turret_hit.png)

The stun effect surrounds the turret during the three-second break in firing.

![The stun effect surrounds the turret during the three-second break in firing](Docs/Media/Screenshots/turret_stun.png)

#### Healing and Ammunition

Glowing crosses float above the medkit before collection.

![Glowing crosses float above the medkit before collection](Docs/Media/Screenshots/health_pickup.png)

A healing burst and the replenished health bar after the medkit disappears.

![A healing burst and the replenished health bar after the medkit disappears](Docs/Media/Screenshots/health_heal.png)

Before and after collecting the ammo box on the exit map. The reserve increases from `30` to `40`, with `10` rounds still loaded.

![Before and after collecting the ammo box on the exit map](Docs/Media/Screenshots/ammo_pickup.png)

#### Blue Guard Encounter

The shot takes the first blue guard down to zero health. `Kill the guards` shows `1 / 2` and the time remaining.

![The shot takes the first blue guard down to zero health](Docs/Media/Screenshots/blue_guards.png)

#### Note and PIN

The note with the code `1234` clearly visible.

![The note with the code 1234 clearly visible](Docs/Media/Screenshots/pin_note.png)

The entered PIN and the `C`, `OK` and `Close` buttons.

![The entered PIN and the C, OK and Close buttons](Docs/Media/Screenshots/keypad.png)

#### Exit Gate and Red Guards

The open door on the first map, with `Kill the guards` green at `2 / 2`.

![The open door on the first map, with Kill the guards green at 2 / 2](Docs/Media/Screenshots/exit_gate.png)

Red guards in the second map's corridor. `Kill the red guards` counts up to six without a timer. The first three quests are complete.

![Red guards in the second map's corridor](Docs/Media/Screenshots/red_guards.png)

#### Final Zone and Victory

The player stands outside the final zone. The red count is `6 / 6` and `Reach the exit` is active.

![The player stands outside the final zone](Docs/Media/Screenshots/exit_ready.png)

The flash as the player enters the zone, with all five quests complete.

![The flash as the player enters the zone, with all five quests complete](Docs/Media/Screenshots/goal_flash.png)

`Victory` and the `Restart` button on the exit map.

![Victory and the Restart button on the exit map](Docs/Media/Screenshots/exit_victory.png)

#### Defeat and Mission Timeout

Health reaches zero, the character ragdolls and the screen shows `Defeat` and `Restart`.

![Health reaches zero, the character ragdolls and the screen shows Defeat and Restart](Docs/Media/Screenshots/defeat.png)

The blue guard timer has expired. The failed quest is red and the `MISSION IS FAILED` banner has no restart button.

![The blue guard timer has expired](Docs/Media/Screenshots/mission_failed.png)

### Video

The [gameplay demo](Docs/Media/Videos/gameplay_demo.mp4) opens with a death at the laser and turret, then follows a full run: the timed door, crate and gate, rifle pickup, blue guards, the note and PIN, the second map, red guards and the `Victory` screen.

## Requirements and Setup

### Requirements

- Unreal Engine **5.4** and a C++ toolchain for the `LabyrinthEditor` target.
- `Labyrinth.uproject` and the plugins it enables.

### Launching the Project

1. Open `Labyrinth.uproject` in Unreal Engine 5.4. Build the editor module if prompted.
2. Wait for the shaders to finish compiling and press **Play** on `L_Labyrinth`.

`Config/DefaultEngine.ini` sets both `EditorStartupMap` and `GameDefaultMap` to `/Game/Labyrinth/Maps/L_Labyrinth`. `GlobalDefaultGameMode` points to `Core/GameModes/BP_LabyrinthGameMode` under `/Game/Labyrinth`. Its default pawn is `BP_LabyrinthCharacter`.

`Config/DefaultGameplayTags.ini` defines the gameplay tags. `Config/DefaultGame.ini` registers `/Game/Labyrinth/GAS/Cues` for gameplay cues and `/Game/Labyrinth/Data/Quests` for `LabyrinthQuestDefinition` assets.

Start on the corridor map. Opening `L_Labyrinth_Exit` directly skips the prerequisite for the red guards. `Maps/Tests/L_PinTest` and `Maps/Tests/L_WireTest` are separate test maps.

## Map and Gameplay Loop

| Map | GameMode | Purpose |
| --- | --- | --- |
| `L_Labyrinth` | `BP_LabyrinthGameMode` | Corridor puzzles, rifle, medkit, blue guards and the gate to the next map |
| `L_Labyrinth_Exit` | `BP_LabyrinthGameMode` | Exit corridors, medkit, ammo box, red guards and `ExitGoal` |

Level links on the corridor are instance properties: the lever and the plate point at `ControlActor`, the laser points at `TargetTurret`, and the keypad points at the exit door.

1. The journal opens on `Reach the zone` in `L_Labyrinth`. Approach the rifle and press `E` to pick it up. This starts the 180-second countdown.
2. Use the lever to open the timed door for three seconds. Place the crate on the pressure plate to keep the lifting gate open.
3. Bypass the laser or stun the turret. Walk over a medkit to recover lost health.
4. Press `1` to draw the rifle and defeat two blue guards before time runs out. A timeout restarts the run after five seconds.
5. Read `1234` on the note and enter it on the keypad. The PIN opens the door. Completing `Kill the guards` enables travel through the gate beyond it.
6. The new character receives a rifle on `L_Labyrinth_Exit`. Defeat six red guards and enter the final zone once `Reach the exit` is active.
7. After `Victory`, `Restart` replays the second map. At zero health the character ragdolls, `Defeat` appears and `Restart` returns to the first map.

## Controls

Input uses Enhanced Input and the `IMC_Labyrinth` mapping context in `Content/Labyrinth/Core/EnhancedInput`.

| Action | Input Action | Controls |
| --- | --- | --- |
| Movement | `IA_Move` | WASD |
| Look | `IA_Look` | Mouse |
| Jump | `IA_Jump` | Space |
| Interact | `IA_Interact` | E |
| Crouch | `IA_Stealth` | Hold Left Ctrl |
| Sprint | `IA_Sprint` | Hold Left Shift |
| Draw or holster the rifle | `IA_Equip` | 1 |
| Stun the turret before pickup / fire the drawn rifle | `IA_Fire` | Left mouse button |
| Reload | `IA_Reload` | R |

`BP_LabyrinthCharacter` turns toward movement while unarmed or holstered. In `Ready` and `Reloading`, `ApplyAimFacing` uses the controller's desired rotation so the character turns with the camera.

`E` calls `Interact` on the actor in `CurrentInteract` when that actor implements `BPI_Interactable`. While a crate is carried (`CarriedCrate`), the same `E` only drops it.

Before pickup, `IA_Fire` calls `TryStunTurret`. Its trace on the `Laser` channel deals no damage. Once `bHasWeapon` is true, fire requires `WeaponPose` = `Ready` and ammunition. Clicking with the rifle on the back neither fires nor stuns.

Crouch and sprint start only while `Stamina` is above zero.

## Gameplay Mechanics

### Health and Defeat

`DT_PlayerAttributes` initializes `Health` and `MaxHealth` to `100`. `UPlayerAttributeSet` clamps health to `0..MaxHealth`. `BPC_HealthComponent` reads both values with `GetHealth` and `GetMaxHealth`.

- `GA_Shoot` sets `Data.Damage` to `-25` on the `GE_Damage` spec for a character hit.
- `ReceiveImpulse` pushes the hit character along the shot direction using `ImpulseStrength` = `900` and `ImpulseUp` = `280`.
- A medkit applies `GE_Heal` with `Data.Heal` = `50`.
- At zero, `PlayerAttributeSet` broadcasts `OnHealthDepleted`. `BP_BaseCharacter.HandleHealthDepleted` calls the player's `HandleDeathPresentation`, which publishes `Event.Player.Died` + `Character.Player` before `ShowDefeat`. Both guard quests define this failure condition.

The game mode sets `bRunFinished` on the first outcome. Victory, defeat and mission timeout cannot replace one another.

### Stealth, Sprint, and Stamina

`DA_Movement` on `BP_BasePlayerCharacter` sets `WalkSpeed` 400, `CrouchSpeed` 200, and `SprintSpeed` 650.

`IA_Stealth.Started` requests `Crouch` and sets `MaxWalkSpeedCrouched` from `CrouchSpeed`. `OnStartCrouch` adds `State.Stealth` only when the character actually crouches. `Completed` and `Canceled` call `StopStealth` to cancel the request and clear the tag. `IA_Sprint` Started, when `State.Stealth` is absent, sets `MaxWalkSpeed` from `SprintSpeed` and adds `State.Sprinting`. Completed restores `WalkSpeed` and removes the tag.

`ABP_Manny` selects `BS_Crouch` from `bIsCrouched` before the rifle slot. `GE_StealthVisual` triggers `GameplayCue.Player.Stealth`. `GCN_Stealth` applies `M_StealthCloak` to the body for partial camouflage, a blue rim and a scan band. The local player also hears the transition and sees a vignette. Leaving stealth restores the materials and camera. The visual effect changes no attributes and does not make the player invisible to AI.

`AIC_Guard.UpdateSightRadius` uses `ULabyrinthPerceptionLibrary::SetSightRadius` to set both sight and lose-sight radii. The radius is `500` in stealth, `2200` when sprinting and `1200` otherwise.

`BS_MM_WalkRun` takes notifies from the highest-weighted animation. `MM_Walk_Fwd` and `MM_Run_Fwd` use `AN_Footstep` at the left and right foot contacts. Each notify calls `Footstep` on the player, which traces `120` cm down from the capsule center.

`Footstep` selects the `Metal` or `Concrete` row of `DT_Footsteps` from the floor's physical material, falling back to `Metal` on a miss. `State.Sprinting` selects `SprintSound`; otherwise the step uses `WalkSound`. `EmitFootstep` plays at volume `0.8` when walking or sprinting and `0.32` when crouched. It reports noise to AI separately, with `MaxRange` limited to `StealthHearingRange` = `200` in stealth.

Stamina starts at 100. Three infinite effects tick once per second:

| Effect | Change | While |
| --- | --- | --- |
| `GE_StaminaRegen` | +10 | `State.Sprinting` is absent |
| `GE_StealthStamina` | −15 | `State.Stealth` is set |
| `GE_SprintStamina` | −20 | `State.Sprinting` is set |

Regeneration continues during crouch, for a net drain of `5` per second. `OnStaminaDepleted` calls `HandleStaminaDepleted`. Sprint drops back to `WalkSpeed` and loses `State.Sprinting`. Crouch calls `UnCrouch` and loses `State.Stealth`.

### Rifle

`BP_BasePlayerCharacter` starts with `bHasWeapon` = `false` and `WeaponPose` = `Holstered`. `BP_WeaponPickup` calls `GrantWeapon` on interaction. The same function equips the new pawn on arrival at `L_Labyrinth_Exit`.

1. `GrantWeapon` skips an existing weapon. With a valid Ability System and `WeaponSettings`, it grants `GA_Shoot`, sets `Ammo` and `MaxAmmo` to `10` and `SpareAmmo` to `30`, shows `WeaponMesh` on `clavicle_r` and sets `bHasWeapon`.
2. `IA_Equip.Started` plays `AM_EquipRifle`. `AN_EquipRifle` moves the rifle to `HandGrip_R`. On blend out, `WeaponPose` becomes `Ready`, `ApplyAimFacing` notifies the HUD and `EnsureRifleIdle` starts the idle pose.
3. `IA_Fire.Triggered` checks `CanFire`. A successful `GA_Shoot` commits `GE_ShootCooldown` for `0.75` seconds and spends one round. An empty magazine does not start a cooldown.
4. `IA_Reload.Started` requires `Ready`, room in the magazine and spare rounds. `AM_ReloadRifle` blocks firing. On completion, `ReloadAmmo` transfers only the missing rounds, up to the available reserve. An interrupted reload transfers nothing.
5. Pressing `1` again from `Ready` plays `AM_HolsterRifle` in reverse. Its notify returns the mesh to `clavicle_r`. Presses during `Equipping` or `Reloading` do not start another transition.

**Aim and hit detection**

1. `WBP_PlayerInterface` passes the `RifleCrosshair` canvas anchor `(0.62, 0.40)` to `RifleAimUV` on the player. The sight sits right of and above the screen center.
2. `GetRifleAimPoint` multiplies that anchor by the viewport size, deprojects the pixel and traces from the camera. It returns the first impact point or the far end of the ray.
3. `GA_Shoot` traces from `Muzzle` toward that point for up to `5000` cm. It uses the eye location if the socket is absent. This trace decides what the bullet hits, so nearby cover can block a target visible to the camera.

`GameplayCue.Weapon.Shoot` runs `GCN_Shoot` for `MS_Shoot` and `NS_MuzzleFlash`, even on a miss. On a wall hit, `GameplayCue.Weapon.Impact` runs `GCN_Impact` for `MS_Impact`, `NS_Impact` and the `M_ImpactDecal` bullet hole. A character hit applies `GE_Damage` and `ReceiveImpulse`.

A hit also sends `Event.Weapon.Hit` to the hit actor. `BP_Turret` grants `GA_TurretStun` on `BeginPlay`. That ability triggers on the event and calls the turret's `Stun`. `GA_Shoot` does not cast to `BP_Turret` and does not call `Stun`.

### Guards and Spawners

`BP_GuardBlue` and `BP_GuardRed` inherit `BP_Guard` in `AI/Guard`. Both use `MaxWalkSpeed` = `225`. `BP_BaseNpcCharacter` grants `GA_Shoot` on `BeginPlay`. Guards aim along their horizontal forward vector, independently of the player's crosshair.

1. `BP_BotSpawner.TrySpawnBot` checks the total budget (`MaxTotalBots`), available classes and the live limit (`MaxBots`). Only a successful spawn added to `SpawnedBots` and bound to `OnDied` increments `TotalBotsSpawned`.
2. `AIC_Guard` updates `PlayerDetected` in `BB_Guard`. `BT_Guard` patrols with the rifle holstered, draws it when the player is detected and uses `BTTask_Shoot` in combat.
3. `HandleBotDied` removes the guard from `SpawnedBots`. Only a successful removal posts `Event.Enemy.Defeated` with the spawner's `BotTag`. Death frees a live slot but does not restore the spawn budget. A repeated callback cannot score twice.

`Spawner_Guard` in the corridor spawns `BP_GuardBlue` (`Enemy.Guard.Blue`). `Spawner_GuardRed` on the exit map spawns `BP_GuardRed` (`Enemy.Guard.Red`), up to `3` alive at once and `6` in total.

### Quests

Actors call `Post Event(EventTag, TargetTag, Count)` on `ULabyrinthEventSubsystem`. `ULabyrinthQuestSubsystem::ReportEvent` matches both tags against active objectives. The game instance keeps progress across map travel. The five assets in `Data/Quests` store definitions, not live counters.

1. **Reach the zone** (`Quest.ReachZone`): `BP_LocationVolume` posts `Event.Location.Reached` for `Location.RifleZone` before the player interacts with the rifle.
2. **Pick up the weapon** (`Quest.PickupWeapon`): press `E`. After a successful grant, the pickup posts `Event.Item.Collected` for `Item.Weapon.Rifle` and disappears.
3. **Kill the guards** (`Quest.KillBots`, `DA_Quest_KillBotsBlue`): defeat `2` blue guards within `180` seconds. Completing this quest enables travel at `Location.ExitGate`. It does not start the red encounter in the corridor.
4. **Kill the red guards** (`Quest.KillBotsRed`, `DA_Quest_KillBotsRed`): the game mode starts this quest on `L_Labyrinth_Exit`. Defeat all `6` red guards without a timer. The objective matches the spawner's total budget, not its live limit.
5. **Reach the exit** (`Quest.Exit`): enter `ExitGoal` after the last red kill. An early overlap does not count. If already inside, leave and re-enter to post `Location.ExitRoom` again.

`WBP_QuestPanel` refreshes on `OnQuestUpdated`. `GetQuestList` uses `DisplayOrder`. The active row is cyan, completed rows are green, inactive rows are dim and failed rows are red. A timer refreshes the countdown once per second.

Only a timeout triggers `OnMissionTimeout`. `BP_LabyrinthHUD` claims the outcome through `ClaimMissionTimeout`, blocks input, shows `MISSION IS FAILED` for `5` seconds and reloads `L_Labyrinth`. Death during either guard quest fails it with `GameEvent` and shows only `Defeat`.

[Quest setup and event examples](Quests.md).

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

`BP_Crate` implements `BPI_Interactable`.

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

### Health and Ammo Pickups

Both pickups use `PickupVolume` and require no `E`. Their Blueprints are in `Gameplay/Pickups` and their meshes are in `Art/Pickups`.

1. `BP_HealthPickup` (`SM_Medkit`) appears on both maps. On overlap with `BP_LabyrinthCharacter`, it applies `GE_Heal` for up to `50` health and destroys itself. `NS_HealthGlow` uses `M_HealCross` above the kit. `NS_HealthHeal` plays on collection.
2. `BP_AmmoPickup` (`SM_AmmoBox`) is placed on `L_Labyrinth_Exit`. It checks `bHasWeapon` and `AmmoAmount > 0`. On success it adds `10` to `SpareAmmo`, leaves `Ammo` unchanged and destroys itself. If either check fails, the box stays in place.

### Note and PIN

`BP_Note` shows `PinCode` on a `Text Render`. On the level, `PinCode` = `1234`.

`BP_Keypad` opens through `Interact` when the player stands in `InteractVolume` and is not carrying a crate.

1. `WBP_Keypad` is added to the screen, the cursor is shown, and the input mode is UI Only.
2. `SubmitPin` compares the string with `CorrectPin`. On the level, `CorrectPin` = `1234`.
3. A correct code restores Game Only and calls `OnControl(true)` on `ControlActor`. That actor is the exit door, and its `OpenSeconds` is `0`.
4. Closing the keypad without entering the correct code removes the widget without opening the door.

A wrong code leaves the door closed. There is no lockout.

### Goal and the Exit Room

`BP_Goal` uses one graph for both maps. After checking the player, it publishes `Event.Location.Reached` with `Location.ExitGate` or `Location.ExitRoom`. `CanEnterExit` requires a completed `Quest.KillBots`; `CanResolveExit` requires a completed `Quest.Exit`. The final zone plays `NS_GoalFlash` before the victory screen appears.

`ResolveRun` on `BP_LabyrinthGameMode`:

1. If `bRunFinished` is already set, the call ends.
2. The flag is set before the widget is created.
3. Input on the pawn is disabled. The controller is set to UI Only, and the cursor is shown.
4. `WBP_GameResult` is created with the victory value.

`L_Labyrinth_Exit` is three corridors built from the same kit. `PlayerStart` is in the first corridor. `Spawner_GuardRed` spawns `BP_GuardRed`. The goal actor on that map is labeled `ExitGoal`.

### Environment

Corridor geometry, doors, the gate, the crate, laser posts, and small props are built from Modular Sci-Fi MegaKit and live in `Content/Labyrinth/Art/SciFi`.

Corridor ambience is the loops in `Content/Labyrinth/Audio/Ambient`. One-shot door, metal, laser, and turret-shot sounds live in `Content/Labyrinth/Audio/SFX`.

## User Interface

The interface is UMG. `BP_LabyrinthHUD` creates the gameplay HUD and the quest-failed banner.

### HUD

`WBP_PlayerInterface` shows:

- **Health** — `WBP_HealthBar`. `UpdateHealth` reads `GetHealth` and `GetMaxHealth` on `BPC_HealthComponent`.
- **Stamina** — `WBP_StaminaBar`, from `PlayerAttributeSet.Stamina` and `MaxStamina`.
- **Ammo** — `WBP_AmmoBar`, magazine and spare, after the rifle pickup.
- **Crosshair** — `RifleCrosshair` inside `WBP_PlayerInterface`. `WatchRiflePawn` binds `OnRiflePoseChanged` on the current pawn. `RefreshRifleCrosshair` checks for `Ready` and collapses the sight when the weapon is holstered.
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
- After `Victory`, `Restart` calls `RestartLevel` on the exit map. `ReplayCompletedQuest` resets the red encounter and final zone while preserving the three corridor quests.
- After `Defeat`, `Restart` calls `Open Level` for `L_Labyrinth` and starts a fresh run.

`WBP_QuestFailed` is a separate banner. Its label is `MISSION IS FAILED`. It is not the defeat screen.

## Project Architecture

| System | Main classes | Responsibility |
| --- | --- | --- |
| Character | `BP_BaseCharacter`, `BP_BasePlayerCharacter`, `BP_LabyrinthCharacter` | Movement, interact, crouch, sprint, rifle, stun trace |
| Attributes | `UPlayerAttributeSet` | `Health`, `MaxHealth`, `Stamina`, `MaxStamina` |
| Guards | `BP_BaseNpcCharacter`, `BP_Guard`, `BP_GuardBlue`, `BP_GuardRed`, `AIC_Guard`, `BT_Guard`, `BP_BotSpawner` | Patrol, combat, spawn limits and color-specific kills |
| Stealth | `ULabyrinthPerceptionLibrary`, `GE_StealthVisual`, `GCN_Stealth` | Guard sight, body camouflage and local camera feedback |
| Quests | `ULabyrinthEventSubsystem`, `ULabyrinthQuestSubsystem`, `DA_Quest_*` | Events, objectives, progress, timers and transitions |
| Game mode | `BP_LabyrinthGameMode` | Map-specific quest starts, exit checks and one outcome per run |
| Game state | `BP_LabyrinthGameState` | Run time and `OnGameTicked` |
| HUD | `BP_LabyrinthHUD` | Gameplay interface and the failed-quest banner |
| Input | `IMC_Labyrinth` | Move, look, jump, interact, crouch, sprint, equip, fire, reload |
| Obstacles | `BP_Lever`, `BP_Door`, `BP_Crate`, `BP_Plate`, `BP_LiftingGate`, `BP_Laser`, `BP_Turret` | Timed door, crate, gate, laser, and turret |
| Combat | `GA_Shoot`, `GA_TurretStun`, `GCN_Shoot`, `GCN_Impact`, `DA_Combat`, `DA_Weapon` | Muzzle trace, damage, impulse, impact and turret stun |
| Pickups | `BP_HealthPickup`, `BP_AmmoPickup`, `BP_WeaponPickup` | Healing, reserve ammo and rifle grant |
| Progression | `BP_Note`, `BP_Keypad`, `BP_LocationVolume`, `BP_Goal` | PIN, rifle zone, map travel and victory |
| Interface | `WBP_PlayerInterface`, `WBP_QuestPanel`, `WBP_QuestFailed`, `WBP_Keypad`, `WBP_GameResult` | HUD, journal, fail banner, PIN, and the run result |

### Data

Settings assets are in `Content/Labyrinth/Data/Settings`. The classes are `BP_CombatSettings`, `BP_MovementSettings`, `BP_GuardSettings`, and `BP_WeaponSettings`.

| Asset | Fields |
| --- | --- |
| `DA_Combat` | `Damage` 25, `HealAmount` 50, `ImpulseStrength` 900, `ImpulseUp` 280 |
| `DA_Movement` | `WalkSpeed` 400, `SprintSpeed` 650, `CrouchSpeed` 200 |
| `DA_Guard` | `PatrolSpeed` 150, `SightRadius` 1200, `StealthSightRadius` 500, `SprintSightRadius` 2200, `StealthHearingRange` 200 |
| `DA_Weapon` | `TraceDistance` 5000, `Cooldown` 0.75, `MagazineSize` 10, `SpareAmmo` 30 |

`GAS/Attributes/DT_PlayerAttributes` sets `Health`, `MaxHealth`, `Stamina`, and `MaxStamina` to `100`.

`Data/Footsteps/DT_Footsteps` uses `F_FootstepRow` (`WalkSound`, `SprintSound`). The rows are `Metal` and `Concrete`. `DefaultEngine.ini` maps `SurfaceType1` to `Metal` and `SurfaceType2` to `Concrete`. `PM_Metal` and `PM_Concrete` live in `Data/PhysicalMaterials`.

Asset Manager loads `LabyrinthQuestDefinition` assets from `Data/Quests`. The five `DA_Quest_*` assets define objectives and failure conditions.

## Directory Structure

```text
Content/Labyrinth/
├── Characters/
│   ├── BP_BaseCharacter
│   ├── BP_BasePlayerCharacter
│   ├── BP_BaseNpcCharacter
│   ├── BP_LabyrinthCharacter
│   ├── E_WeaponPose
│   ├── Animations/ (AN_Footstep, BS_Crouch, Crouch/, Rifle/)
│   ├── Guard/ (ABP_Guard, MI_Guard*)
│   ├── Materials/M_StealthCloak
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
│   │   └── BPI_Interactable
│   └── EnhancedInput/
│       ├── IMC_Labyrinth
│       └── Actions/
├── Data/
│   ├── Settings/ (BP_*Settings, DA_Combat, DA_Guard, DA_Movement, DA_Weapon)
│   ├── Footsteps/ (DT_Footsteps, F_FootstepRow)
│   ├── PhysicalMaterials/ (PM_Concrete, PM_Metal)
│   └── Quests/DA_Quest_*
├── GAS/
│   ├── Attributes/DT_PlayerAttributes
│   ├── Abilities/
│   │   ├── GA_Shoot
│   │   └── GA_TurretStun
│   ├── Cues/ (GCN_Shoot, GCN_Impact, GCN_Stealth)
│   └── Effects/
├── Gameplay/
│   ├── Mechanisms/
│   │   ├── BP_ControlActor
│   │   ├── BP_Door
│   │   ├── BP_LiftingGate
│   │   ├── BP_Keypad
│   │   ├── BP_Lever
│   │   ├── BP_Plate
│   │   └── BP_Laser
│   ├── BP_Crate
│   ├── BP_Note
│   ├── Pickups/ (BP_AmmoPickup, BP_HealthPickup, BP_WeaponPickup)
│   └── Zones/ (BP_Goal, BP_LocationVolume)
├── AI/
│   ├── BP_Turret
│   ├── BP_BotSpawner
│   └── Guard/
│       ├── BP_Guard
│       ├── BP_GuardBlue
│       ├── BP_GuardRed
│       ├── AIC_Guard
│       ├── BB_Guard
│       ├── BT_Guard
│       └── Tasks/
├── UI/
│   ├── HUD/ (WBP_PlayerInterface, WBP_HealthBar, WBP_StaminaBar, WBP_AmmoBar)
│   ├── Quests/ (WBP_QuestPanel, WBP_QuestEntry, WBP_QuestFailed)
│   └── Screens/ (WBP_Keypad, WBP_GameResult)
├── Maps/
│   ├── L_Labyrinth
│   ├── L_Labyrinth_Exit
│   └── Tests/ (L_PinTest, L_WireTest)
├── Weapons/
│   └── Rifle/
│       ├── Audio/
│       ├── FX/
│       ├── Materials/
│       └── Meshes/
├── Art/
│   ├── Pickups/ (SM_Medkit, SM_AmmoBox, M_PickupPaint)
│   └── SciFi/
├── Audio/ (Ambient/, SFX/)
└── FX/ (NS_GoalFlash, NS_HealthGlow, NS_HealthHeal, NS_LaserHit, NS_TurretStun, M_HealCross)

Source/Labyrinth/
├── PlayerAttributeSet
├── LabyrinthPerceptionLibrary
├── StealthCue
├── LabyrinthEventSubsystem
├── LabyrinthQuestDefinition
├── LabyrinthQuestSubsystem
├── QuestTypes
└── Tests/QuestScenario.cpp
```
