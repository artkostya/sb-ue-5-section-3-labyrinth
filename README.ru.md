# Лабиринт

[English](README.md) | **Русский**

**Лабиринт** — стелс-шутер от третьего лица на Unreal Engine 5.4.4. Игрок идёт по sci-fi коридору: рычаг открывает дверь на несколько секунд, ящик на плите держит подъёмные ворота, лазер будит турель. Присед сужает обзор стража. Спринт расширяет его и тратит выносливость. Подбор винтовки даёт выстрел: он ранит стражей, толкает персонажа при попадании и глушит турель. Журнал квестов начинается со строки `Reach the zone`. Цель коридора открывает `L_Labyrinth_Exit`, пока активен квест `Exit`. Цель в той комнате показывает `Victory`. Ноль здоровья роняет ragdoll и экран `Defeat`. Таймер `Kill the guards` показывает `MISSION IS FAILED`.

Акторы коридора собраны на Blueprint. Здоровье, выносливость и квесты живут в модуле `Labyrinth`: `UPlayerAttributeSet` и `ULabyrinthQuestSubsystem`. Коридор одет модулями Modular Sci-Fi MegaKit (CC0). Звуки дверей, лазера, турели и фона взяты из Kenney Sci-Fi Sounds (CC0).

## Содержание

- [Демонстрация](#демонстрация)
- [Требования и запуск](#требования-и-запуск)
- [Карта и игровой цикл](#карта-и-игровой-цикл)
- [Управление](#управление)
- [Игровые механики](#игровые-механики)
  - [Здоровье и поражение](#здоровье-и-поражение)
  - [Присед, спринт и выносливость](#присед-спринт-и-выносливость)
  - [Винтовка](#винтовка)
  - [Квесты](#квесты)
  - [Рычаг и дверь на время](#рычаг-и-дверь-на-время)
  - [Ящик, плита и ворота](#ящик-плита-и-ворота)
  - [Лазер и турель](#лазер-и-турель)
  - [Аптечка](#аптечка)
  - [Записка и ПИН-код](#записка-и-пин-код)
  - [Цель и комната выхода](#цель-и-комната-выхода)
  - [Окружение](#окружение)
- [Данные](#данные)
- [Чеклист PIE](#чеклист-pie)
- [Пользовательский интерфейс](#пользовательский-интерфейс)
  - [HUD](#hud)
  - [Клавиатура ПИН](#клавиатура-пин)
  - [Экран результата](#экран-результата)
- [Архитектура проекта](#архитектура-проекта)
- [Структура каталогов](#структура-каталогов)

## Демонстрация

### Скриншоты

Новые кадры кладутся в `Docs/Media/Screenshots`. Кадр двери уже лежит в папке. Остальные шесть строк — плейсхолдеры.

#### Дверь на таймере

Персонаж проходит в открытую дверь.

![Дверь на таймере](Docs/Media/Screenshots/timed_door.png)

#### Страж на патруле

`BP_Guard` идёт по своему патрулю в коридоре.

![Страж на патруле](Docs/Media/Screenshots/guard_patrol.png)

*Плейсхолдер. Сохрани кадр PIE как `Docs/Media/Screenshots/guard_patrol.png`.*

#### Присед

Персонаж в приседе на Left Ctrl, рядом с патрульным стражем.

![Присед](Docs/Media/Screenshots/crouch.png)

*Плейсхолдер. Сохрани кадр PIE как `Docs/Media/Screenshots/crouch.png`.*

#### Вспышка и декаль

Выстрел из винтовки: `NS_MuzzleFlash` у оружия и декаль попадания на стене.

![Вспышка и декаль](Docs/Media/Screenshots/muzzle_decal.png)

*Плейсхолдер. Сохрани кадр PIE как `Docs/Media/Screenshots/muzzle_decal.png`.*

#### Журнал квестов

Журнал, пока активна строка `Kill the guards`: `0 / 3` и таймер.

![Журнал квестов](Docs/Media/Screenshots/quest_journal.png)

*Плейсхолдер. Сохрани кадр PIE как `Docs/Media/Screenshots/quest_journal.png`.*

#### Провал миссии

Баннер `MISSION IS FAILED` после таймера `Kill the guards`.

![Провал миссии](Docs/Media/Screenshots/mission_failed.png)

*Плейсхолдер. Сохрани кадр PIE как `Docs/Media/Screenshots/mission_failed.png`.*

#### Победа на карте выхода

Экран `Victory` и кнопка `Restart` на `L_Labyrinth_Exit`.

![Победа на карте выхода](Docs/Media/Screenshots/exit_victory.png)

*Плейсхолдер. Сохрани кадр PIE как `Docs/Media/Screenshots/exit_victory.png`.*

### Видео

Запиши один проход и сохрани его как `Docs/Media/Videos/gameplay_demo.mp4`. Файл по этому пути сейчас — старое демо коридора. Замени его этим дублем.

Забег начинается с `Reach the zone`. Кадры 8–11 снимаются, пока активна строка `Kill the guards` или `Reach the exit`.

1. Play на `L_Labyrinth`. Подержи журнал: `Reach the zone`, `0 / 1` и три тусклые строки ниже.
2. Нажми `E` у рычага и пройди в дверь, пока не кончились три секунды.
3. Зажми Left Ctrl и пройди мимо патрульного стража в приседе.
4. Отпусти Ctrl, зажми Left Shift и пробеги спринт. Полоска выносливости падает. Шаги переключаются на звук бега.
5. Нажми `E` рядом с `BP_WeaponPickup`. Винтовка видна за спиной, виджет патронов показывает `10` в магазине и `30` в запасе.
6. Достань винтовку клавишей `1` и выстрели в стену. В кадре вспышка и декаль.
7. Выстрели в турель. Она замолкает, играет `NS_TurretStun`.
8. Пока активна `Kill the guards`, подержи журнал на `0 / 3` с убывающими секундами.
9. Дай таймеру истечь. Подержи `MISSION IS FAILED`, пока карта снова не загрузит `L_Labyrinth`. Для короткого дубля поставь `TimeLimitSeconds` в `DA_Quest_KillBots` на `15`, потом верни `180`.
10. При активном `Exit` зайди в коридорный `BP_Goal`. `L_Labyrinth_Exit` открывается без Stop. Журнал по-прежнему показывает `Reach the exit`.
11. Зайди в цель комнаты выхода. Подержи `Victory` и `Restart`.

*Плейсхолдер. Сохрани запись как `Docs/Media/Videos/gameplay_demo.mp4`.*

## Требования и запуск

### Требования

- Unreal Engine **5.4.4**.
- Файл проекта `Labyrinth.uproject`.

### Запуск проекта

1. Открой `Labyrinth.uproject` в Unreal Engine 5.4.4.
2. Дождись загрузки проекта и шейдеров.
3. Нажми **Play**.

Стартовая карта редактора и игры — `Content/Labyrinth/Maps/L_Labyrinth`. Режим — `BP_LabyrinthGameMode`, пешка — `BP_LabyrinthCharacter`.

`L_PinTest` и `L_WireTest` в той же папке собраны для проверки отдельных акторов. Забег идёт на `L_Labyrinth` и `L_Labyrinth_Exit`.

## Карта и игровой цикл

| Карта | GameMode | Назначение |
| --- | --- | --- |
| `L_Labyrinth` | `BP_LabyrinthGameMode` | Коридор, `Spawner_Guard` и цель, которая открывает комнату выхода |
| `L_Labyrinth_Exit` | `BP_LabyrinthGameMode` | Коридоры выхода, `Spawner_GuardRed` и цель, которая заканчивает забег |

Связи на коридоре — свойства экземпляров: рычаг и плита указывают на `ControlActor`, лазер — на `TargetTurret`, клавиатура — на дверь выхода.

1. На `L_Labyrinth` GameMode сбрасывает забег и запускает `Quest.ReachZone`. При переходе в комнату выхода прогресс сохраняется.
2. `E` у рычага открывает первую дверь. У неё `OpenSeconds` = `3`, затем она закрывается.
3. Ящик берётся на `E` и ставится на плиту. Пока на плите что-то стоит, ворота подняты.
4. Left Ctrl сажает в присед. Left Shift включает спринт, если персонаж не в приседе. Оба тратят выносливость.
5. Лазер будит `BP_Turret`. Без винтовки левая кнопка мыши глушит её на `StunSeconds` = `3`. С винтовкой та же кнопка стреляет через `GA_Shoot`.
6. Нажатие `E` в зоне `BP_WeaponPickup` один раз выдаёт `GA_Shoot` и заполняет магазин из `DA_Weapon`. Винтовка остаётся за спиной до нажатия `1`.
7. `BP_BotSpawner` сообщает о гибели стража. Квестовая подсистема засчитывает её активным целям.
8. У ворот `BP_Goal` публикует `Location.ExitGate`. GameMode разрешает перейти на `L_Labyrinth_Exit` при активном `Quest.Exit`.
9. Во второй комнате `Location.ExitRoom` завершает `Quest.Exit`. Затем срабатывают `NS_GoalFlash`, задержка и `ResolveRun` с победой.
10. Ноль здоровья вызывает ragdoll, `Event.Player.Died` и `Defeat`. `Restart` возвращает в коридор. После `Victory` он повторяет комнату выхода.

## Управление

Ввод — Enhanced Input и контекст `IMC_Labyrinth` в `Content/Labyrinth/Core/EnhacedInput`.

| Действие | Input Action | Клавиши |
| --- | --- | --- |
| Движение | `IA_Move` | WASD |
| Обзор | `IA_Look` | Мышь |
| Прыжок | `IA_Jump` | Space |
| Взаимодействие | `IA_Interact` | E |
| Присед | `IA_Stealth` | Left Ctrl |
| Спринт | `IA_Sprint` | Left Shift |
| Экипировка | `IA_Equip` | 1 |
| Выстрел | `IA_Fire` | Левая кнопка мыши |
| Перезарядка | `IA_Reload` | R |

`BP_LabyrinthCharacter` — персонаж от третьего лица. Без оружия в руках тело поворачивается по движению, с винтовкой в руках — за камерой.

`E` вызывает `Interact` у актора в `CurrentInteract`, если тот реализует `BPI_Ineractable`. Пока несётся ящик (`CarriedCrate`), то же `E` только бросает его.

До подбора винтовки левая кнопка мыши вызывает `TryStunTurret`: луч по каналу `Laser`. Попадание в `BP_Turret` вызывает `Stun`. Этот луч не наносит урон. После подбора левая кнопка стреляет через `GA_Shoot`, только когда винтовка в руках и готова к выстрелу.

Присед и спринт начинаются, только пока `Stamina` больше нуля.

## Игровые механики

### Здоровье и поражение

Здоровье персонажа — атрибуты `Health` и `MaxHealth` на `PlayerAttributeSet`. Стартовые значения 100 лежат в `DT_PlayerAttributes`. `BPC_HealthComponent` читает их через `GetHealth` и `GetMaxHealth`.

- Попадание применяет `GE_Damage`. `Data.Damage` — это минус `DA_Combat.Damage` (25).
- То же попадание вызывает `ReceiveImpulse`. Горизонтальный толчок — `ImpulseStrength` 900. Толчок вверх — `ImpulseUp` 280.
- Аптечка применяет `GE_Heal`. `Data.Heal` — это `HealAmount` (50).
- На нуле `PlayerAttributeSet` шлёт `OnHealthDepleted`. Через `BP_BaseCharacter.HandleHealthDepleted` вызывается `HandleDeathPresentation` игрока. Перед `ShowDefeat` он публикует `Event.Player.Died` + `Character.Player`. Провал при этом событии настроен в `DA_Quest_KillBots`.

Флаг `bRunFinished` на режиме игры ставится на первом исходе. Победа после этого не становится поражением, и поражение не становится победой.

### Присед, спринт и выносливость

`DA_Movement` на `BP_BasePlayerCharacter` задаёт `WalkSpeed` 400, `CrouchSpeed` 200 и `SprintSpeed` 650.

`IA_Stealth.Started` запрашивает `Crouch` и ставит `MaxWalkSpeedCrouched` из `CrouchSpeed`. Только при фактическом приседе `OnStartCrouch` добавляет `State.Stealth`. `Completed` и `Canceled` вызывают `StopStealth`: отменяют запрос и снимают тег. `IA_Sprint` Started, если нет `State.Stealth`, ставит `MaxWalkSpeed` из `SprintSpeed` и добавляет `State.Sprinting`. Completed возвращает `WalkSpeed` и снимает тег.

`ABP_Manny` выбирает `BS_Crouch` по `bIsCrouched` до слоя винтовки. Отдельный `GE_StealthVisual` активирует `GCN_Stealth`: частичная маскировка с голубой кромкой, движущейся полосой, звуком и виньеткой. Эффект не даёт невидимости для ИИ. [Настройка приседа и маскировки, графы и проверка в PIE](Stealth.md).

`AIC_Guard` вызывает `UpdateSightRadius`. Радиус — `StealthSightRadius` 500 при `State.Stealth`, `SprintSightRadius` 2200 при `State.Sprinting` и `SightRadius` 1200 в остальных случаях.

`BS_MM_WalkRun` берёт уведомления только из анимации с наибольшим весом. При обычной скорости 400 см/с это уже `MM_Run_Fwd`. В ней восстановлены шесть `AN_Footstep` по маркерам `L` и `R`, как в `MM_Walk_Fwd`. Уведомление вызывает `Footstep` у игрока. Луч вниз теперь проходит 120 см от центра капсулы: прежние 80 см не достигали пола при полувысоте 90 см.

`Footstep` выбирает строку `Metal` или `Concrete` в `DT_Footsteps` по физическому материалу пола. Если луч промахнулся, используется `Metal`. Тег `State.Sprinting` выбирает `SprintSound`, без него играет `WalkSound`. `EmitFootstep` воспроизводит звук и сообщает о шуме стражам.

Выносливость стартует со 100. Три бесконечных эффекта тикают раз в секунду. `GE_StealthVisual` не имеет периода и не меняет атрибуты:

| Эффект | Изменение | Пока |
| --- | --- | --- |
| `GE_StaminaRegen` | +10 | нет `State.Sprinting` |
| `GE_StealthStamina` | −15 | стоит `State.Stealth` |
| `GE_SprintStamina` | −20 | стоит `State.Sprinting` |

`OnStaminaDepleted` вызывает `HandleStaminaDepleted`. Спринт возвращается к `WalkSpeed` и теряет `State.Sprinting`. Присед вызывает `UnCrouch` и теряет `State.Stealth`.

### Винтовка

[Как вручную собрать экипировку, прицел и общую стрельбу в Blueprint](RifleAim.md)

`BP_WeaponPickup` вызывает `GrantWeapon` у игрока. Функция выдаёт `GA_Shoot`, заполняет магазин и запас из `DA_Weapon` (10 и 30 патронов), крепит винтовку за спиной и ставит `bHasWeapon`. Клавиша `1` переключает `AM_EquipRifle` и `AM_HolsterRifle`. Нажатие `R` запускает `AM_ReloadRifle`, если магазин неполный и есть запас.

У `WeaponMesh` игрока отключён `Hidden in Game`: этот флаг скрывал винтовку даже после `Set Visibility(true)`. До подбора её скрывает `BeginPlay`, при подборе показывает `GrantWeapon`. Все три вызова `AttachWeapon` для `clavicle_r` используют положение и поворот из `BP_BaseCharacter → WeaponMesh`, чтобы винтовка возвращалась на то же место за спиной.

**Проверка на `L_Labyrinth`:** пройди обычным шагом, зажми Shift и остановись. Звук должен смениться при спринте и прекратиться при остановке. Подбери винтовку на `E`, затем дважды нажми `1` с паузой до конца каждого монтажа. Винтовка должна быть видна сначала за спиной, затем в руках и снова за спиной.

Вне PIE запусти `Scripts/run_python.sh Scripts/fix_rifle_footsteps.py` для проверки ассетов без записи. Результат — `RIFLE_FOOTSTEPS_OK`. Для повторного применения исправлений к исходным ассетам добавь перед командой `BP_REPAIR=1`.

`GetRifleAimPoint` у игрока определяет цель по экранному перекрестью, у стражей — по направлению тела. Общая `GA_Shoot` проверяет путь от дула: если камера видит цель поверх укрытия, а ствол закрыт, выстрел попадает в укрытие.

`GA_Shoot` бьёт лучом на `TraceDistance` 5000. Кулдаун — `GE_ShootCooldown`, длительность `Cooldown` 0.75. Попадание в персонажа применяет `GE_Damage` и `ReceiveImpulse`. Выстрел играет `MS_Shoot` и `NS_MuzzleFlash`. Попадание в стену играет `MS_Impact`, `NS_Impact` и декаль.

Попадание также шлёт `Event.Weapon.Hit` актору, в которого попали. `BP_Turret` на `BeginPlay` выдаёт `GA_TurretStun`. Способность срабатывает на это событие и вызывает `Stun` турели. `GA_Shoot` не кастует `BP_Turret` и не вызывает `Stun`.

`WBP_AmmoBar` показывает патроны в магазине и запас.

### Квесты

Акторы вызывают `Post Event(EventTag, TargetTag, Count)` у независимой шины `ULabyrinthEventSubsystem`. Подписчик `ULabyrinthQuestSubsystem::ReportEvent` сопоставляет оба тега с активными целями. Описания лежат в `Data/Quests/DA_Quest_*`, прогресс каждого забега — в `GameInstance`.

1. `Quest.ReachZone` — войти в `RifleZone` перед винтовкой.
2. `Quest.PickupWeapon` — получить винтовку на `E`.
3. `Quest.KillBots` — уничтожить трёх стражей за 180 секунд. При тайм-ауте HUD показывает `MISSION IS FAILED`, блокирует ввод и спустя 5 секунд открывает `L_Labyrinth`. При смерти игрока отображается только `Defeat`.
4. `Quest.Exit` — пройти ворота и дойти до цели во второй комнате.

`WBP_QuestPanel` обновляется по `OnQuestUpdated`. `GetQuestList` сортирует задания по `DisplayOrder`. Активная строка яркая, выполненная зелёная, неактивная тусклая, проваленная красная. Секунды обновляются таймером.

[Настройка квестов, пример второго подписчика, сборка и тесты](Quests.md). `Labyrinth.Quests.PIE` проверяет обе карты, `check_quest_journal.py` — названия и подсветку строк в UMG.

### Рычаг и дверь на время

`BP_Lever`, `BP_Door` и `BP_LiftingGate` связаны через `BP_ControlActor`. У рычага, плиты и клавиатуры есть поле `ControlActor`, которое указывает на дверь или ворота. `OnControl` с `bActive` = true открывает их.

`BP_Door`:

- `bStartClosed` задаёт, закрыта ли дверь в начале.
- `OpenForDuration` поворачивает дверь к `OpenRotation` и ставит `bIsOpen`.
- Когда `OpenSeconds` больше нуля, `CloseTimer` вызывает `CloseDoor` через это число секунд.
- Когда `OpenSeconds` равен нулю, дверь остаётся открытой.

На `L_Labyrinth` у двери рычага `OpenSeconds` = `3`. У двери ПИН `OpenSeconds` = `0`.

Открытие и закрытие играют `SA_Door` (`S_DoorOpen_001`, `S_DoorClose_001`). Меш двери — `Door_Simple`.

### Ящик, плита и ворота

`BP_Crate` реализует `BPI_Ineractable`.

1. `Interact` поднимает ящик, если персонаж ничего не несёт.
2. Ящик крепится к камере и сдвигается вперёд, чтобы оставаться в кадре.
3. Пока его несут, коллизия меша и объёма взаимодействия выключена.
4. Второе `E` вызывает `Drop`: ящик отцепляется и падает перед персонажем, коллизия возвращается.

`BP_Plate` считает входы и выходы своего объёма в `OverlapCount`. Пока счётчик больше нуля, плита шлёт `OnControl(true)` своему `ControlActor`. Когда счётчик падает до нуля, она шлёт `OnControl(false)`.

`BP_LiftingGate` поднимается и опускается по `OnControl`. Звуки ворот — `S_DoorOpen_000` и `S_DoorClose_000`. Меш ворот — `Door_DarkMetal`.

### Лазер и турель

Каждый кадр `BP_Laser` пускает луч от `BeamStart` к `BeamEnd` по каналу `Laser`. Если луч попадает в `BP_LabyrinthCharacter`, лазер вызывает `Alert` у `TargetTurret`. Сам луч здоровье не снимает. Попадание лазера в стену или игрока спавнит `NS_LaserHit`.

`BP_Turret` переключается между `Patrol` и `Shoot` по `E_TurretState`.

- В `Patrol` турель водит сектором по таймлайну.
- В `Shoot` она целится лучом и при попадании применяет `GE_Damage`. Выстрел играет `SA_TurretShoot`.
- `Alert` переводит турель в `Shoot` и ставит `bLaserAlert`.
- `Stun` ставит `bStunned`, возвращает состояние в `Patrol` и вызывает `EndStun` через `StunSeconds`. На уровне `StunSeconds` = `3`. На время стана играет `NS_TurretStun`. Повторное попадание обновляет таймер.

Без винтовки `TryStunTurret` вызывает этот `Stun` напрямую. С винтовкой его вызывает `GA_TurretStun` после `Event.Weapon.Hit`.

### Аптечка

`BP_HealthPickup` лечит при входе в `PickupVolume`, без `E`.

1. Объём перекрывает `BP_LabyrinthCharacter`.
2. `GE_Heal` добавляет `HealAmount`. На уровне это `50`.
3. Актор уничтожается.

Свечение — `NS_HealthGlow` и `M_HealthGlow`. Вспышка лечения — `NS_HealthHeal`.

### Записка и ПИН-код

`BP_Note` показывает `PinCode` на `Text Render`. На уровне `PinCode` = `1234`.

`BP_Keypad` открывается через `Interact`, когда игрок стоит в `InteractVolume` и не несёт ящик.

1. На экран добавляется `WBP_Keypad`, курсор виден, режим ввода — UI Only.
2. `SubmitPin` сравнивает строку с `CorrectPin`. На уровне `CorrectPin` = `1234`.
3. Верный код возвращает Game Only и вызывает `OnControl(true)` у `ControlActor`. Этот актор — дверь выхода, у неё `OpenSeconds` = `0`.
4. `CloseKeypad` убирает виджет и оставляет дверь закрытой.

Неверный код оставляет дверь закрытой. Блокировки нет.

### Цель и комната выхода

У `BP_Goal` один граф на обе карты. После проверки игрока он публикует `Event.Location.Reached` с тегом ворот или комнаты. В коридоре `CanEnterExit` разрешает `Open Level` только при активном `Quest.Exit`. Во второй комнате `CanResolveExit` пропускает к эффекту и победе только после завершения квеста.

`ResolveRun` на `BP_LabyrinthGameMode`:

1. Если `bRunFinished` уже стоит, вызов заканчивается.
2. Флаг ставится до создания виджета.
3. Ввод пешки выключается. Контроллер переходит в UI Only, курсор виден.
4. Создаётся `WBP_GameResult` со значением победы.

`L_Labyrinth_Exit` — три коридора из того же набора. `PlayerStart` стоит в первом коридоре. `Spawner_GuardRed` спавнит `BP_GuardRed`. Актор цели на этой карте подписан `ExitGoal`.

### Окружение

Геометрия коридора, двери, ворота, ящик, стойки лазера и мелкий реквизит собраны из Modular Sci-Fi MegaKit и лежат в `Content/Labyrinth/Art/SciFi`.

Фон коридора — лупы в `Content/Labyrinth/Audio/Ambient`. Разовые звуки двери, металла, лазера и выстрела турели лежат в `Content/Labyrinth/Audio/SFX`.

## Данные

Ассеты настроек лежат в `Content/Labyrinth/Data`. Классы — `BP_CombatSettings`, `BP_MovementSettings`, `BP_GuardSettings` и `BP_WeaponSettings`.

| Ассет | Поля |
| --- | --- |
| `DA_Combat` | `Damage` 25, `HealAmount` 50, `ImpulseStrength` 900, `ImpulseUp` 280 |
| `DA_Movement` | `WalkSpeed` 400, `SprintSpeed` 650, `CrouchSpeed` 200 |
| `DA_Guard` | `PatrolSpeed` 150, `SightRadius` 1200, `StealthSightRadius` 500, `SprintSightRadius` 2200 |
| `DA_Weapon` | `TraceDistance` 5000, `Cooldown` 0.75, `MagazineSize` 10, `SpareAmmo` 30 |

`DT_PlayerAttributes` ставит `Health`, `MaxHealth`, `Stamina` и `MaxStamina` в 100.

`DT_Footsteps` использует `F_FootstepRow` (`WalkSound`, `SprintSound`). Строки — `Metal` и `Concrete`. `DefaultEngine.ini` сопоставляет `SurfaceType1` с Metal и `SurfaceType2` с Concrete.

Asset Manager загружает `LabyrinthQuestDefinition` из `Data/Quests`. Изменяй цели и условия прямо в `DA_Quest_*`.

## Чеклист PIE

- `E` у рычага открывает первую дверь на 3 секунды.
- Ящик на плите держит ворота. Подъём ящика опускает ворота.
- Лазер будит турель. Без винтовки левая кнопка мыши глушит её на 3 секунды.
- WASD проигрывает шаг, бег и прыжок.
- На Left Ctrl персонаж приседает, двигается со скоростью 200, слышны шаги, появляется маскировка. При отпускании и на нуле выносливости возвращаются обычные материалы и камера. Повторить с винтовкой в руках. Радиус зрения стража в стелсе — 500. Left Shift включает спринт на 650 и ставит радиус 2200.
- Выносливость стартует со 100. Она растёт на 10 в секунду, пока персонаж не спринтует. Присед тратит 15 в секунду. Спринт тратит 20 в секунду и останавливает рост. На нуле присед и спринт сбрасываются.
- Аптечка возвращает 50 и исчезает.
- Подбор винтовки показывает патроны `10` и запас `30`. Выстрел в стену оставляет декаль и играет вспышку. Выстрел в турель глушит её на 3 секунды и играет `NS_TurretStun`. Выстрел в стража снимает 25 здоровья и толкает тело.
- Журнал открывается на `Reach the zone`, `0 / 1`, с тремя тусклыми строками.
- До нажатия `E` вход в `RifleZone` открывает `Pick up the weapon`. Выдача оружия запускает таймер стражей.
- Пока активна `Kill the guards`, строка читается `0 / 3`, секунды убывают. Три смерти стражей красят строку в зелёный и стартуют `Reach the exit`.
- Если у `DA_Quest_KillBots` поставить `TimeLimitSeconds` 15, ожидание таймера показывает `MISSION IS FAILED`, блокирует ввод и через 5 секунд грузит `L_Labyrinth`. После проверки верни лимит 180.
- Цель коридора молчит, пока активный id не `Exit`. Затем она открывает `L_Labyrinth_Exit` без Stop.
- Цель на `L_Labyrinth_Exit` показывает `Victory`. `Restart` там перезагружает эту карту. `Restart` на `Defeat` открывает `L_Labyrinth`.
- Ноль здоровья роняет ragdoll и показывает `Defeat`.

## Пользовательский интерфейс

Интерфейс — UMG. `BP_LabyrinthHUD` создаёт игровой HUD и баннер провала квеста.

### HUD

`WBP_PlayerInterface` показывает:

- **Здоровье** — `WBP_HealthBar`. `UpdateHealth` читает `GetHealth` и `GetMaxHealth` у `BPC_HealthComponent`.
- **Выносливость** — `WBP_StaminaBar`, из `PlayerAttributeSet.Stamina` и `MaxStamina`.
- **Патроны** — `WBP_AmmoBar`, магазин и запас, после подбора винтовки.
- **Прицел** — `RifleCrosshair`. Его положение и точку наведения задаёт один [якорь панели](RifleAim.md#как-подвинуть-только-прицел).
- **Время** — `TimeText` как `{M}:{S}`, из `GetRunTime` у `BP_LabyrinthGameState`.
- **Квесты** — `WBP_QuestPanel` слева сверху, по одному `WBP_QuestEntry` на квест.

### Клавиатура ПИН

`WBP_Keypad` — панель в центре экрана.

- `EnteredText` показывает введённую строку.
- Кнопки `Button0`–`Button9` дописывают цифру.
- `ButtonOk` с подписью `OK` отправляет код в `SubmitPin`.
- `ButtonClear` очищает строку.
- `ButtonClose` с подписью `Close` вызывает `CloseKeypad`.

Пока панель открыта, курсор виден, и мышь не крутит камеру.

### Экран результата

`WBP_GameResult` получает `bVictory` при создании.

- `ResultText` — `Victory` или `Defeat`.
- `RestartButton` с подписью `Restart` видна в обоих случаях.
- `Victory` вызывает `RestartLevel` текущей карты.
- `Defeat` вызывает `Open Level` для `L_Labyrinth`.

`WBP_QuestFailed` — отдельный баннер. Его подпись — `MISSION IS FAILED`. Это не экран поражения.

## Архитектура проекта

| Система | Главные классы | Ответственность |
| --- | --- | --- |
| Персонаж | `BP_BaseCharacter`, `BP_BasePlayerCharacter`, `BP_LabyrinthCharacter` | Движение, взаимодействие, присед, спринт, винтовка, луч оглушения |
| Атрибуты | `UPlayerAttributeSet` | `Health`, `MaxHealth`, `Stamina`, `MaxStamina` |
| Стражи | `BP_BaseNpcCharacter`, `BP_Guard`, `BP_GuardRed`, `AIC_Guard`, `BT_Guard`, `BP_BotSpawner` | Патруль, зрение и счёт убийств |
| Квесты | `ULabyrinthEventSubsystem`, `ULabyrinthQuestSubsystem`, `DA_Quest_*` | События, цели, прогресс, таймеры и переходы |
| Режим | `BP_LabyrinthGameMode` | Старт `ReachZone`, `ResolveRun`, один исход на забег |
| Состояние | `BP_LabyrinthGameState` | Время забега и `OnGameTicked` |
| HUD | `BP_LabyrinthHUD` | Игровой интерфейс и баннер провала квеста |
| Ввод | `IMC_Labyrinth` | Движение, обзор, прыжок, взаимодействие, присед, спринт, экипировка, выстрел, перезарядка |
| Препятствия | `BP_Lever`, `BP_Door`, `BP_Crate`, `BP_Plate`, `BP_LiftingGate`, `BP_Laser`, `BP_Turret` | Дверь на время, ящик, ворота, лазер и турель |
| Бой | `GA_Shoot`, `GA_TurretStun`, `DA_Combat`, `DA_Weapon` | Выстрел, импульс, декаль и стан турели по `Event.Weapon.Hit` |
| Финиш | `BP_Note`, `BP_Keypad`, `BP_HealthPickup`, `BP_Goal`, `BP_WeaponPickup` | ПИН, аптечка, винтовка и две цели |
| Интерфейс | `WBP_PlayerInterface`, `WBP_QuestPanel`, `WBP_QuestFailed`, `WBP_Keypad`, `WBP_GameResult` | HUD, журнал, баннер провала, ПИН и исход забега |

## Структура каталогов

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

Папка ввода на диске называется `EnhacedInput`: так она названа в проекте.
