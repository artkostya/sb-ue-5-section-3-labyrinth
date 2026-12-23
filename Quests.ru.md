# Квесты через игровые события

[English](Quests.md) | **Русский**

Начни Play на `L_Labyrinth`. Подойди к винтовке: **Reach the zone** станет зелёным до нажатия `E`. После подбора у тебя 180 игровых секунд на двух синих стражей. Пройди ворота. На `L_Labyrinth_Exit` уничтожь шестерых красных (**Kill the red guards**, без таймера). Когда активируется **Reach the exit**, войди в `ExitGoal`. Если уже стоишь внутри, выйди и войди снова.

## Кто за что отвечает

- [ULabyrinthEventSubsystem](Source/Labyrinth/LabyrinthEventSubsystem.h) рассылает события в пределах одного `GameInstance`. Blueprint вызывает `Post Event` из `Game Events`, C++ может вызвать `PostEvent` прямо у подсистемы. Публикация синхронная, без истории. Нет активных квестов — остальные подписчики всё равно получают событие.
- [ULabyrinthQuestDefinition](Source/Labyrinth/LabyrinthQuestDefinition.h) описывает квест. В [Data/Quests](Content/Labyrinth/Data/Quests) лежат пять `DA_Quest_*`. Внутри каждого — объекты `ULabyrinthQuestObjective`. Счётчики не записываются в ассеты.
- [ULabyrinthQuestSubsystem](Source/Labyrinth/LabyrinthQuestSubsystem.cpp) загружает определения через Asset Manager, подписывает `ReportEvent` на `OnEvent` при `Initialize` и снимает подписку при `Deinitialize`. Оба объекта переживают `Open Level`. Создавать их на карте не нужно.
- [FLabyrinthQuestRun](Source/Labyrinth/QuestTypes.h) хранит ID, статус, счётчики, индекс первой незакрытой цели, оставшееся время и причину провала. `GetQuestState(QuestId)` возвращает снимок. Поля помечены `SaveGame`, но запись на диск и восстановление после выхода из игры не реализованы. Данные не реплицируются.

## Что публикуют графы

В каждом примере `Count = 1`. Первый тег описывает действие, второй — объект или место. Ни один из этих акторов не выбирает активный квест.

1. `BP_LocationVolume → ActorBeginOverlap`: после каста к `BP_LabyrinthCharacter` публикует `Event.Location.Reached` и значение `LocationTag`. У экземпляра `RifleZone` это `Location.RifleZone`. Центр `(930, 240, 80)`, `BoxExtent = (210, 210, 180)` см. Он охватывает `InteractVolume` винтовки с полуразмерами 80 см. Если передвигаешь винтовку, передвинь и зону.
2. `BP_WeaponPickup → Interact`: после `GrantWeapon` проверяет `bHasWeapon`, публикует `Event.Item.Collected` + `Item.Weapon.Rifle`, затем уничтожает предмет. Простое приближение не даёт оружие.
3. `BP_BotSpawner → HandleBotDied`: только успешный `Remove Item` из `SpawnedBots` публикует `Event.Enemy.Defeated` с `BotTag` спавнера (`Enemy.Guard.Blue` или `Enemy.Guard.Red`). Повторный вызов с тем же погибшим не даёт очко. `RequiredCount` у `DA_Quest_KillBotsRed` равен `MaxTotalBots` у `Spawner_GuardRed` (6), а не лимиту одновременно живых `MaxBots` (3). При изменении общего лимита обнови цель и запусти тест.
4. `BP_Goal` публикует `Event.Location.Reached`. У ворот `Location.ExitGate` проверка `CanEnterExit` требует завершённый `Quest.KillBots`. В финальной зоне событие `Location.ExitRoom` засчитывается только активному `Quest.Exit`. Затем `CanResolveExit` проверяет его статус `Completed`, срабатывают `NS_GoalFlash`, задержка и `ResolveRun`.
5. При смерти игрока GAS вызывает `BP_BaseCharacter.HandleHealthDepleted`. В переопределении `BP_LabyrinthCharacter.HandleDeathPresentation` перед `ShowDefeat` публикуется `Event.Player.Died` + `Character.Player`. Старый одноимённый с делегатом `OnHealthDepleted` в дочернем графе не является точкой подписки GAS.

## Как засчитывается событие

`PostEvent` отбрасывает пустые теги и `Count <= 0`. `ReportEvent` проверяет активные квесты. Сначала проверяется пара `FailEventTag` и `FailTargetTag`, затем условия целей. Стандартный `MatchesEvent` проверяет оба входных тега через `MatchesTag`: цель `Item.Weapon` подходит для `Item.Weapon.Rifle`, обратное неверно. ID квестов, в отличие от фильтров, сравниваются точно.

