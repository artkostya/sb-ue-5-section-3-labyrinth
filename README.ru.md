# Лабиринт

[English](README.md) | **Русский**

**Лабиринт** — стелс-шутер от третьего лица на Unreal Engine 5.4. В первом коридоре игрок находит винтовку, открывает двери рычагом и ПИН-кодом, ставит ящик на плиту и проходит мимо лазера и турели. После подбора оружия у игрока есть три минуты на двух синих стражей. За воротами начинается второй бой: чтобы добраться до выхода, нужно победить шестерых красных стражей. На этот раз ограничения по времени нет.

Проект сочетает **Blueprint и C++**. Персонажи, механизмы и интерфейс находятся в `Content/Labyrinth/`. Модуль `Labyrinth` отвечает за атрибуты персонажей, игровые события и прогресс квестов. Стрельба, урон и эффекты используют Gameplay Ability System (GAS). Коридоры собраны из Modular Sci-Fi MegaKit (CC0), звуки дверей, лазера, турели и окружения взяты из Kenney Sci-Fi Sounds (CC0).

## Содержание

- [Демонстрация](#демонстрация)
- [Требования и запуск](#требования-и-запуск)
- [Карта и игровой цикл](#карта-и-игровой-цикл)
- [Управление](#управление)
- [Игровые механики](#игровые-механики)
  - [Здоровье и поражение](#здоровье-и-поражение)
  - [Присед, спринт и выносливость](#присед-спринт-и-выносливость)
  - [Винтовка](#винтовка)
  - [Стражи и патрулирование](#стражи-и-патрулирование)
  - [Квесты](#квесты)
  - [Рычаг и дверь на время](#рычаг-и-дверь-на-время)
  - [Ящик, плита и ворота](#ящик-плита-и-ворота)
  - [Лазер и турель](#лазер-и-турель)
  - [Аптечки и боеприпасы](#аптечки-и-боеприпасы)
  - [Записка и ПИН-код](#записка-и-пин-код)
  - [Цель и комната выхода](#цель-и-комната-выхода)
  - [Окружение](#окружение)
- [Пользовательский интерфейс](#пользовательский-интерфейс)
  - [HUD](#hud)
  - [Клавиатура ПИН](#клавиатура-пин)
  - [Экран результата](#экран-результата)
- [Архитектура проекта](#архитектура-проекта)
  - [Данные](#данные)
- [Структура каталогов](#структура-каталогов)

## Демонстрация

### Скриншоты

Снято в Play In Editor (UE 5.4). Для части кадров использованы отдельная камера и дополнительное освещение.

#### Начало забега

Стартовый коридор. В журнале активно задание `Reach the zone`, остальные четыре строки приглушены. Таймер забега отсчитывает время от `05:00`.

![Стартовый коридор](Docs/Media/Screenshots/quest_journal.png)

#### Дверь на таймере

Рычаг и открытая дверь. Персонаж проходит в проём до истечения трёх секунд.

![Рычаг и открытая дверь](Docs/Media/Screenshots/timed_door.png)

#### Ящик, плита и ворота

Персонаж несёт ящик перед собой к свободной плите.

![Персонаж несёт ящик перед собой к свободной плите](Docs/Media/Screenshots/crate_carry.png)

Ящик остаётся на плите, игрок отходит от неё, ворота подняты.

![Ящик остаётся на плите, игрок отходит от неё, ворота подняты](Docs/Media/Screenshots/crate_plate.png)

#### Зона оружия и подбор винтовки

В зоне винтовки задание `Reach the zone` выполнено. Активно `Pick up the weapon`, винтовка ещё на месте.

![В зоне винтовки задание Reach the zone выполнено](Docs/Media/Screenshots/rifle_zone.png)

После `E` винтовка за спиной, в магазине `10` патронов, в запасе `30`. У `Kill the guards` видны `0 / 2` и обратный отсчёт.

![После E винтовка за спиной, в магазине 10 патронов, в запасе 30](Docs/Media/Screenshots/rifle_pickup.png)

#### Патруль, маскировка и спринт

Синий страж патрулирует коридор, пока игрок держится на расстоянии.

![Синий страж патрулирует коридор, пока игрок держится на расстоянии](Docs/Media/Screenshots/guard_patrol.png)

Персонаж в приседе. На полупрозрачном силуэте видны голубая кромка и полоса сканирования, по краям экрана — виньетка.

![Персонаж в приседе](Docs/Media/Screenshots/crouch.png)

Персонаж бежит без маскировки, полоска выносливости частично опустела.

![Персонаж бежит без маскировки, полоска выносливости частично опустела](Docs/Media/Screenshots/sprint.png)

#### Прицел, выстрел и перезарядка

Винтовка в руках, перекрестье над правым плечом персонажа наведено на цель.

![Винтовка в руках, перекрестье над правым плечом персонажа наведено на цель](Docs/Media/Screenshots/rifle_aim.png)

Вспышка у дула в момент выстрела и счётчик патронов в магазине.

![Вспышка у дула в момент выстрела и счётчик патронов в магазине](Docs/Media/Screenshots/muzzle_flash.png)

Крупный план стены: искры в точке попадания и след от предыдущей пули.

![Крупный план стены: искры в точке попадания и след от предыдущей пули](Docs/Media/Screenshots/rifle_impact.png)

Смена магазина после нескольких выстрелов. В кадре видны руки и запас патронов.

![Смена магазина после нескольких выстрелов](Docs/Media/Screenshots/rifle_reload.png)

#### Лазер и турель

Лазерный луч пересекает коридор перед турелью.

![Лазерный луч пересекает коридор перед турелью](Docs/Media/Screenshots/laser_turret.png)

После попадания турели у персонажа осталось `75` очков здоровья.

![После попадания турели у персонажа осталось 75 очков здоровья](Docs/Media/Screenshots/turret_hit.png)

Эффект оглушения вокруг турели во время трёхсекундной паузы в стрельбе.

![Эффект оглушения вокруг турели во время трёхсекундной паузы в стрельбе](Docs/Media/Screenshots/turret_stun.png)

#### Лечение и боеприпасы

Аптечка до подбора, над ней светятся кресты.

![Аптечка до подбора, над ней светятся кресты](Docs/Media/Screenshots/health_pickup.png)

Вспышка лечения и восстановленная полоска здоровья. Аптечка исчезла.

![Вспышка лечения и восстановленная полоска здоровья](Docs/Media/Screenshots/health_heal.png)

До и после подбора ящика патронов на второй карте. Запас увеличился с `30` до `40`, в магазине осталось `10` патронов.

![До и после подбора ящика патронов на второй карте](Docs/Media/Screenshots/ammo_pickup.png)

#### Бой с синими стражами

Выстрел снимает последние очки здоровья у первого синего стража. В журнале у `Kill the guards` видны `1 / 2` и оставшееся время.

![Выстрел снимает последние очки здоровья у первого синего стража](Docs/Media/Screenshots/blue_guards.png)

#### Записка и ПИН-код

Записка с читаемым кодом `1234`.

![Записка с читаемым кодом 1234](Docs/Media/Screenshots/pin_note.png)

На клавиатуре набран код, видны кнопки `C`, `OK` и `Close`.

![На клавиатуре набран код, видны кнопки C, OK и Close](Docs/Media/Screenshots/keypad.png)

#### Переход и бой с красными стражами

Открытая дверь первой карты, в журнале зелёная строка `Kill the guards` со счётом `2 / 2`.

![Открытая дверь первой карты, в журнале зелёная строка Kill the guards со счётом 2 / 2](Docs/Media/Screenshots/exit_gate.png)

Красные стражи в коридоре второй карты. У `Kill the red guards` виден счётчик из шести без таймера, первые три задания выполнены.

![Красные стражи в коридоре второй карты](Docs/Media/Screenshots/red_guards.png)

#### Финальная зона и победа

После `6 / 6` активен `Reach the exit`, персонаж стоит перед финальной зоной.

![После 6 / 6 активен Reach the exit, персонаж стоит перед финальной зоной](Docs/Media/Screenshots/exit_ready.png)

Вспышка при входе в зону, все пять заданий выполнены.

![Вспышка при входе в зону, все пять заданий выполнены](Docs/Media/Screenshots/goal_flash.png)

Экран `Victory` с кнопкой `Restart` на второй карте.

![Экран Victory с кнопкой Restart на второй карте](Docs/Media/Screenshots/exit_victory.png)

#### Поражение и истечение времени

Здоровье на нуле, персонаж падает в режиме ragdoll, на экране `Defeat` и `Restart`.

![Здоровье на нуле, персонаж падает в режиме ragdoll, на экране Defeat и Restart](Docs/Media/Screenshots/defeat.png)

Время боя с синими истекло. На экране красная строка квеста и баннер `MISSION IS FAILED` без кнопки перезапуска.

![Время боя с синими истекло](Docs/Media/Screenshots/mission_failed.png)

### Видео

[Демонстрация прохождения](Docs/Media/Videos/gameplay_demo.mp4) начинается с гибели у лазера и турели, затем показывает полный забег: дверь на таймере, ящик и ворота, подбор винтовки, бой с синими стражами, записку и ПИН-код, вторую карту, бой с красными стражами и экран `Victory`.

## Требования и запуск

### Требования

- Unreal Engine **5.4** с поддержкой C++ и плагином `GameplayAbilities`.
- Файл `Labyrinth.uproject`, исходный код модуля `Labyrinth` и плагины, указанные в файле проекта.

### Запуск проекта

1. Откройте `Labyrinth.uproject` в Unreal Engine 5.4. Если редактор предложит собрать модуль `Labyrinth`, подтвердите сборку.
2. Дождитесь загрузки проекта и компиляции шейдеров.
3. Откройте `L_Labyrinth` и нажмите **Play**. Прямой запуск `L_Labyrinth_Exit` пропускает задания, необходимые для финала.

Стартовая карта редактора и игры — `Content/Labyrinth/Maps/L_Labyrinth`. Режим — `BP_LabyrinthGameMode`, пешка — `BP_LabyrinthCharacter`.

`L_PinTest` и `L_WireTest` в `Maps/Tests` собраны для проверки отдельных акторов. Забег идёт на `L_Labyrinth` и `L_Labyrinth_Exit`.

## Карта и игровой цикл

| Карта | GameMode | Назначение |
| --- | --- | --- |
| `L_Labyrinth` | `BP_LabyrinthGameMode` | Механизмы коридора, винтовка, аптечка, синие стражи и переход на вторую карту |
| `L_Labyrinth_Exit` | `BP_LabyrinthGameMode` | Коридоры выхода, аптечка, ящик патронов, красные стражи и `ExitGoal` |

Связи на коридоре — свойства экземпляров: рычаг и плита указывают на `ControlActor`, лазер — на `TargetTurret`, клавиатура — на дверь выхода.

1. В начале `L_Labyrinth` журнал показывает `Reach the zone`. Подойдите к винтовке и нажмите `E`, чтобы подобрать её. С этого момента идёт отсчёт 180 секунд.
2. Чтобы пройти коридор, откройте рычагом дверь на три секунды и поставьте ящик на плиту. Ворота останутся поднятыми, пока плита нажата.
3. Обойдите лазер или оглушите турель. Подберите аптечку, если потеряли здоровье.
4. Достаньте винтовку клавишей `1` и победите двух синих стражей до окончания отсчёта. Если время истечёт, через пять секунд забег начнётся заново.
5. Найдите на записке код `1234` и введите его на клавиатуре. Код открывает дверь, а выполненное задание `Kill the guards` разрешает переход за ней.
6. На `L_Labyrinth_Exit` персонаж получает винтовку. Победите шестерых красных стражей и войдите в финальную зону после активации `Reach the exit`.
7. После `Victory` кнопка `Restart` повторяет вторую карту. Если здоровье падает до нуля, появляется `Defeat`, и `Restart` возвращает игрока на первую карту.

## Управление

Ввод — Enhanced Input и контекст `IMC_Labyrinth` в `Content/Labyrinth/Core/EnhancedInput`.

| Действие | Input Action | Клавиши |
| --- | --- | --- |
| Движение | `IA_Move` | WASD |
| Обзор | `IA_Look` | Мышь |
| Прыжок | `IA_Jump` | Space |
| Взаимодействие | `IA_Interact` | E |
| Присед | `IA_Stealth` | Удерживать Left Ctrl |
| Спринт | `IA_Sprint` | Удерживать Left Shift |
| Достать или убрать винтовку | `IA_Equip` | 1 |
| Оглушение до подбора оружия / выстрел | `IA_Fire` | Левая кнопка мыши |
| Перезарядка | `IA_Reload` | R |

`BP_LabyrinthCharacter` — персонаж от третьего лица. Без оружия в руках тело поворачивается по движению, с винтовкой в руках — за камерой.

`E` вызывает `Interact` у актора в `CurrentInteract`, если тот реализует `BPI_Interactable`. Пока несётся ящик (`CarriedCrate`), то же `E` только бросает его.

До подбора винтовки левая кнопка мыши вызывает `TryStunTurret`: луч по каналу `Laser`. Попадание в `BP_Turret` вызывает `Stun`. Этот луч не наносит урон. После подбора левая кнопка стреляет через `GA_Shoot`, только когда винтовка в руках и готова к выстрелу.

Присед и спринт начинаются, только пока `Stamina` больше нуля.

## Игровые механики

### Здоровье и поражение

Здоровье персонажа — атрибуты `Health` и `MaxHealth` на `PlayerAttributeSet`. Стартовые значения 100 лежат в `DT_PlayerAttributes`. `BPC_HealthComponent` читает их через `GetHealth` и `GetMaxHealth`.

- Попадание применяет `GE_Damage`. `Data.Damage` — это минус `DA_Combat.Damage` (25).
- То же попадание вызывает `ReceiveImpulse`. Горизонтальный толчок — `ImpulseStrength` 900. Толчок вверх — `ImpulseUp` 280.
- Аптечка применяет `GE_Heal`. `Data.Heal` — это `HealAmount` (50).
- На нуле `PlayerAttributeSet` шлёт `OnHealthDepleted`. Через `BP_BaseCharacter.HandleHealthDepleted` вызывается `HandleDeathPresentation` игрока. Перед `ShowDefeat` он публикует `Event.Player.Died` + `Character.Player`. Провал при этом событии настроен в обоих боевых квестах.

При нулевом здоровье персонаж падает в режиме ragdoll. `BP_LabyrinthGameMode` устанавливает `bRunFinished` при первом исходе, поэтому победа, поражение и тайм-аут не могут сменить друг друга.

### Присед, спринт и выносливость

`DA_Movement` на `BP_BasePlayerCharacter` задаёт `WalkSpeed` 400, `CrouchSpeed` 200 и `SprintSpeed` 650.

`IA_Stealth.Started` запрашивает `Crouch` и ставит `MaxWalkSpeedCrouched` из `CrouchSpeed`. Только при фактическом приседе `OnStartCrouch` добавляет `State.Stealth`. `Completed` и `Canceled` вызывают `StopStealth`: отменяют запрос и снимают тег. `IA_Sprint` Started, если нет `State.Stealth`, ставит `MaxWalkSpeed` из `SprintSpeed` и добавляет `State.Sprinting`. Completed возвращает `WalkSpeed` и снимает тег.

`ABP_Manny` выбирает `BS_Crouch` по `bIsCrouched` до слоя винтовки. `GE_StealthVisual` активирует `GCN_Stealth` через `GameplayCue.Player.Stealth`. Материал `M_StealthCloak` делает силуэт полупрозрачным, добавляет голубую кромку и движущуюся полосу. Игрок слышит звук перехода и видит виньетку. При выходе из приседа исходные материалы и настройки камеры возвращаются. Маскировка не делает персонажа невидимым для ИИ.

`AIC_Guard` вызывает `UpdateSightRadius`. Радиус — `StealthSightRadius` 500 при `State.Stealth`, `SprintSightRadius` 2200 при `State.Sprinting` и `SightRadius` 1200 в остальных случаях.

`BS_MM_WalkRun` берёт уведомления из анимации с наибольшим весом. При скорости 400 см/с это `MM_Run_Fwd`. На каждом `AN_Footstep` персонаж проверяет поверхность лучом длиной 120 см от центра капсулы вниз.

`Footstep` выбирает строку `Metal` или `Concrete` в `DT_Footsteps` по физическому материалу пола. Если луч промахнулся, используется `Metal`. Тег `State.Sprinting` выбирает `SprintSound`, без него играет `WalkSound`. В `EmitFootstep` множитель громкости равен 0,8 при ходьбе и беге и 0,32 в приседе. Дальность шума для ИИ задаётся отдельно: в приседе `StealthHearingRange` ограничивает её до 200 см.

Выносливость стартует со 100. Три бесконечных эффекта тикают раз в секунду. `GE_StealthVisual` не имеет периода и не меняет атрибуты:

| Эффект | Изменение | Пока |
| --- | --- | --- |
| `GE_StaminaRegen` | +10 | нет `State.Sprinting` |
| `GE_StealthStamina` | −15 | стоит `State.Stealth` |
| `GE_SprintStamina` | −20 | стоит `State.Sprinting` |

В приседе восстановление продолжается, поэтому выносливость убывает на 5 единиц в секунду. При нуле `OnStaminaDepleted` вызывает `HandleStaminaDepleted`: персонаж переходит со спринта на шаг или встаёт из приседа.

### Винтовка

Игрок начинает забег без оружия (`bHasWeapon = false`). При взаимодействии с `BP_WeaponPickup` и при переходе на `L_Labyrinth_Exit` винтовку выдаёт `GrantWeapon`.

1. `GrantWeapon` выдаёт `GA_Shoot`, заполняет магазин и запас из `DA_Weapon` (10 и 30 патронов), показывает `WeaponMesh` за спиной на `clavicle_r` и устанавливает `bHasWeapon`. Повторная выдача пропускается.
2. Клавиша `1` запускает `AM_EquipRifle`. Уведомление `AN_EquipRifle` переносит винтовку в `HandGrip_R`. В состоянии `Ready` появляется прицел, персонаж поворачивается за камерой.
3. Левая кнопка мыши вызывает `CanFire`. Успешный выстрел тратит один патрон. При пустом магазине или с винтовкой за спиной выстрела нет.
4. Клавиша `R` запускает `AM_ReloadRifle`, если магазин неполный и есть запас. `ReloadAmmo` переносит из запаса только недостающие патроны. Прерванная перезарядка не пополняет магазин.
5. Повторное нажатие `1` в состоянии `Ready` запускает `AM_HolsterRifle`. Винтовка возвращается на `clavicle_r`, прицел исчезает.

`GetRifleAimPoint` у игрока определяет цель по экранному перекрестью, у стражей — по направлению тела. `WBP_PlayerInterface` передаёт в `RifleAimUV` координаты якоря прицела `(0.62, 0.40)`. Первый луч идёт от камеры через эту точку экрана. Второй, из `Muzzle` к цели, определяет попадание. Если камера видит цель поверх укрытия, а ствол закрыт, выстрел попадает в укрытие.

Дальность `GA_Shoot` — 5000 см. `GE_ShootCooldown` задаёт паузу 0,75 с между выстрелами. Попадание в персонажа применяет `GE_Damage` и `ReceiveImpulse`. При каждом выстреле `GCN_Shoot` запускает звук `MS_Shoot` и вспышку `NS_MuzzleFlash`. При попадании в стену `GCN_Impact` воспроизводит `MS_Impact`, создаёт искры `NS_Impact` и оставляет след `M_ImpactDecal`.

Попадание также шлёт `Event.Weapon.Hit` актору, в которого попали. `BP_Turret` на `BeginPlay` выдаёт `GA_TurretStun`. Способность срабатывает на это событие и вызывает `Stun` турели. `GA_Shoot` не кастует `BP_Turret` и не вызывает `Stun`.

`WBP_AmmoBar` показывает патроны в магазине и запас. [Экипировка, прицел и стрельба в Blueprint](RifleAim.md).

### Стражи и патрулирование

`BP_GuardBlue` и `BP_GuardRed` наследуют `BP_Guard`. Оба варианта задают `MaxWalkSpeed` 225. Контроллер `AIC_Guard` обновляет дальность зрения и ключ `PlayerDetected` в `BB_Guard`. Дерево поведения `BT_Guard` переключает стража между патрулём и боем. Страж достаёт винтовку, стреляет через общую с игроком `GA_Shoot` и убирает оружие, когда возвращается к патрулю.

`BP_BotSpawner` ограничивает число живых стражей (`MaxBots`) и общее число успешных появлений (`MaxTotalBots`). Гибель освобождает место только в первом счётчике. `HandleBotDied` публикует `Event.Enemy.Defeated` только при успешном удалении стража из `SpawnedBots`, поэтому одна смерть засчитывается один раз.

### Квесты

Акторы вызывают `Post Event(EventTag, TargetTag, Count)` у независимой шины `ULabyrinthEventSubsystem`. Подписчик `ULabyrinthQuestSubsystem::ReportEvent` сопоставляет оба тега с активными целями. Описания лежат в `Data/Quests/DA_Quest_*`, прогресс каждого забега — в `GameInstance`.

1. **Reach the zone** (`Quest.ReachZone`) — войти в `RifleZone`. Задание завершается ещё до взаимодействия с оружием.
2. **Pick up the weapon** (`Quest.PickupWeapon`) — подобрать винтовку на `E`. Задание засчитывается после успешной выдачи оружия.
3. **Kill the guards** (`Quest.KillBots`) — победить двух синих стражей (`Enemy.Guard.Blue`) за 180 секунд. При тайм-ауте HUD показывает `MISSION IS FAILED`, блокирует ввод и спустя 5 секунд открывает `L_Labyrinth`. При смерти игрока отображается только `Defeat`.
4. **Kill the red guards** (`Quest.KillBotsRed`) — победить шестерых красных стражей (`Enemy.Guard.Red`) на `L_Labyrinth_Exit` без таймера. Одновременно на карте может быть не больше трёх живых стражей.
5. **Reach the exit** (`Quest.Exit`) — войти в `ExitGoal` после последнего боя. Если персонаж уже в зоне, нужно выйти и войти снова.

`WBP_QuestPanel` обновляется по `OnQuestUpdated`. `GetQuestList` сортирует задания по `DisplayOrder`. Активная строка голубая, выполненная зелёная, неактивная приглушённая, проваленная красная. Таймер обновляет оставшееся время раз в секунду.

Прогресс сохраняется при переходе между картами в рамках одного забега. [Устройство квестов](Quests.ru.md).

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

`BP_Crate` реализует `BPI_Interactable`.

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

### Аптечки и боеприпасы

`BP_HealthPickup` лечит при входе в `PickupVolume`, без `E`.

1. Объём перекрывает `BP_LabyrinthCharacter`.
2. `GE_Heal` добавляет `HealAmount`. На уровне это `50`.
3. Актор уничтожается.

Здоровье не превышает `MaxHealth`. Над `SM_Medkit` светятся кресты `NS_HealthGlow` с материалом `M_HealCross`. При подборе срабатывает `NS_HealthHeal`. На второй карте аптечка находится в первом коридоре.

Ящик патронов `BP_AmmoPickup` (`SM_AmmoBox`) на `L_Labyrinth_Exit` тоже подбирается без `E`. Если у игрока есть винтовка и `AmmoAmount` больше нуля, ящик добавляет патроны в `SpareAmmo` и исчезает. По умолчанию это `10` патронов. Количество в магазине не меняется. Без винтовки ящик остаётся на месте.

### Записка и ПИН-код

`BP_Note` показывает `PinCode` на `Text Render`. На уровне `PinCode` = `1234`.

`BP_Keypad` открывается через `Interact`, когда игрок стоит в `InteractVolume` и не несёт ящик.

1. На экран добавляется `WBP_Keypad`, курсор виден, режим ввода — UI Only.
2. `SubmitPin` сравнивает строку с `CorrectPin`. На уровне `CorrectPin` = `1234`.
3. Верный код возвращает Game Only и вызывает `OnControl(true)` у `ControlActor`. Этот актор — дверь выхода, у неё `OpenSeconds` = `0`.
4. `CloseKeypad` убирает виджет и оставляет дверь закрытой.

Неверный код оставляет дверь закрытой. Блокировки нет.

### Цель и комната выхода

У `BP_Goal` один граф на обе карты. После проверки игрока он публикует `Event.Location.Reached` с тегом ворот (`Location.ExitGate`) или комнаты (`Location.ExitRoom`). `CanEnterExit` требует завершённый `Quest.KillBots`, а `CanResolveExit` — завершённый `Quest.Exit`. На финише срабатывает `NS_GoalFlash`, затем после задержки появляется экран победы.

`ResolveRun` на `BP_LabyrinthGameMode`:

1. Если `bRunFinished` уже стоит, вызов заканчивается.
2. Флаг ставится до создания виджета.
3. Ввод пешки выключается. Контроллер переходит в UI Only, курсор виден.
4. Создаётся `WBP_GameResult` со значением победы.

`L_Labyrinth_Exit` — три коридора из того же набора. `PlayerStart` стоит в первом коридоре. `Spawner_GuardRed` спавнит `BP_GuardRed`. Актор цели на этой карте подписан `ExitGoal`.

### Окружение

Геометрия коридора, двери, ворота, ящик, стойки лазера и мелкий реквизит собраны из Modular Sci-Fi MegaKit и лежат в `Content/Labyrinth/Art/SciFi`.

Фон коридора — лупы в `Content/Labyrinth/Audio/Ambient`. Разовые звуки двери, металла, лазера и выстрела турели лежат в `Content/Labyrinth/Audio/SFX`.

## Пользовательский интерфейс

Интерфейс — UMG. `BP_LabyrinthHUD` создаёт игровой HUD и баннер провала квеста.

### HUD

`WBP_PlayerInterface` показывает:

- **Здоровье** — `WBP_HealthBar`. `UpdateHealth` читает `GetHealth` и `GetMaxHealth` у `BPC_HealthComponent`.
- **Выносливость** — `WBP_StaminaBar`, из `PlayerAttributeSet.Stamina` и `MaxStamina`.
- **Патроны** — `WBP_AmmoBar`, магазин и запас, после подбора винтовки.
- **Прицел** — `RifleCrosshair`. Его положение и точку наведения задаёт один якорь панели.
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
- После `Victory` кнопка перезапускает вторую карту. Счёт красных стражей обнуляется, а результаты первой карты сохраняются.
- `Defeat` вызывает `Open Level` для `L_Labyrinth`.

`WBP_QuestFailed` — отдельный баннер. Его подпись — `MISSION IS FAILED`. Это не экран поражения.

## Архитектура проекта

| Система | Главные классы | Ответственность |
| --- | --- | --- |
| Персонаж | `BP_BaseCharacter`, `BP_BasePlayerCharacter`, `BP_LabyrinthCharacter` | Движение, взаимодействие, присед, спринт, винтовка, луч оглушения |
| Атрибуты | `UPlayerAttributeSet` | `Health`, `MaxHealth`, `Stamina`, `MaxStamina` |
| Скрытность | `ULabyrinthPerceptionLibrary`, `GE_StealthVisual`, `GCN_Stealth` | Зрение стражей, маскировка и виньетка |
| Стражи | `BP_BaseNpcCharacter`, `BP_Guard`, `BP_GuardBlue`, `BP_GuardRed`, `AIC_Guard`, `BT_Guard`, `BP_BotSpawner` | Патруль, зрение и счёт убийств |
| Квесты | `ULabyrinthEventSubsystem`, `ULabyrinthQuestSubsystem`, `DA_Quest_*` | События, цели, прогресс, таймеры и переходы |
| Режим | `BP_LabyrinthGameMode` | Старт `ReachZone`, `ResolveRun`, один исход на забег |
| Состояние | `BP_LabyrinthGameState` | Время забега и `OnGameTicked` |
| HUD | `BP_LabyrinthHUD` | Игровой интерфейс и баннер провала квеста |
| Ввод | `IMC_Labyrinth` | Движение, обзор, прыжок, взаимодействие, присед, спринт, экипировка, выстрел, перезарядка |
| Препятствия | `BP_Lever`, `BP_Door`, `BP_Crate`, `BP_Plate`, `BP_LiftingGate`, `BP_Laser`, `BP_Turret` | Дверь на время, ящик, ворота, лазер и турель |
| Бой | `GA_Shoot`, `GA_TurretStun`, `DA_Combat`, `DA_Weapon` | Выстрел, импульс, декаль и стан турели по `Event.Weapon.Hit` |
| Подбор предметов | `BP_HealthPickup`, `BP_AmmoPickup`, `BP_WeaponPickup` | Лечение, запас патронов и выдача оружия |
| Зоны и выход | `BP_Note`, `BP_Keypad`, `BP_LocationVolume`, `BP_Goal` | ПИН, вход в зону оружия, переход и финиш |
| Интерфейс | `WBP_PlayerInterface`, `WBP_QuestPanel`, `WBP_QuestFailed`, `WBP_Keypad`, `WBP_GameResult` | HUD, журнал, баннер провала, ПИН и исход забега |

### Данные

Ассеты настроек лежат в `Content/Labyrinth/Data/Settings`. Классы — `BP_CombatSettings`, `BP_MovementSettings`, `BP_GuardSettings` и `BP_WeaponSettings`.

| Ассет | Поля |
| --- | --- |
| `DA_Combat` | `Damage` 25, `HealAmount` 50, `ImpulseStrength` 900, `ImpulseUp` 280 |
| `DA_Movement` | `WalkSpeed` 400, `SprintSpeed` 650, `CrouchSpeed` 200 |
| `DA_Guard` | `PatrolSpeed` 150, `SightRadius` 1200, `StealthSightRadius` 500, `SprintSightRadius` 2200, `StealthHearingRange` 200 |
| `DA_Weapon` | `TraceDistance` 5000, `Cooldown` 0.75, `MagazineSize` 10, `SpareAmmo` 30 |

`DT_PlayerAttributes` задаёт начальные значения `Health`, `MaxHealth`, `Stamina` и `MaxStamina` — по 100.

`DT_Footsteps` использует `F_FootstepRow` (`WalkSound`, `SprintSound`). Строки — `Metal` и `Concrete`. `DefaultEngine.ini` сопоставляет `SurfaceType1` с Metal и `SurfaceType2` с Concrete.

В `DefaultGame.ini` указаны каталог квестов `/Game/Labyrinth/Data/Quests` для Asset Manager и путь `/Game/Labyrinth/GAS/Cues` для Gameplay Cues. Теги перечислены в `DefaultGameplayTags.ini`.

## Структура каталогов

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