При `Sequential Objectives` событие учитывается только текущей целью. В параллельном режиме оно засчитывается всем подходящим незавершённым целям. Например, если до конца первой цели осталось два предмета, событие с `Count = 5` даст ей два. Остаток не переходит на следующую последовательную цель. Следующий квест запускается после обработки события, а не внутри обхода целей.

`StartQuest` проверяет `RequiredQuests`. Повторный старт уже начатого или завершённого задания не сбрасывает счётчики. `NextQuestId` запускает продолжение. При `Continue` проваленный предшественник допускает продолжение; при `FailMission` цепочка останавливается. Каждый квест с лимитом имеет отдельный таймер. Пока есть таймеры, общий секундный таймер обновляет журнал. `Tick` для этого не нужен.

`WBP_QuestPanel` подписан на `OnQuestUpdated` и вызывает `GetQuestList` в порядке `DisplayOrder`. Счёт строки — сумма по целям. Зелёный означает выполнение, красный — провал. Для точечной реакции доступны `OnQuestCompleted` и `OnQuestFailed` со снимком состояния.

У `DA_Quest_KillBotsBlue` и `DA_Quest_KillBotsRed` смерть даёт причину `GameEvent` и экран `Defeat`. Таймер есть только у синих. Только при `FailMission` и тайм-ауте приходит `OnMissionTimeout`. `BP_LabyrinthHUD` проверяет живого игрока, запрашивает `ClaimMissionTimeout` у GameMode и показывает `MISSION IS FAILED` на пять секунд. Флаг `bRunFinished` защищает от второго исхода.

На `L_Labyrinth` GameMode сбрасывает забег и запускает `Quest.ReachZone`. У `Quest.KillBots` пустой `NextQuestId`: только после перехода на `L_Labyrinth_Exit` GameMode запускает `Quest.KillBotsRed` и выдаёт новому персонажу винтовку. Нужен завершённый `Quest.KillBots`, поэтому для проверки всей цепочки начинай с первой карты. `Quest.KillBotsRed` запускает `Quest.Exit` через `NextQuestId`. После победы `Restart` перезагружает вторую карту: `ReplayCompletedQuest` сбрасывает завершённую цепочку с красных и сохраняет результаты первой карты. После поражения загружается коридор.

## Как добавить квест без изменения предметов

Пример: дополнительный квест «Найти оружие» должен засчитывать любой тип оружия параллельно с основной цепочкой.

1. В Project Settings → Gameplay Tags добавь `Quest.FindWeapon`. Теги проекта хранятся в [DefaultGameplayTags.ini](Config/DefaultGameplayTags.ini).
2. В `/Game/Labyrinth/Data/Quests` создай Data Asset класса `LabyrinthQuestDefinition`, назови `DA_Quest_FindWeapon`. Задай `QuestId = Quest.FindWeapon`, `Title`, `DisplayOrder = 10`. `RequiredQuests` и `NextQuestId` оставь пустыми.
3. В `Objectives` добавь `LabyrinthQuestObjective`. Задай `Description`, `EventTag = Event.Item.Collected`, `TargetTag = Item.Weapon`, `RequiredCount = 1`. Сохрани ассет и запусти новый PIE. Тип и папка сканирования заданы в [DefaultGame.ini](Config/DefaultGame.ini). Для нестандартного условия можно создать дочерний Blueprint цели и переопределить `MatchesEvent` без изменения состояния.
4. В ветке старта коридора после основного `StartQuest` вызови на той же подсистеме `StartQuest(Quest.FindWeapon)`. Одно успешное `E` теперь закроет и `PickupWeapon`, и `FindWeapon`. Подбор до старта квеста задним числом не учитывается.

Если нужен новый источник события, поставь `Post Event` **после подтверждённого действия**. Например, при успешной выдаче трёх предметов выбери `Event.Item.Collected`, тег конкретного предмета и `Count = 3`. Не вызывай `ReportEvent` вручную и не публикуй повторно из UI.

## Второй подписчик: пример логирования

В отдельном Blueprint актора на `BeginPlay` получи `Labyrinth Event Subsystem` текущего Game Instance. Используй `Bind Event to On Event` и создай обработчик с пинами `EventTag`, `TargetTag`, `Count`. Преобразуй теги в строки, соедини их через `Format Text` с шаблоном `{Event} / {Target} × {Count}` и выведи `Print Text` с `Print to Log`. На `EndPlay` вызови `Unbind Event from On Event` с тем же обработчиком. Не используй `Unbind All`: это отключит и квесты.

Проверь на раннем входе в `Location.ExitGate`: сообщение будет в логе, но выход останется закрытым. Этот пример не добавляет постоянный логгер в проект.
